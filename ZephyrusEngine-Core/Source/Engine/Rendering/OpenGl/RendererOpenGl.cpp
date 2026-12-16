#include "pch.h"
#include "RendererOpenGl.h"
#include "SpriteComponent.h"
#include "MeshComponent.h"
#include "Transform.h"
#include "Maths.h"
#include "Actor.h"
#include "glew.h"
#include "HudManager.h"
#include "TextRenderer.h"
#include "AssetsManager.h"
#include "CameraComponent.h"
#include "../MeshOpenGL.h"
#include "../FontOpenGL.h"
#include "../TextureOpenGL.h"
#include "Material/Material.h"
#include "CubemapTextureOpenGL.h"
#include "ShaderOpenGL.h"
#include "AtmosphereComponent.h"
#include "EngineContentIds.h"
#include <algorithm>

#include "Bullet/PhysicsDebugRenderer.h"

using Zephyrus::Assets::AssetsManager;
namespace Zephyrus::Render {
	RendererOpenGl::RendererOpenGl()
		: mWireFrameMode(false)
	{
	}

	RendererOpenGl::~RendererOpenGl()
	{
		if (mSpriteVAO != nullptr) {
			delete mSpriteVAO;
		}
		if (mWindow) {
			mWindow = nullptr;
		}
		delete mHud;
		delete mDebugRenderer;
		delete mPhysicsDebugRenderer;
	}

	bool RendererOpenGl::Initialize(Window& pWindow)
	{
		mWindow = &pWindow;
		
		glewExperimental = GL_TRUE;
		if (glewInit() != GLEW_OK)
		{
			ZP_CORE_ERROR("Failed to initialize glew");
			return false;
		}
		glGetError();
		
		mSpriteVertexShader = AssetsManager::GetInstance().LoadShader(SH_HUD_IMAGE_VERT, ShaderType::VERTEX);
		mSpriteFragmentShader = AssetsManager::GetInstance().LoadShader(SH_HUD_IMAGE_FRAG, ShaderType::FRAGMENT);
		mSpriteShaderProgramTemp = AssetsManager::GetInstance().LoadShaderProgram({ mSpriteVertexShader, mSpriteFragmentShader }, "simpleSpriteSP");
		SetSpriteShaderProgram(mSpriteShaderProgramTemp);

		mSpriteVAO = new VertexArrayOpenGL(Zephyrus::Assets::SpriteVertices, 32);
		mFullscreenQuadVAO = new VertexArrayOpenGL(Zephyrus::Assets::FullscreenQuadVertices, 32);

		mFullscreenVertexShader = AssetsManager::GetInstance().LoadShader(SH_FULLSCREEN_QUAD_VERT, ShaderType::VERTEX);
		mFullscreenFragmentShader = AssetsManager::GetInstance().LoadShader(SH_FULLSCREEN_QUAD_FRAG, ShaderType::FRAGMENT);
		mFullscreenShaderProgram = AssetsManager::GetInstance().LoadShaderProgram({ mFullscreenVertexShader, mFullscreenFragmentShader }, "FullscreenQuadSP");

		mSpriteViewProj = Matrix4DRow::CreateOrtho(static_cast<float>(pWindow.GetDimensions().x), static_cast<float>(pWindow.GetDimensions().y), 0.1f, 100000);
		mView = Matrix4DRow::CreateLookAt(Vector3D(0, 0, 5), Vector3D::unitX, Vector3D::unitZ);
		mProj = Matrix4DRow::CreatePerspectiveFOV(70.0f, mWindow->GetDimensions().x, mWindow->GetDimensions().y, 0.1f, 10000.0f);

		mHud = new HudManager();
		mDebugRenderer = new DebugRenderer();
		mDebugRenderer->Initialize(*mWindow);
		mPhysicsDebugRenderer = new Physics::PhysicsDebugRenderer();

		mFrameUBO.Initialize();
		
		return true;
	}

	void RendererOpenGl::BeginDraw()
	{
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		mFrameData.CameraPos = mCameraPosition;

		mFrameData.Time = static_cast<float>(glfwGetTime());
		mFrameData.ScreenWidth = mWindow->GetDimensions().x;
		mFrameData.ScreenHeight = mWindow->GetDimensions().y;
		
		mFrameData.FogStart = mAtmosphereComponents.empty() ? 50.0f : mAtmosphereComponents[0]->GetFogStart();
		mFrameData.FogEnd   = mAtmosphereComponents.empty() ? 200.0f : mAtmosphereComponents[0]->GetFogEnd();
		mFrameData.FogColor = mAtmosphereComponents.empty() ? Vector3D(0.6f, 0.7f, 0.9f) : mAtmosphereComponents[0]->GetFogColor();
		
		mFrameUBO.UpdateData(mFrameData);
		glBindBufferBase(GL_UNIFORM_BUFFER, 0, mFrameUBO.GetBuffer());
		mSpriteViewProj = Matrix4DRow::CreateOrtho(static_cast<float>(mWindow->GetDimensions().x), static_cast<float>(mWindow->GetDimensions().y), 0.000001f, 100000);
	}

	void RendererOpenGl::Draw()
	{
		DrawSkySphere();
		DrawMeshes();
		mDebugRenderer->Draw(*this);
		mPhysicsDebugRenderer->DrawDebug(mView, mProj);
		DrawSprites();
		DrawHud();
		if (mSelectedActor)
		{
			mDebugRenderer->DrawSelectedBox(mSelectedActor->GetTransformComponent().GetWorldTransform());
		}
	}

	void RendererOpenGl::EndDraw()
	{
		glfwSwapBuffers(mWindow->GetGlfwWindow());
	}

	void RendererOpenGl::RenderActiveCamera(CameraComponent* pCam)
	{		
		if (!pCam || !pCam->GetRenderTarget()) return;

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, static_cast<int>(mWindow->GetDimensions().x), static_cast<int>(mWindow->GetDimensions().y));
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDisable(GL_DEPTH);
		mFullscreenQuadVAO->SetActive();
		mFullscreenShaderProgram->Use();
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, pCam->GetRenderTarget()->GetColorTexture());

		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		glEnable(GL_DEPTH);
		
		EndDraw();
	}

	void RendererOpenGl::Close()
	{
		delete mSpriteVAO;
	}

	void RendererOpenGl::Unload()
	{
		mSprites.clear();
		mMeshes.clear();
		if (mHud)
		{
			mHud->Unload();
		}
		mDebugRenderer->Unload();
		mSkySphereComponents.clear();
		mAtmosphereComponents.clear();
	}

	IMesh* RendererOpenGl::LoadMeshFromData(Assets::MeshData& pMeshData)
	{
		return new MeshOpenGL(pMeshData);
	}

	Assets::IFont* RendererOpenGl::LoadFont(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight)
	{
		Assets::FontOpenGL* font = new Assets::FontOpenGL();
		font->Load(pFontPath, pFileId, pPixelHeight);
		return font;
	}

	Assets::ITexture2D* RendererOpenGl::LoadTexture(const std::string& pTexturePath, const std::string& pFileId)
	{
		Assets::TextureOpenGL* texture = new Assets::TextureOpenGL();
		texture->Load(pTexturePath, pFileId);
		return texture;
	}

	Assets::ICubeMapTexture* RendererOpenGl::LoadCubemap(const std::vector<std::string>& pCubeFileIds)
	{
		Assets::CubemapTextureOpenGL* cubemap = new Assets::CubemapTextureOpenGL();
		cubemap->Load(pCubeFileIds);
		return cubemap;
	}

	IShader* RendererOpenGl::LoadShader(const std::string& pShaderPath, const std::string& pFileId, ShaderType pShaderType)
	{
		ShaderOpenGL* shader = new ShaderOpenGL();
		shader->Load(pShaderPath, pFileId, pShaderType);
		ZP_LOAD("Shader " + pShaderPath + " successfully loaded");
		return shader;
	}

	IShaderProgram* RendererOpenGl::LoadShaderProgram(std::vector<IShader*> pShaders)
	{
		ShaderProgram* program = new ShaderProgram();
		program->Compose(pShaders);
		return program;
	}

	Material::IMaterial* RendererOpenGl::CreateMaterial()
	{
		return new Material::Material();
	}

	void RendererOpenGl::AddSprite(SpriteComponent* pSprite)
	{
		int spriteDrawOrder = pSprite->GetDrawOrder();
		std::vector<SpriteComponent*>::iterator sc;
		for (sc = mSprites.begin(); sc != mSprites.end(); ++sc)
		{
			if (spriteDrawOrder < (*sc)->GetDrawOrder())
			{
				break;
			}
		}
		mSprites.insert(sc, pSprite);
	}

	void RendererOpenGl::RemoveSprite(SpriteComponent* pSprite)
	{
		std::vector<SpriteComponent*>::iterator sc;
		sc = std::find(mSprites.begin(), mSprites.end(), pSprite);
		mSprites.erase(sc);
	}

	void RendererOpenGl::AddMesh(MeshComponent* pMesh)
	{
		mMeshes.push_back(pMesh);
	}

	void RendererOpenGl::RemoveMesh(MeshComponent* pMesh)
	{
		std::vector<MeshComponent*>::iterator sc;
		sc = std::find(mMeshes.begin(), mMeshes.end(), pMesh);
		mMeshes.erase(sc);
	}

	void RendererOpenGl::AddSkySphere(SkySphereComponent* pSkySphere)
	{
		if (std::find(mSkySphereComponents.begin(), mSkySphereComponents.end(), pSkySphere) == mSkySphereComponents.end())
		{
			mSkySphereComponents.push_back(pSkySphere);
		}
	}

	void RendererOpenGl::RemoveSkySphere(SkySphereComponent* pSkySphere)
	{
		mSkySphereComponents.erase(std::remove(mSkySphereComponents.begin(), mSkySphereComponents.end(), pSkySphere), mSkySphereComponents.end());
	}

	void RendererOpenGl::SetSelectedActor(Actor* pSelectedActor)
	{
		mSelectedActor = pSelectedActor;
	}

	void RendererOpenGl::SetViewMatrix(const Matrix4DRow& pViewMatrix)
	{
		mView = pViewMatrix;
		mDebugRenderer->SetViewMatrix(pViewMatrix);
	}

	void RendererOpenGl::SetProjMatrix(const Matrix4DRow& pProjMatrix)
	{
		mProj = pProjMatrix;
		mDebugRenderer->SetProjMatrix(pProjMatrix);
	}

	void RendererOpenGl::DrawSprite(Material::MaterialInstance& pMaterial, const Matrix4DRow& pWorldTransform) const
	{
		Matrix4DRow viewProj = mView * mProj;
		pMaterial.Use(&pWorldTransform, &viewProj);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	}

	void RendererOpenGl::DrawMesh(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const
	{
		Matrix4DRow viewProj = mView * mProj;
		pMaterial.Use(&pWorldTransform, &viewProj);
		pMesh->Bind();
		if ((pMaterial.GetBaseMaterial()->GetShaderProgram()->GetShaderType() & ShaderProgramType::TESSELLATION_CONTROL) != 0)
		{
			glDrawArrays(GL_PATCHES, 0, pMesh->GetVertexCount());
		}
		else
		{
			glDrawArrays(GL_TRIANGLES, 0, pMesh->GetVertexCount());
		}
	}

	void RendererOpenGl::DrawSkyBox(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const
	{
		Matrix4DRow skyView = Matrix4DRow::DeleteTranslation(mView);
		Matrix4DRow viewProj = skyView * mProj;
		pMaterial.Use(&Matrix4DRow::Identity, &viewProj);
		mSkySphereComponents[0]->GetMesh()->Bind();
		glDrawArrays(GL_PATCHES, 0, mSkySphereComponents[0]->GetMesh()->GetVertexCount());
	}

	void RendererOpenGl::DrawSkySphere(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const
	{
		Matrix4DRow skyView = Matrix4DRow::DeleteTranslation(mView);
		Matrix4DRow viewProj = skyView * mProj;
		pMaterial.Use(&Matrix4DRow::Identity, &viewProj);

		mSkySphereComponents[0]->GetMesh()->Bind();

		glDrawArrays(GL_TRIANGLES, 0, mSkySphereComponents[0]->GetMesh()->GetVertexCount());
	}

	void RendererOpenGl::DrawDebugLine(const Vector3D& pStart, const Vector3D& pEnd, const HitResult& pHit)
	{
		ZP_CORE_ERROR("This function has been deprecated. Use AddDebugLine instead in the debug renderer.");
		return;
	}
	
	void RendererOpenGl::DrawSkySphere()
	{
		if (!mSkySphereComponents.empty()) {
			glEnable(GL_DEPTH_TEST);
			glDepthMask(GL_FALSE);
			mSkySphereComponents[0]->Draw(*this);
			glDepthMask(GL_TRUE);
		}
	}

	void RendererOpenGl::DrawMeshes()
	{
		int drawMethod = mWireFrameMode ? GL_LINE : GL_FILL;
		glPolygonMode(GL_FRONT_AND_BACK, drawMethod);
		glEnable(GL_DEPTH_TEST);
		glDisable(GL_BLEND);
		MeshComponent* activeMesh = nullptr;
		for (MeshComponent* m : mMeshes)
		{
			if (m->GetOwner()->GetState() == ActorState::Active)
			{
				m->Draw(*this);
			}
		}
	}

	void RendererOpenGl::DrawSprites()
	{
		if (mSpriteShaderProgram == nullptr)
		{
			return;
		}
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		mSpriteShaderProgram->Use();
		mSpriteShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mSpriteVAO->SetActive();

		std::sort(mSprites.begin(), mSprites.end(), [](const auto& a, const auto& b)
			{
				return a->GetDrawOrder() < b->GetDrawOrder();
			});

		for (Zephyrus::ActorComponent::SpriteComponent* sprite : mSprites) {
			Matrix4DRow world = sprite->GetWorldTransform();
			mSpriteShaderProgram->SetMatrix4Row("uWorldTransform", world);
			mSpriteShaderProgram->SetVector4f("uTint", Vector4D(1.0f, 1.0f, 1.0f, 1.0f));
			sprite->Draw(*this);
		}
	}

	void RendererOpenGl::DrawHud()
	{
		if (mHud)
		{
			glEnable(GL_CULL_FACE);
			glEnable(GL_BLEND);
			glDisable(GL_DEPTH_TEST);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			mHud->Draw(*this);
			glDisable(GL_CULL_FACE);
			glDisable(GL_BLEND);
			glEnable(GL_DEPTH_TEST);
		}
	}

	void RendererOpenGl::DrawHudImage(Assets::ITexture2D* pTexture, Rectangle2D pRect, Vector2D pOrigin, Vector4D pTint)
	{
		if (mSpriteShaderProgram == nullptr)
		{
			return;
		}

		mSpriteShaderProgram->Use();
		mSpriteShaderProgram->SetMatrix4Row("uViewProj", mSpriteViewProj);
		Vector3D adjustedPosition = Vector3D(
			pRect.position.x - (pOrigin.x * pRect.dimensions.x),
			pRect.position.y - (pOrigin.y * pRect.dimensions.y),
			0
		);
		Matrix4DRow scaleMat = Matrix4DRow::CreateScale(Vector3D(pRect.dimensions.x, pRect.dimensions.y, 0));
		Matrix4DRow world = scaleMat * Matrix4DRow::CreateTranslation(adjustedPosition);
		mSpriteShaderProgram->SetMatrix4Row("uWorldTransform", world);
		mSpriteShaderProgram->SetVector4f("uTint", pTint);
		mSpriteVAO->SetActive();
		pTexture->Bind();
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	}

	void RendererOpenGl::SetSpriteShaderProgram(IShaderProgram* pShaderProgram)
	{
		mSpriteShaderProgram = pShaderProgram;
		mSpriteShaderProgram->Use();
	}

	void RendererOpenGl::SetHud(HudManager* pHud)
	{
		mHud->Unload();
		mHud = pHud;
	}

	void RendererOpenGl::SetWireFrameMode(bool pWireframe)
	{
		mWireFrameMode = pWireframe;
	}

	void RendererOpenGl::SetPhysicsWorldForDebug(Physics::PhysicWorld* pWorld)
	{
		mPhysicsDebugRenderer->SetWorld(pWorld);
	}
}
