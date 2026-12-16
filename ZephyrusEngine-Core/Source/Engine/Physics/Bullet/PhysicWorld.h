#pragma once
#include <btBulletDynamicsCommon.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>

#include "BulletRigidbodyComponent.h"

#include <vector>
namespace Zephyrus::Physics
{
    using Zephyrus::ActorComponent::BulletRigidbodyComponent;
    using Zephyrus::ActorComponent::BulletColliderComponent;
    using Zephyrus::ActorComponent::Actor;

    /// Represents the physics world.
    class PhysicWorld
    {
    private:
        btBroadphaseInterface* mBroadphase{ nullptr };
        btDefaultCollisionConfiguration* mCollisionConfig{ nullptr };
        btCollisionDispatcher* mDispatcher{ nullptr };
        btSequentialImpulseConstraintSolver* mSolver{ nullptr };
        btDiscreteDynamicsWorld* mWorld{ nullptr };
        btGhostPairCallback* mGhostCallback{ nullptr };

        std::vector<BulletRigidbodyComponent*> mRigidbodies;
        std::vector<BulletColliderComponent*> mColliders;

    public:
        /// Constructs the physics world.
        PhysicWorld();
        /// Destructs the physics world.
        ~PhysicWorld();

        /// Updates the physics simulation.
        void Update(float pDetltaTime);
        /// Unloads the physics world.
        void Unload();

        /// Adds a ghost object to the world.
        void AddGhostObject(btGhostObject* pGhost);
        /// Removes a ghost object from the world.
        void RemoveGhostObject(btGhostObject* pGhost);
        /// Adds a rigid body to the world.
        void AddRigidbody(BulletRigidbodyComponent* pRigidbody);
        /// Removes a rigid body from the world.
        void RemoveRigidbody(BulletRigidbodyComponent* pRigidbody);
        /// Adds a collider to the world.
        void AddCollider(BulletColliderComponent* pCollider);
        /// Removes a collider from the world.
        void RemoveCollider(BulletColliderComponent* pCollider);

        /// Checks whether a line trace hits something.
        bool LineTrace(const Vector3D& pStart, const Vector3D& pEnd, HitResult& pOutHit, std::vector<Actor*> pIgnoreActors = {});
        /// Checks whether a box trace hits something.
        bool BoxTrace(const Vector3D& pStart, const Vector3D& pEnd, const Vector3D& pExtents, HitResult& pOutHit, std::vector<Actor*> pIgnoreActors = {});
        /// Checks whether a box overlaps something.
        bool BoxOverlap(const Vector3D& pLocation, const Vector3D& pHalfExtents, HitResult& pOutHit, std::vector<Actor*> pIgnoreActors = {});

        /// Returns the Bullet world.
        btDiscreteDynamicsWorld* GetWorld() { return mWorld; }
    };

}