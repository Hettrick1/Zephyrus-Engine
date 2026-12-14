#include "pch.h"
#include "AssetDataBase.h"
#include "ISceneContext.h"
#include "ISerializationFactory.h"

#include "Log.h"

#ifndef UUID_SYSTEM_GENERATOR
    #define UUID_SYSTEM_GENERATOR
#endif
#include "uuid.h"
namespace Zephyrus
{
    void AssetDataBase::Init(ISceneContext* pContext)
    {
        mContext = pContext;
        RefreshContent();
    }

    void AssetDataBase::RefreshContent()
    {
        mFiles.clear();
        mContent.clear();
        mContentTEMP.clear();

        CheckForFiles(mContentFilePath);
    }

    void AssetDataBase::RetriveMetaDatas(std::filesystem::path pFile)
    {
        std::filesystem::path metaPath = pFile.string() + ".meta";
        if (std::filesystem::exists(metaPath))
        {
            //metadata already exist so read from it
            auto reader = mContext->GetSerializationFactory()->CreateDeserializer();

            if (!reader->LoadDocument(metaPath.string()))
            {
                ZP_CORE_ERROR("Impossible to open or parse the metadata file: " + metaPath.string());
                return;
            }

            if (auto id = reader->ReadString("id"))
            {
                UpdatePathFromID(*id, pFile.make_preferred().string());
            }
        }
        else
        {
            // metadata don't exist so create the file
            CreateMetaFromFile(pFile);
        }
    }

    void AssetDataBase::CheckForFiles(const std::filesystem::path& pFilePath)
    {
        if (!std::filesystem::is_directory(pFilePath))
        {
            ZP_CORE_ERROR("Content folder not found: " + pFilePath.string());
            return;
        }

        for (auto& entry : std::filesystem::directory_iterator(pFilePath))
        {
            if (entry.is_directory())
            {
                CheckForFiles(entry.path());
            }
            else
            {
                if (entry.path().extension() != ".meta")
                {
                    RetriveMetaDatas(entry.path());
                    mFiles.emplace_back(entry.path());
                }
            }
        }
    }

    std::string AssetDataBase::GetPathFromID(const std::string& pAssetId)
    {
        if (mContent.contains(pAssetId))
        {
            return mContent[pAssetId];
        }
        ZP_CORE_ERROR("The asset with the id : " + pAssetId + " is nowhere to be found. It may have been forced deleted.");
        return "None";
    }

    void AssetDataBase::UpdatePathFromID(const std::string& pAssetId, const std::string& pPath)
    {
        mContent[pAssetId] = pPath;

        // TEMP
        mContentTEMP[pPath] = pAssetId;
    }

    std::string AssetDataBase::CreateMetaFromFile(const std::filesystem::path& pFilePath)
    {
        std::filesystem::path filePath = pFilePath;
        std::filesystem::path metaPath = pFilePath.string() + ".meta";
        auto writer = mContext->GetSerializationFactory()->CreateSerializer();

        std::string id = uuids::to_string(uuids::uuid_system_generator{}());

        writer->WriteString("id", id);
        writer->WriteInt("version", 1);

        writer->SaveDocument(metaPath.string());

        UpdatePathFromID(id, filePath.make_preferred().string());

        return id;
    }

    std::string AssetDataBase::GetIdFromPath(const std::string& pPath)
    {
        std::filesystem::path metaPath = pPath;
        if (mContentTEMP.contains(metaPath.make_preferred().string()))
        {
            return mContentTEMP[metaPath.make_preferred().string()];
        }
        ZP_CORE_ERROR("The asset with the path : " + metaPath.make_preferred().string() + " is nowhere to be found. It may have been forced deleted.");
        return pPath;
    }
}