#pragma once
#include "BulletColliderComponent.h"

namespace Zephyrus::ActorComponent 
{
    /// Represents a sphere collider.
    class SphereColliderComponent : public BulletColliderComponent
    {
    private:
        float mRadius{ 1.0f };
        /// The radius currently used by the collision shape.
        float mAppliedRadius{ -1.0f };
    public:
        /// Constructs a sphere collider.
        SphereColliderComponent(Actor* pOwner);

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        void OnStart() override;
        void OnEnd() override;

        /// Creates a sphere collider.
        static Component* Create(Actor* pOwner) { return new SphereColliderComponent(pOwner); }

        std::vector<PropertyDescriptor> GetProperties() override;

        /// Sets the radius.
        void SetRadius(const float& pRadius);
    };

}
