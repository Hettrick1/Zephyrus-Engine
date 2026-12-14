#pragma once

#include "Vector3D.h"

namespace Zephyrus::ActorComponent
{
    class BulletColliderComponent;
    class Actor;
}

namespace Zephyrus::Physics
{
    /// Represents the result of a physics query.
    struct HitResult 
    {
        bool HasHit{ false };
        Vector3D HitPoint{ Vector3D::zero };
        Vector3D Normal{ Vector3D::zero };
        Zephyrus::ActorComponent::Actor* HitActor{ nullptr };
        Zephyrus::ActorComponent::BulletColliderComponent* HitCollider{ nullptr };
        float Distance{ 0.0f };

        friend auto operator<=>(const HitResult& a, const HitResult& b) = default;

        /// Resets the result to its default values.
        inline void Reset() 
        {
            HasHit = false;
            HitPoint = Vector3D::zero;
            Normal = Vector3D::zero;
            HitActor = nullptr;
            HitCollider = nullptr;
            Distance = 0.0f;
        }
    };
}