#pragma once

#include "Component.h"
#include "IRenderer.h"
#include <memory>

namespace Zephyrus::ActorComponent
{
	/// Represents a component that controls an actor with AI.
	class AiControllerComponent : public Component
	{
	private:
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		/// Constructs an AI controller component.
		AiControllerComponent(Actor* pOwner);
		/// Destructs the AI controller component.
		virtual ~AiControllerComponent() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates an AI controller component.
		static Component* Create(Actor* pOwner) { return new AiControllerComponent(pOwner); }
		virtual std::vector<PropertyDescriptor> GetProperties() override;

		void OnStart() override;
		void Update() override;

		/// Sets the target of the AI.
		void SetTarget(const Vector3D& pTarget);
		/// Resets the target of the AI.
		void ResetTarget();
	};

}
