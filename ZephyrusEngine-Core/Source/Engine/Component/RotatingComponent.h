#pragma once

#include "Component.h"
#include "IRenderer.h"
#include "Interface/IMesh.h"

namespace Zephyrus::ActorComponent
{
    /// Represents a component that rotates an actor.
    class RotatingComponent : public Component
    {
    private:
        Vector3D mRotationRate{ 1.0f, 1.0f, 1.0f };
    public:
        /// Constructs a rotating component.
        RotatingComponent(Actor* pOwner);
        /// Destructs the rotating component.
        virtual ~RotatingComponent() override;

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        /// Creates a rotating component.
        static Component* Create(Actor* pOwner) { return new RotatingComponent(pOwner); }
        virtual std::vector<PropertyDescriptor> GetProperties() override;

        void OnStart() override;
        void Update() override;
        void OnEnd() override;
    };
}
