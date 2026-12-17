#pragma once
#include "IRenderer.h"
#include <vector>
#include <unordered_map>
#include "AssetsManager.h"
#include "Physics/Bullet/PhysicWorld.h"
#include "Physics/Bullet/PhysicsDebugRenderer.h"
#include "CameraManager.h"
#include "InputManager.h"
#include "AI/NavGridManager.h"

namespace Zephyrus::ActorComponent
{
	class Actor;
}
namespace Zephyrus
{
	class ISceneContext;
}
namespace Zephyrus::Inputs
{
	class InputManager;
}

using Zephyrus::ActorComponent::Actor;
using Zephyrus::ActorComponent::ActorState;
using Zephyrus::Physics::PhysicsDebugRenderer;
using Zephyrus::Physics::PhysicWorld;

namespace Zephyrus::Scenes 
{
	/// Represents a scene that contains actors and manages their lifecycle.
	class Scene
	{
	protected:
		ISceneContext* mContext{ nullptr };
		std::string mTitle;
		std::string mFilePath;
		std::string mPlayerPrefabName;
		Render::IRenderer* mRenderer;
		/// The actors indexed by their ID.
		std::unordered_map<std::string, Actor*> mActors;
		std::vector<Actor*> mAllActors;
		/// The actors waiting to be added.
		std::vector<Actor*> mPendingActors;
		/// Whether the actors are being updated.
		bool mIsUpdatingActor;
		bool mIsSceneLoaded{ false };
		Actor* mPlayerRef{ nullptr };
		Actor* mPlayerStart{ nullptr };
		bool mSaved{ true };
		PhysicWorld* mPhysicWorld{ nullptr };
		CameraManager* mCameraManager{ nullptr };
		Inputs::InputManager* mInputManager{ nullptr };
		AI::NavGridManager* mNavGridManager{ nullptr };

	public:
		/// Constructs a scene.
		Scene(ISceneContext* pContext, std::string pTitle = "Scene");
		/// Destructs the scene.
		virtual ~Scene() = default;
		/// Starts the scene.
		virtual void Start();
		/// Runs the post-start step of the scene.
		virtual void PostStart();
		/// Updates the scene and its actors.
		virtual void Update(float pDeltaTime);
		/// Updates the debug elements of the scene.
		virtual void DebugUpdate();
		/// Renders the scene.
		virtual void Render();
		/// Updates the inputs of the scene.
		virtual void UpdateInputs();
		/// Sets whether the scene is loaded.
		void SetSceneLoaded(bool pSceneLoaded);
		/// Sets the renderer of the scene.
		void SetRenderer(Render::IRenderer* pRenderer);
		/// Begins the rendering of the scene.
		void BeginRender();
		/// Renders only the current scene.
		void RenderCurrentSceneOnly();
		/// Ends the rendering of the scene.
		void EndRender();
		/// Unloads the resources of the scene.
		virtual void Unload();
		/// Closes the scene.
		virtual void Close();
		/// Saves the scene to a file.
		void SaveTo(const std::string& pFilePath);
		/// Sets the player start actor.
		void SetPlayerStart(Actor* pPlayerStart);
		/// Sets the file path of the scene.
		void SetFilePath(const std::string& pFilePath);
		/// Saves the scene to its file.
		void SaveScene();

	public:
		/// Adds an actor to the scene.
		virtual void AddActor(Actor* pActor);
		/// Updates all the actors of the scene.
		virtual void UpdateAllActors();
		/// Removes an actor from the scene.
		virtual void RemoveActor(Actor* pActor);
		/// Removes the actor that matches an ID.
		virtual void RemoveActorWithID(const std::string& pId);

		/// Returns the actor that matches an ID.
		Actor* GetActorWithID(const std::string& pID);

		/// Returns the actors that have a tag.
		std::vector<Actor*> GetAllActorsWithTag(const std::string& tag) const;


		/// Returns the player actor.
		inline Actor* GetPlayerRef() const { return mPlayerRef; }

		/// Returns a copy of the actor list.
		inline std::vector<Actor*> GetAllActors() const { return mAllActors; }
		/// Returns the title of the scene.
		inline std::string GetTitle() const { return mTitle; }
		/// Sets whether the scene has no unsaved changes.
		inline void SetIsSaved(const bool& pSaved) { mSaved = pSaved; }
		/// Checks whether the scene has no unsaved changes.
		inline bool GetIsSaved() const { return mSaved; }
		/// Returns the physics world.
		inline PhysicWorld* GetPhysicWorld() const { return mPhysicWorld; }
		/// Returns the camera manager.
		inline CameraManager* GetCameraManager() const { return mCameraManager; }
		/// Returns the navigation grid manager.
		inline AI::NavGridManager* GetNavGridManager() const { return mNavGridManager; }
		/// Checks whether the scene is loaded.
		inline bool GetSceneLoaded() const { return mIsSceneLoaded; }
		/// Returns the input manager.
		inline Inputs::InputManager* GetInputManager() const { return mInputManager; }
	public:
		/// Returns the renderer.
		inline Render::IRenderer* GetRenderer() const { return mRenderer; }
	};
}
