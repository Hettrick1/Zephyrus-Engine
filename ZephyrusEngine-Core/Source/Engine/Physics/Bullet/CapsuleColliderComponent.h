#pragma once
#include "BulletColliderComponent.h"

namespace Zephyrus::ActorComponent 
{
    /// Represents a capsule collider.
    class CapsuleColliderComponent : public BulletColliderComponent
    {
    private:
        float mRadius{ 1.0f };
        float mHeight{ 2.0f };
        /// The radius currently used by the collision shape.
        float mAppliedRadius{ -1.0f };
        /// The height currently used by the collision shape.
        float mAppliedHeight{ -2.0f };
    public:
        /// Constructs a capsule collider.
        CapsuleColliderComponent(Actor* pOwner);

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        void OnStart() override;
        void OnEnd() override;

        /// Creates a capsule collider.
        static Component* Create(Actor* pOwner) { return new CapsuleColliderComponent(pOwner); }

        std::vector<PropertyDescriptor> GetProperties() override;

        /// Sets the radius and height.
        void SetRadiusAndHeight(const float& pRadius = 1, const float& pHeight = 2);
    };

}