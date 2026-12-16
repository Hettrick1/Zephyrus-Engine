#pragma once
#include "BulletColliderComponent.h"

namespace Zephyrus::ActorComponent 
{
    /// Represents a cube collider.
    class CubeColliderComponent : public BulletColliderComponent
    {
    private:
        Vector3D mHalfExtents{ 1.0f };
        /// The half extents currently used by the collision shape.
        Vector3D mAppliedHalfExtents{ -1.0f };
    public:
        /// Constructs a cube collider.
        CubeColliderComponent(Actor* pOwner);

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        void OnStart() override;
        void OnEnd() override;

        /// Creates a cube collider.
        static Component* Create(Actor* pOwner) { return new CubeColliderComponent(pOwner); }

        std::vector<PropertyDescriptor> GetProperties() override;

        /// Sets the half extents.
        void SetHalfExtents(const Vector3D& pHalfExtents);
    };

}
