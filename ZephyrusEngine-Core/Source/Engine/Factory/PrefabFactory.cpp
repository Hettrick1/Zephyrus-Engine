#include "pch.h"
#include "PrefabFactory.h"
#include "rapidjson/document.h"
#include "Log.h"
#include "ISerializationFactory.h"
#include "Scene.h"
#include <fstream>
#include <sstream>
#include <filesystem>


namespace Zephyrus::Factory {
    PrefabFactory::PrefabFactory(ISceneContext* pSceneContext, ComponentFactory* pComponentFactory)
        : mSceneContext{pSceneContext}, mComponentFactory{ pComponentFactory }
    {
    }
    Actor* PrefabFactory::SpawnActorFromPrefab(Scene* pScene, const std::string& pPrefabId, const Vector3D& pInitialPos, const Vector3D& pInitialRot, const Vector3D& pInitialSize)
    {
        auto finalPath = Assets::AssetsManager::GetInstance().GetFileDatabase().GetPathFromID(pPrefabId);
        
        auto reader = mSceneContext->GetSerializationFactory()->CreateDeserializer();
        if (!reader->LoadDocument(finalPath))
        {
            ZP_CORE_ERROR("Impossible to open or parse the prefab: " + finalPath);
            return nullptr;
        }

        auto actor = new Actor(mSceneContext, *pScene);
        actor->SetPrefab(pPrefabId);

        actor->Deserialize(*reader);

        if (reader->BeginObjectArray("components"))
        {
            while (reader->NextObjectElement())
            {
                CreateAndAttachComponent(*reader, actor);
            }
            reader->EndObjectArray();
        }

        AttachComponentToParent(actor);
        
        ZP_LOAD("Prefab " + actor->GetName() + " loaded");

        actor->SetPosition(pInitialPos);
        actor->SetRotation(Quaternion(pInitialRot));
        actor->SetSize(pInitialSize);

        pScene->AddActor(actor);
        return actor;
    }

    Actor* PrefabFactory::InitPrefab(Scene* pScene, const std::string& pPrefabId)
    {
        auto finalPath = Assets::AssetsManager::GetInstance().GetFileDatabase().GetPathFromID(pPrefabId);
        
        auto reader = mSceneContext->GetSerializationFactory()->CreateDeserializer();
        if (!reader->LoadDocument(finalPath))
        {
            ZP_CORE_ERROR("Impossible to open or parse the prefab: " + finalPath);
            return nullptr;
        }

        auto actor = new Actor(mSceneContext, *pScene);
        actor->SetPrefab(pPrefabId);

        actor->Deserialize(*reader);

        if (reader->BeginObjectArray("components"))
        {
            while (reader->NextObjectElement())
            {
                CreateAndAttachComponent(*reader, actor, false);
            }
            reader->EndObjectArray();
        }

        ZP_LOAD("Prefab " + actor->GetName() + " loaded");

        pScene->AddActor(actor);
        return actor;
    }

    std::vector<std::string> PrefabFactory::GetPrefabFiles(const std::string& pFolderPath)
    {
        std::vector<std::string> prefabs;
        for (const auto& entry : std::filesystem::directory_iterator(pFolderPath))
        {
            if (entry.is_regular_file())
            {
                auto path = entry.path();
                if (path.extension() == ".prefab")
                {
                    prefabs.push_back(path.make_preferred().generic_string());
                }
            }
        }
        return prefabs;
    }

    Component* PrefabFactory::CreateAndAttachComponent(Serialization::IDeserializer& pReader,Actor* pActor, bool pDoDeserialize)
    {
        auto typeOpt = pReader.ReadString("type");
        if (!typeOpt)
        {
            ZP_EDITOR_ERROR("Component type is missing !");
            return nullptr;
        }
        std::string type = *typeOpt;

        Component* c = mComponentFactory->Create(type, pActor);
        if (!c)
        {
            ZP_EDITOR_ERROR("Component " + type + " is invalid !");
            return nullptr;
        }

        if (auto id = pReader.ReadString("componentId"))
        {
            c->SetId(*id);
        }

        if (auto name = pReader.ReadString("componentName"))
        {
            c->SetName(*name);
        }

        if (auto parent = pReader.ReadString("parentID"))
        {
            mParentMapTemp[c] = *parent;
        }
        
        if (pDoDeserialize && pReader.BeginObject("properties"))
        {
            c->Deserialize(pReader);
            pReader.EndObject();
        }

        pActor->AddComponent(c);
        ZP_CORE_LOAD("Component " + type + " loaded and attached to " + pActor->GetName());

        return c;
    }
    
    void PrefabFactory::AddParentToAttach(Component* pComp, const std::string& pParentId)
    {
        mParentMapTemp[pComp] = pParentId;
    }
    
    void PrefabFactory::AttachComponentToParent(Actor* pActor)
    {
        for (auto [comp, id] : mParentMapTemp)
        {
            comp->SetParent(pActor->GetComponentWithId(id));
        }
        mParentMapTemp.clear();
    }
}
