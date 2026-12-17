#pragma once
#include <vector>
#include "Scene.h"
#include "ISceneContext.h"

using Zephyrus::Factory::ComponentFactory;
using Zephyrus::Factory::IPrefabFactory;
using Zephyrus::Factory::ISceneFactory;
using Zephyrus::Factory::ISerializationFactory;

namespace Zephyrus::Scenes 
{
	/// Represents the manager of the active scene.
	class SceneManager : public ISceneContext
	{
	public:
		ComponentFactory* mComponentFactory{ nullptr };
		IPrefabFactory* mPrefabFactory{ nullptr };
		ISceneFactory* mSceneFactory{ nullptr };
		ISerializationFactory* mSerializationFactory{ nullptr };
		Render::IRenderer* mRenderer{ nullptr };

		Scene* ActiveScene{ nullptr };
		bool mIsSceneLoaded{ false };
		/// Constructs a scene manager.
		SceneManager(Render::IRenderer* pRenderer = nullptr);
		SceneManager(const SceneManager&) = delete;
		SceneManager& operator=(const SceneManager&) = delete;
		/// Destructs the scene manager.
		~SceneManager() override;

		/// Loads a scene and sets it as the active scene.
		void LoadScene(Scene* pScene, bool pCallPostStart = true);
		/// Loads a splash screen scene.
		void LoadSplashScreen(Scene* pScene, Zephyrus::Render::IRenderer* pRenderer);
		void LoadSceneFromFileId(const std::string& pSceneFileId, Zephyrus::Render::IRenderer* pRenderer = nullptr, bool pCallPostStart = true) override;

		/// Starts the active scene.
		void StartScene();
		/// Runs the post-start step of the active scene.
		void PostStartScene();

		/// Updates the active scene.
		void Update(float pDetltaTime);
		/// Updates the debug elements of the active scene.
		void DebugUpdate();
		/// Renders all the elements of the active scene.
		void RenderAll();

		/// Begins the rendering of the active scene.
		void BeginRender();
		/// Renders the active scene.
		void RenderScene();
		/// Ends the rendering of the active scene.
		void EndRender();

		/// Updates the inputs of the active scene.
		void UpdateInput();

		/// Checks whether a scene is loaded.
		bool SceneLoaded();

		/// Unloads the active scene.
		void Unload();

		Zephyrus::Physics::PhysicWorld* GetPhysicsWorld() override;
		Zephyrus::Render::IRenderer* GetRenderer() override;
		CameraManager* GetCameraManager() override;
		Zephyrus::Factory::ComponentFactory* GetComponentFactory() override;
		Zephyrus::Factory::IPrefabFactory* GetPrefabFactory() override;
		Zephyrus::Factory::ISceneFactory* GetSceneFactory() override;
		Zephyrus::Scenes::Scene* GetActiveScene() override;
		Zephyrus::Factory::ISerializationFactory* GetSerializationFactory() override;
		Zephyrus::Inputs::InputManager* GetInputManager() override;
		virtual Zephyrus::AI::NavGridManager* GetNavGridManager() override;
		void SetSceneLoaded(bool pSceneLoaded) override;
	};
}