#pragma once

#include "IRenderer.h"
#include "VertexArray.h"
#include "ShaderProgramOpenGL.h"
#include "DebugLine.h"
#include <vector>
#include "DebugRenderer.h"
#include "SkySphereComponent.h"
#include "Interface/IRenderTarget.h"
#include "FrameUboOpenGL.h"

namespace Zephyrus::Physics
{
	class PhysicsDebugRenderer;
}

namespace Zephyrus::ActorComponent 
{
	class Actor;
}

using Zephyrus::ActorComponent::ActorState;
using Zephyrus::ActorComponent::Actor;
using Zephyrus::ActorComponent::SpriteComponent;
using Zephyrus::ActorComponent::MeshComponent;
using Zephyrus::ActorComponent::SkySphereComponent;
using Zephyrus::ActorComponent::CameraComponent;
using Zephyrus::Assets::VertexArrayOpenGL;

namespace Zephyrus::Render 
{
	/// Represents the OpenGL implementation of the renderer.
	class RendererOpenGl : public IRenderer
	{
	private:
		Window* mWindow{ nullptr };
		VertexArrayOpenGL* mFullscreenQuadVAO{ nullptr };
		VertexArrayOpenGL* mSpriteVAO{ nullptr };
		std::vector<SpriteComponent*> mSprites;
		std::vector<MeshComponent*> mMeshes;
		IShaderProgram* mSpriteShaderProgram{ nullptr };
		Matrix4DRow mSpriteViewProj;
		Matrix4DRow mView, mProj;
		IShader* mSpriteVertexShader{ nullptr };
		IShader* mSpriteFragmentShader{ nullptr };
		IShaderProgram* mSpriteShaderProgramTemp{ nullptr };
		IShader* mFullscreenVertexShader{ nullptr };
		IShader* mFullscreenFragmentShader{ nullptr };
		IShaderProgram* mFullscreenShaderProgram{ nullptr };
		HudManager* mHud{ nullptr };
		DebugRenderer* mDebugRenderer{ nullptr };
		Physics::PhysicsDebugRenderer* mPhysicsDebugRenderer{ nullptr };
		bool mWireFrameMode{ false };
		std::vector<SkySphereComponent*> mSkySphereComponents;
		Actor* mSelectedActor{ nullptr };
		FrameUboOpenGL mFrameUBO;
		FrameData mFrameData;
		Vector3D mCameraPosition{ 0 };
		std::vector<AtmosphereComponent*> mAtmosphereComponents;

	public:
		/// Constructs the OpenGL renderer.
		RendererOpenGl();
		/// Destructs the OpenGL renderer.
		virtual ~RendererOpenGl() override;
		RendererOpenGl(const RendererOpenGl&) = delete;
		RendererOpenGl& operator=(const RendererOpenGl&) = delete;

		bool Initialize(Window& pWindow) override;
		void BeginDraw() override;
		void Draw() override;
		void EndDraw() override;

		void RenderActiveCamera(CameraComponent* pCam) override;

		void Close() override;
		void Unload() override;

		Assets::IMesh* LoadMeshFromData(Assets::MeshData& pMeshData) override;
		Assets::IFont* LoadFont(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight = 128) override;
		Assets::ITexture2D* LoadTexture(const std::string& pTexturePath, const std::string& pFileId) override;
		Assets::ICubeMapTexture* LoadCubemap(const std::vector<std::string>& pCubeFileIds) override;
		IShader* LoadShader(const std::string& pShaderPath, const std::string& pFileId, ShaderType pShaderType) override;
		IShaderProgram* LoadShaderProgram(std::vector<IShader*> pShaders) override;
		Material::IMaterial* CreateMaterial() override;

		void AddSprite(SpriteComponent* pSprite) override;
		void RemoveSprite(SpriteComponent* pSprite) override;

		void AddMesh(MeshComponent* pMesh) override;
		void RemoveMesh(MeshComponent* pMesh) override;

		void AddSkySphere(SkySphereComponent* pSkySphere) override;
		void RemoveSkySphere(SkySphereComponent* pSkySphere) override;

		void SetSelectedActor(Actor* pSelectedActor) override;

		void SetViewMatrix(const Matrix4DRow& pViewMatrix) override;
		void SetProjMatrix(const Matrix4DRow& pProjMatrix) override;

		void DrawSprite(Material::MaterialInstance& pMaterial, const Matrix4DRow& pWorldTransform) const override;
		void DrawMesh(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const override;
		void DrawSkyBox(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const override;
		void DrawSkySphere(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const override;

		void DrawDebugLine(const Vector3D& pStart, const Vector3D& pEnd, const HitResult& pHit) override;

		/// Draws the sky spheres.
		void DrawSkySphere();
		/// Draws the meshes.
		void DrawMeshes();
		/// Draws the sprites.
		void DrawSprites();
		/// Draws the HUD.
		void DrawHud();
		void DrawHudImage(Assets::ITexture2D* pTexture, Rectangle2D pRect, Vector2D pOrigin, Vector4D pTint) override;

		void SetSpriteShaderProgram(IShaderProgram* pShaderProgram) override;

		void SetHud(HudManager* pHud) override;
		inline HudManager* GetHud() const override { return mHud; }

		RendererType GetShaderType() const override { return IRenderer::RendererType::OPENGL; }
		DebugRenderer* GetDebugRenderer() const override { return mDebugRenderer; }

		void SetWireFrameMode(bool pWireframe) override;
		bool GetWireFrame() const override { return mWireFrameMode; }

		void SetCameraPosition(const Vector3D& pPosition) override { mCameraPosition = pPosition; }
		void AddAtmosphereComponent(AtmosphereComponent* pAtmosphereComponent) override
		{
			if (std::find(mAtmosphereComponents.begin(), mAtmosphereComponents.end(), pAtmosphereComponent) == mAtmosphereComponents.end())
			{
				mAtmosphereComponents.push_back(pAtmosphereComponent);
			}
		}
		void RemoveAtmosphereComponent(AtmosphereComponent* pAtmosphereComponent) override
		{
			mAtmosphereComponents.erase(std::remove(mAtmosphereComponents.begin(), mAtmosphereComponents.end(), pAtmosphereComponent), mAtmosphereComponents.end());
		}

		void SetPhysicsWorldForDebug(Physics::PhysicWorld* pWorld) override;

		Window* GetWindow() const override { return mWindow; }
	};
}