#pragma once

#include "Component.h"
#include "IRenderer.h"
#include <memory>

namespace Zephyrus::ActorComponent
{
	/// Represents a component that changes the navigation grid weight inside a volume.
	class NavGridModifierComponent : public Component
	{
	private:
		/// Represents the private implementation of the navigation grid modifier component.
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		/// Constructs a navigation grid modifier component.
		NavGridModifierComponent(Actor* pOwner);
		/// Destructs the navigation grid modifier component.
		virtual ~NavGridModifierComponent() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates a navigation grid modifier component.
		static Component* Create(Actor* pOwner) { return new NavGridModifierComponent(pOwner); }
		virtual std::vector<PropertyDescriptor> GetProperties() override;

		void OnStart() override;

		/// Checks whether a point is inside the volume.
		bool IsPointInsideVolume(const Vector3D& pPoint) const;
		/// Returns the weight of the modifier.
		float GetWeight() const;
	};

}