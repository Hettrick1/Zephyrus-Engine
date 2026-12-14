#pragma once
#include <LinearMath/btIDebugDraw.h>
#include <vector>
#include <glew.h>

#include "Interface/IShader.h"
#include "Interface/IShaderProgram.h"
#include "CameraComponent.h"

class ISceneContext;

using Zephyrus::Render::ShaderType;

namespace Zephyrus::Physics
{
    /// Represents the debug renderer of the physics world.
    class PhysicsDebugRenderer : public btIDebugDraw
    {
    private:
        int mDebugMode{ DBG_DrawWireframe };
        std::vector<float> mLines;
        unsigned int mVao{ 0 };
        unsigned int mVbo{ 0 };
        Render::IShader* mDebugVertex{ nullptr };
        Render::IShader* mDebugFragment{ nullptr };
        Render::IShaderProgram* mDebugShaderProgram{ nullptr };
        PhysicWorld* mWorld{ nullptr };
    public:
        /// Constructs the physics debug renderer.
        PhysicsDebugRenderer();

        /// Sets the physics world to draw.
        void SetWorld(PhysicWorld* pWorld);

        // Overrides from btIDebugDraw
        void drawLine(const btVector3& from, const btVector3& to, const btVector3& color) override;
        void drawContactPoint(const btVector3&, const btVector3&, btScalar, int, const btVector3&) override {}
        void reportErrorWarning(const char* warningString) override { printf("Bullet warning: %s\n", warningString); }
        void draw3dText(const btVector3&, const char*) override {}
        void setDebugMode(int debugMode) override { mDebugMode = debugMode; }
        int getDebugMode() const override { return mDebugMode; }

        /// Draws the debug lines of the physics world.
        void DrawDebug(const Matrix4DRow& pView, const Matrix4DRow& pProjection);

        /// Renders the accumulated debug lines.
        void FlushDraw(const Matrix4DRow& pView, const Matrix4DRow& pProjection);
    };

}