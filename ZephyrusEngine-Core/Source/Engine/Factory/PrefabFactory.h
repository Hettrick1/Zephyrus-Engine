#pragma once
#include "IPrefabFactory.h"

namespace Zephyrus::Factory 
{
	/// Represents a factory that creates actors from prefabs.
	class PrefabFactory : public IPrefabFactory
	{
	private:
		ComponentFactory* mComponentFactory{ nullptr };
		ISceneContext* mSceneContext{ nullptr };

		/// The parent IDs of the components waiting to be attached.
		std::unordered_map<Component*, std::string> mParentMapTemp;

	public:
		/// Constructs a prefab factory.
		explicit PrefabFactory(ISceneContext* pSceneContext, ComponentFactory* pComponentFactory);
		/// Destructs the prefab factory.
		~PrefabFactory() override = default;

		Actor* SpawnActorFromPrefab(Scene* pScene, const std::string& pPrefabId, const Vector3D& pInitialPos = 0, const Vector3D& pInitialRot = 0, const Vector3D& pInitialSize = 1) override;
		Actor* InitPrefab(Scene* pScene, const std::string& pPrefabId) override;
		std::vector<std::string> GetPrefabFiles(const std::string& pFolderPath) override;
		Component* CreateAndAttachComponent(Serialization::IDeserializer& pReader, Actor* pActor, bool pDoDeserialize = true) override;

		void AddParentToAttach(Component* pComp, const std::string& pParentId) override;
		void AttachComponentToParent(Actor* pActor) override;
	};

}