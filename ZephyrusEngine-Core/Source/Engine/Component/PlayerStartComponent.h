#pragma once
#include "Quaternion.h"
#include "Matrix4DRow.h"
#include "Component.h"

namespace Zephyrus::ActorComponent
{
	/// Represents the start point of the player.
	class PlayerStartComponent : public Component
	{
	private:
		std::string mPlayerPrefabId;
	public:
		/// Constructs a player start component.
		PlayerStartComponent(Actor* pOwner, int updateOder = 0);
		/// Destructs the player start component.
		~PlayerStartComponent() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		void OnEnd() override;

		std::vector<PropertyDescriptor> GetProperties() override;

		/// Creates a player start component.
		static Component* Create(Actor* pOwner) { return new PlayerStartComponent(pOwner); }

		/// Sets the prefab name of the player.
		inline void SetPlayerPrefabName(const std::string& pPlayerPrefabId) { mPlayerPrefabId = pPlayerPrefabId; }
		/// Returns the prefab name of the player.
		inline std::string GetPlayerPrefabName() const
		{
			return mPlayerPrefabId;
		}
	};
}
