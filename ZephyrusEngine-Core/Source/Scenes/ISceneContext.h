#pragma once

#include <string>

namespace Zephyrus::Factory
{
    class ComponentFactory;
    class IPrefabFactory;
    class ISceneFactory;
    class ISerializationFactory;
}

namespace Zephyrus::Physics
{
    class PhysicWorld;
}
namespace Zephyrus::Render 
{
    class IRenderer;
}
namespace Zephyrus::Scenes
{
    class Scene;
}

namespace Zephyrus::Inputs
{
    class InputManager;
}

namespace Zephyrus::AI
{
    class NavGridManager;
}

namespace Zephyrus
{
    class CameraManager;
}

class ISceneContext 
{
public:
    virtual ~ISceneContext() = default;
    virtual Zephyrus::Physics::PhysicWorld* GetPhysicsWorld() = 0;
    virtual Zephyrus::Render::IRenderer* GetRenderer() = 0;
    virtual Zephyrus::CameraManager* GetCameraManager() = 0;
    virtual Zephyrus::Factory::ComponentFactory* GetComponentFactory() = 0;
    virtual Zephyrus::Factory::IPrefabFactory* GetPrefabFactory() = 0;
    virtual Zephyrus::Factory::ISceneFactory* GetSceneFactory() = 0;
    virtual Zephyrus::Scenes::Scene* GetActiveScene() = 0;
    virtual Zephyrus::Factory::ISerializationFactory* GetSerializationFactory() = 0;
    virtual Zephyrus::Inputs::InputManager* GetInputManager() = 0;
    virtual Zephyrus::AI::NavGridManager* GetNavGridManager() = 0;
    virtual void LoadSceneFromFileId(const std::string& pFilePath, Zephyrus::Render::IRenderer* pRenderer = nullptr, bool pCallPostStart = true) = 0;
    virtual void SetSceneLoaded(bool pSceneLoaded) = 0;
};