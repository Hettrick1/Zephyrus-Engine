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

    /// Represents the context that gives access to the systems of a scene.
    class ISceneContext
    {
    public:
        /// Destructs the scene context.
        virtual ~ISceneContext() = default;
        /// Returns the physics world.
        virtual Zephyrus::Physics::PhysicWorld* GetPhysicsWorld() = 0;
        /// Returns the renderer.
        virtual Zephyrus::Render::IRenderer* GetRenderer() = 0;
        /// Returns the camera manager.
        virtual Zephyrus::CameraManager* GetCameraManager() = 0;
        /// Returns the component factory.
        virtual Zephyrus::Factory::ComponentFactory* GetComponentFactory() = 0;
        /// Returns the prefab factory.
        virtual Zephyrus::Factory::IPrefabFactory* GetPrefabFactory() = 0;
        /// Returns the scene factory.
        virtual Zephyrus::Factory::ISceneFactory* GetSceneFactory() = 0;
        /// Returns the active scene.
        virtual Zephyrus::Scenes::Scene* GetActiveScene() = 0;
        /// Returns the serialization factory.
        virtual Zephyrus::Factory::ISerializationFactory* GetSerializationFactory() = 0;
        /// Returns the input manager.
        virtual Zephyrus::Inputs::InputManager* GetInputManager() = 0;
        /// Returns the navigation grid manager.
        virtual Zephyrus::AI::NavGridManager* GetNavGridManager() = 0;
        /// Loads a scene from a file ID.
        virtual void LoadSceneFromFileId(const std::string& pFileId, Zephyrus::Render::IRenderer* pRenderer = nullptr, bool pCallPostStart = true) = 0;
        /// Sets whether a scene is loaded.
        virtual void SetSceneLoaded(bool pSceneLoaded) = 0;
    };
}