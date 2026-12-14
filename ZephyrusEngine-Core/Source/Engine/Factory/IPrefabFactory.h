#pragma once

#include "Actor.h"
#include "ComponentFactory.h"
#include <string>

namespace Zephyrus::Debug
{
	class Log;
}
namespace Zephyrus::Scenes
{
	class Scene;
}

using Zephyrus::ActorComponent::Actor;
using Zephyrus::ActorComponent::Component;
using Zephyrus::Debug::Log;

namespace Zephyrus::Factory 
{

	/// Represents a factory that creates actors from prefabs.
	class IPrefabFactory
	{
	public:
		/// Destructs the prefab factory.
		virtual ~IPrefabFactory() = default;

		/// Spawns an actor from a prefab.
		/// @param pInitialRot The initial rotation as Euler angles, in degrees.
		virtual Actor* SpawnActorFromPrefab(Scene* pScene, const std::string& pPrefabName, const Vector3D& pInitialPos = 0, const Vector3D& pInitialRot = 0, const Vector3D& pInitialSize = 1) = 0;
		/// Initializes an actor from a prefab.
		virtual Actor* InitPrefab(Scene* pScene, const std::string& pPrefabName) = 0;
		/// Returns the prefab files of a folder.
		virtual std::vector<std::string> GetPrefabFiles(const std::string& folderPath) = 0;
		/// Creates a component from serialized data and attaches it to an actor.
		virtual Component* CreateAndAttachComponent(Serialization::IDeserializer& reader, Actor* actor, bool doDeserialize = true) = 0;
		/// Stores the parent ID of a component to attach it later.
		virtual void AddParentToAttach(Component* comp, const std::string& id) = 0;
		/// Attaches the components of an actor to their parents.
		virtual void AttachComponentToParent(Actor* actor) = 0;
	};

}