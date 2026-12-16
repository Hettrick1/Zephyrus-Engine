#pragma once

#include "Actor.h"
#include "AtmosphereComponent.h"
#include "Rectangle.h"
#include "Window.h"
#include "Matrix4DRow.h"
#include "Vector4D.h"
#include "../Interface/IShader.h"
#include "../Interface/IShaderProgram.h"
#include "../Material/MaterialInstance.h"

namespace Zephyrus::ActorComponent
{
	class SpriteComponent;
	class MeshComponent;
	class SkySphereComponent;
	class CameraComponent;
	class AtmosphereComponent;
}

namespace Zephyrus::Assets
{
	struct MeshData;
	class IMesh;
	class IFont;
	class ITexture2D;
	class ICubeMapTexture;
}

namespace Zephyrus::UI {
	class HudManager;
}

namespace Zephyrus::Physics
{
	struct HitResult;
}

namespace Zephyrus::Debug {
	struct DebugLine;
}

namespace Zephyrus::Material
{
	class IMaterial;
}

using Zephyrus::ActorComponent::Actor;
using Zephyrus::ActorComponent::SpriteComponent;
using Zephyrus::ActorComponent::MeshComponent;
using Zephyrus::ActorComponent::SkySphereComponent;
using Zephyrus::ActorComponent::CameraComponent;
using Zephyrus::ActorComponent::AtmosphereComponent;
using Zephyrus::Application::Window;
using Zephyrus::UI::HudManager;

namespace Zephyrus::Render {

	class DebugRenderer;

	/// Represents the renderer that draws the scene.
	class IRenderer
	{
	public:
		/// Defines the types of a renderer.
		enum class RendererType
		{
			SDL,
			OPENGL
		};
		/// Destructs the renderer.
		virtual ~IRenderer() = default;

		/// Initializes the renderer with a window.
		virtual bool Initialize(Window& pWindow) = 0;
		/// Begins the drawing of a frame.
		virtual void BeginDraw() = 0;
		/// Draws the frame.
		virtual void Draw() = 0;
		/// Ends the drawing of a frame.
		virtual void EndDraw() = 0;

		/// Loads a mesh from mesh data.
		virtual Assets::IMesh* LoadMeshFromData(Assets::MeshData& pMeshData) = 0;
		/// Loads a font.
		virtual Assets::IFont* LoadFont(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight = 128) = 0;
		/// Loads a 2D texture.
		virtual Assets::ITexture2D* LoadTexture(const std::string& pTexturePath, const std::string& pFileId) = 0;
		/// Loads a cube map texture.
		virtual Assets::ICubeMapTexture* LoadCubemap(const std::vector<std::string>& pCubeFileIds) = 0;
		/// Loads a shader.
		virtual IShader* LoadShader(const std::string& pShaderPath, const std::string& pFileId, ShaderType pShaderType) = 0;
		/// Creates a shader program from a list of shaders.
		virtual IShaderProgram* LoadShaderProgram(std::vector<IShader*> pShaders) = 0;
		/// Creates a material.
		virtual Material::IMaterial* CreateMaterial() = 0;

		/// Renders the scene from a camera.
		virtual void RenderActiveCamera(CameraComponent* pCam) {}

		/// Closes the renderer.
		virtual void Close() = 0;
		/// Unloads the renderer.
		virtual void Unload() = 0;

		/// Adds a sprite to the renderer.
		virtual void AddSprite(SpriteComponent* pSprite) = 0;
		/// Removes a sprite from the renderer.
		virtual void RemoveSprite(SpriteComponent* pSprite) = 0;

		/// Adds a mesh to the renderer.
		virtual void AddMesh(MeshComponent* pMesh) = 0;
		/// Removes a mesh from the renderer.
		virtual void RemoveMesh(MeshComponent* pMesh) = 0;

		/// Adds a sky sphere to the renderer.
		virtual void AddSkySphere(SkySphereComponent* pSkySphere) = 0;
		/// Removes a sky sphere from the renderer.
		virtual void RemoveSkySphere(SkySphereComponent* pSkySphere) = 0;

		/// Sets the shader program of the sprites.
		virtual void SetSpriteShaderProgram(IShaderProgram* pShaderProgram) {}
		/// Sets the view matrix.
		virtual void SetViewMatrix(const Matrix4DRow& pViewMatrix) {}
		/// Sets the projection matrix.
		virtual void SetProjMatrix(const Matrix4DRow& pProjMatrix) {}

		/// Sets the selected actor.
		virtual void SetSelectedActor(Actor* pSelectedActor) {};

		/// Returns the type of the renderer.
		virtual RendererType GetShaderType() const = 0;

		/// Draws a sprite.
		virtual void DrawSprite(Material::MaterialInstance& pMaterial, const Matrix4DRow& pWorldTransform) const = 0;
		/// Draws a mesh.
		virtual void DrawMesh(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const = 0;
		/// Draws a skybox.
		virtual void DrawSkyBox(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const = 0;
		/// Draws a sky sphere.
		virtual void DrawSkySphere(Material::MaterialInstance& pMaterial, Assets::IMesh* pMesh, const Matrix4DRow& pWorldTransform) const = 0;

		/// Draws an image of the HUD.
		virtual void DrawHudImage(Assets::ITexture2D* pTexture, Rectangle2D pRect, Vector2D pOrigin, Vector4D pTint) = 0;
		/// Draws a debug box.
		virtual void DrawDebugBox(Vector3D& pMin, Vector3D& pMax, Matrix4DRow pWorldTransform) {}
		/// Draws a debug line.
		virtual void DrawDebugLine(const Vector3D& pStart, const Vector3D& pEnd, const HitResult& pHit) {}

		/// Sets the HUD manager.
		virtual void SetHud(HudManager* pHud) {};
		/// Returns the HUD manager.
		virtual inline HudManager* GetHud() const { return nullptr; };

		/// Returns the debug renderer.
		virtual DebugRenderer* GetDebugRenderer() const { return nullptr; }

		/// Enables or disables the wireframe mode.
		virtual void SetWireFrameMode(bool pWireframe) {}
		/// Checks whether the wireframe mode is enabled.
		virtual inline bool GetWireFrame() const { return false; }

		/// Sets the position of the camera.
		virtual void SetCameraPosition(const Vector3D& pPosition) = 0;
		/// Adds an atmosphere component to the renderer.
		virtual void AddAtmosphereComponent(AtmosphereComponent* pAtmosphereComponent) = 0;
		/// Removes an atmosphere component from the renderer.
		virtual void RemoveAtmosphereComponent(AtmosphereComponent* pAtmosphereComponent) = 0;

		/// Sets the physics world to draw for debug.
		virtual void SetPhysicsWorldForDebug(Physics::PhysicWorld* pWorld) = 0;

		/// Returns the window.
		virtual Window* GetWindow() const = 0;
	};
}