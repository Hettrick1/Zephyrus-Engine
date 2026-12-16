#pragma once
#include "RenderTargetOpenGL.h"
#include "Matrix4DRow.h"
#include "Vector3D.h"
#include "Component.h"
#include "Actor.h"

namespace Zephyrus::ActorComponent
{
    /// Defines the usages of a camera.
    enum class CameraUsage
    {
        Game,
        Editor
    };

    /// Represents a camera that renders the scene.
    class CameraComponent : public Component
    {
    private:
        Matrix4DRow mViewMatrix = Matrix4DRow::Identity;
        Matrix4DRow mProjMatrix = Matrix4DRow::Identity;
        float mFov{ 70.0f };
        float mOldFov{ mFov };
        float mWidth{ 1920.0f };
        float mOldWidth{ mWidth };
        float mHeight{ 1080.0f };
        float mOldHeight{ mHeight };
        float mNearClip{ 0.1f };
        float mOldNear{ mNearClip };
        float mFarClip{ 10000.0f };
        float mOldFar{ mFarClip };
        Render::IRenderTarget* mRenderTarget{ nullptr };
    public:
        /// Constructs a camera component.
        CameraComponent(Actor* pOwner, int pWidth = 1920, int pHeight = 1080, CameraUsage pUsage = CameraUsage::Game);
        /// Destructs the camera component.
        ~CameraComponent() override;

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        /// Creates a camera component.
        static Component* Create(Actor* pOwner) { return new CameraComponent(pOwner); }

        std::vector<PropertyDescriptor> GetProperties() override;

        /// Returns the view matrix.
        inline Matrix4DRow GetViewMatrix() const { return mViewMatrix; }
        /// Returns the projection matrix.
        inline Matrix4DRow GetProjMatrix() const { return mProjMatrix; }

        /// Sets the dimensions of the camera.
        void SetDimensions(const Vector2D& pDimensions);
        /// Sets the field of view, in degrees.
        void SetFov(float pFov);
        /// Sets the near and far clipping planes.
        void SetClipping(float pNearPlane, float pFarPlane);

        /// Updates the view and projection matrices.
        void UpdateMatrices();

        /// Renders the scene from the camera.
        void RenderScene();

        /// Returns the render target.
        inline Zephyrus::Render::IRenderTarget* GetRenderTarget() const { return mRenderTarget; }

        /// Returns the field of view, in degrees.
        float GetFOV() const { return mFov; }

        /// Returns the aspect ratio.
        float GetAspectRatio()const { return mWidth / mHeight; }

        /// Returns the near clipping plane.
        float GetNearClip() const { return mNearClip; }

        /// Returns the far clipping plane.
        float GetFarClip() const { return mFarClip; }

        /// Returns the width of the camera.
        float GetWidth() const { return mWidth; }

        /// Returns the height of the camera.
        float GetHeight() const { return mHeight; }

        CameraUsage mUsage;
    };
}
