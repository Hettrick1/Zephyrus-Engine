#pragma once
#include "ActorState.h"
#include "Transform.h"
#include "Bullet/BulletRigidbodyComponent.h"
#include "ISceneContext.h"
#include <vector>
#include <algorithm>
#include <string_view>
#include "JSONUtils.h"

namespace Zephyrus::Scenes
{
	class Scene;
}

using Zephyrus::Scenes::Scene;

namespace Zephyrus::ActorComponent
{
	class Component;

	/// Represents an entity in a scene that owns a transform and a set of components.
	class Actor
	{
	protected:
		ISceneContext* mContext{ nullptr };
		Scene& mScene;
		Transform mTransformComponent;
		BulletRigidbodyComponent* mRigidbody{ nullptr };
		std::vector<Component*> mComponents;
		/// The components waiting to be added.
		std::vector<Component*> mPendingComponents;
		std::string mName{ "" };
		std::string mPrefab{ "" };
		std::string mUUID{ "" };
		std::vector<std::string> mTags;
		std::vector<std::string> mComponentsIds;
		float mLod{ 0 };
		ActorState mState;
		bool mIsSelected{ false };
		/// Whether the components are being updated.
		bool mIsUpdatingComponents{ false };
	public:
		/// Constructs an actor in the given scene.
		Actor(ISceneContext* pSceneContext, Scene& pScene, Vector3D pPosition = 0, Vector3D pSize = 1, Quaternion pRotation = Quaternion(0, 0), std::string pName = "");
		/// Destructs the actor.
		virtual ~Actor();

		/// Starts the actor.
		virtual void Start();
		/// Updates the actor.
		virtual void Update();
		/// Destroys the actor.
		virtual void Destroy();

		/// Deserializes the actor.
		virtual void Deserialize(Serialization::IDeserializer& pReader);
		/// Serializes the actor.
		virtual void Serialize(Serialization::ISerializer& pWriter);
		/// Serializes the actor as a prefab.
		virtual void SerializePrefab(const std::string& pFilePath);

		/// Attaches the actor to a scene.
		void AttachScene(const Scene& pScene);
		/// Adds a component to the actor.
		void AddComponent(Component* pComponent);
		/// Removes a component from the actor.
		void RemoveComponent(Component* pComponent);
		/// Sets the state of the actor.
		void SetActive(const ActorState& pState);
		/// Sets the position of the actor.
		void SetPosition(const Vector3D& pPosition);
		/// Sets the size of the actor.
		void SetSize(const Vector3D& pSize);
		/// Sets the rotation of the actor.
		void SetRotation(const Quaternion& pRotation);
		/// Rotates the actor around the X axis, in degrees.
		void RotateX(float pAnle);
		/// Rotates the actor around the Y axis, in degrees.
		void RotateY(float pAngle);
		/// Rotates the actor around the Z axis, in degrees.
		void RotateZ(float pAngle);

		/// Sets the name of the actor.
		void SetName(const std::string& pName);
		/// Sets the UUID of the actor.
		void SetUUID(const std::string& pUUID);
		/// Sets the prefab name of the actor.
		void SetPrefab(const std::string& pPrefab);
		/// Sets the rigid body of the actor.
		void SetRigidBody(BulletRigidbodyComponent* pRigidbody);
		/// Adds a tag to the actor.
		void AddTag(std::string_view  pTag);
		/// Removes a tag from the actor.
		void RemoveTag(std::string_view pTag);
		/// Checks whether the actor has a tag.
		inline bool HasTag(std::string_view pTag) const
		{
			return std::find(mTags.begin(), mTags.end(), pTag) != mTags.end();
		}

		/// Adds a component ID to the actor.
		void AddComponentId(std::string_view  pId);
		/// Removes a component ID from the actor.
		void RemoveComponentId(std::string_view pId);
		/// Checks whether the actor has a component ID.
		inline bool HasComponentId(std::string_view pId) const
		{
			return std::find(mComponentsIds.begin(), mComponentsIds.end(), pId) != mComponentsIds.end();
		}
		/// Returns a copy of the component ID list.
		inline std::vector<std::string> GetComponentsIds() const { return mComponentsIds; }

		/// Returns a copy of the component list.
		inline std::vector<Component*> GetComponents() const { return mComponents; }
		/// Returns the current state of the actor.
		inline ActorState GetState() const { return mState; }
		/// Returns the scene that contains the actor.
		inline Scene& GetScene() const { return mScene; }
		/// Returns the transform component of the actor.
		inline Transform& GetTransformComponent() { return mTransformComponent; }
		/// Returns the rigid body of the actor, or nullptr if none is set.
		/// @return The rigid body of the actor, or nullptr if none is set.
		inline BulletRigidbodyComponent* GetRigidBody() const { return mRigidbody; }
		/// Returns a copy of the tag list.
		inline std::vector<std::string> GetTag() const { return mTags; }
		/// Returns the LOD value of the actor.
		inline float GetLod() const { return mLod; }
		/// Returns the UUID of the actor.
		inline std::string GetUUID() const { return mUUID; }
		/// Returns the name of the actor.
		inline std::string GetName() const { return mName; }
		/// Returns the prefab name of the actor.
		inline std::string GetPrefabName() const { return mPrefab; }
		/// Returns the position of the actor.
		inline Vector3D GetPosition() const { return mTransformComponent.GetPosition(); }
		/// Returns the size of the actor.
		inline Vector3D GetSize() const { return mTransformComponent.GetSize(); }
		/// Returns the rotation of the actor as Euler angles, in degrees.
		inline Vector3D GetRotationEuler() const { return mTransformComponent.GetRotation().ToEuler(); }
		/// Sets the selection status of the actor.
		inline void SetSelected(bool pSelected) { mIsSelected = pSelected; }
		/// Checks whether the actor is selected.
		inline bool GetIsSelected() const { return mIsSelected; }
		/// Returns the scene context of the actor.
		inline ISceneContext* GetSceneContext() const { return mContext; }

		/// Returns the component that matches an ID.
		Component* GetComponentWithId(const std::string& pId) const;

		/// Returns the first component of a given type.
		/// @return The first matching component, or nullptr if none is found.
		template<typename  C>
		C* GetComponentOfType() const
		{
			C* result = nullptr;
			for (Component* component : mComponents)
			{
				result = dynamic_cast<C*>(component);
				if (result != nullptr) return result;
			}
			return nullptr;
		}
		/// Returns all components of a given type.
		template<typename  C>
		std::vector<C*> GetAllComponentOfType() const
		{
			std::vector<C*> result;
			for (Component* component : mComponents)
			{
				if (auto comp = dynamic_cast<C*>(component))
				{
					result.push_back(comp);
				}
			}
			return result;
		}
	};
}
