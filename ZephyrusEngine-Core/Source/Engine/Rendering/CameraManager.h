#pragma once

#include "CameraComponent.h"

class ISceneContext;

using Zephyrus::ActorComponent::CameraComponent;
using Zephyrus::ActorComponent::CameraUsage;

namespace Zephyrus
{
    /// Represents the manager of the cameras of a scene.
    class CameraManager
    {
    private:
        std::vector<CameraComponent*> mCameras;
        ISceneContext* mContext{ nullptr };
        CameraComponent* mActiveCamera{ nullptr };

    public:
        /// Constructs a camera manager.
        explicit CameraManager(ISceneContext* pContext);
        CameraManager() = delete;
        /// Destructs the camera manager.
        ~CameraManager() = default;

        CameraManager(const CameraManager&) = delete;
        CameraManager& operator=(const CameraManager&) = delete;

        /// Adds a camera.
        void AddCamera(CameraComponent* pCam);
        /// Removes a camera.
        void RemoveCamera(CameraComponent* pCam);

        /// Sets the active camera.
        void SetActiveCamera(CameraComponent* pCam);
        /// Returns the active camera.
        inline CameraComponent* GetActiveCamera() const { return mActiveCamera; }

        /// Handles the start of the play mode. Sets the active camera.
        void OnPlay();
        /// Handles the end of the play mode. Releases the actuve camera.
        void OnStop();
        /// Unloads the cameras.
        void Unload();

        /// Updates the matrices of the active camera.
        void Update();
        /// Renders the scene from the active camera.
        void RenderActiveCamera();
    };
}
