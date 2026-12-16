#pragma once
#include "Component.h"
#include <btBulletDynamicsCommon.h>
#include "BulletColliderComponent.h"

#include "bulletConversion.h"

#include <string>
namespace Zephyrus::ActorComponent 
{
    /// Defines the types of a rigid body.
    enum class BodyType
    {
        Dynamic,
        Static,
        Kinematic
    };

    /// Represents a rigid body simulated by Bullet.
    class BulletRigidbodyComponent : public Component
    {
    private:
        btRigidBody* mRigidBody{ nullptr };
        btCompoundShape* mCompound{ nullptr };
        std::vector<BulletColliderComponent*> mColliders;
        float mMass{ 0.0f };
        float mFriction{ 0.0f };
        float mRestitution{ 0.0f };

        bool mUseGravity{ true };
        /// The linear factor on each axis, where 0 locks the axis.
        Vector3D mLockAxes;
        /// The angular factor on each axis, where 0 locks the axis.
        Vector3D mLockAngles;

        BodyType mType{ BodyType::Dynamic };
    public:
        /// Constructs a rigid body component.
        BulletRigidbodyComponent(Actor* pOwner);
        /// Destructs the rigid body component.
        ~BulletRigidbodyComponent() override;

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        void OnStart() override;
        void OnEnd() override;

        /// Creates a rigid body component.
        static Component* Create(Actor* pOwner) { return new BulletRigidbodyComponent(pOwner); }

        std::vector<PropertyDescriptor> GetProperties() override;

        /// Adds a collider to the rigid body.
        void AddCollider(BulletColliderComponent* pCollider);
        /// Removes a collider from the rigid body.
        void RemoveCollider(BulletColliderComponent* pCollider);

        /// Clears the rigid body.
        void ClearRigidbody();

        /// Sets the mass.
        void SetMass(float pMass);

        /// Enables or disables gravity.
        void SetUseGravity(bool pUseGravity);

        /// Applies a force.
        void ApplyForce(const Vector3D& pForce);
        /// Applies an impulse.
        void ApplyImpulse(const Vector3D& pImpulse);
        /// Applies a torque.
        void ApplyTorque(const Vector3D& pTorque);
        /// Applies a torque impulse.
        void ApplyTorqueImpulse(const Vector3D& pImpulse);

        /// Returns the Bullet rigid body.
        btRigidBody* GetRigidBody() const { return mRigidBody; }

        /// Synchronizes the transform from the physics.
        void SyncTransformFromPhysics();
        /// Synchronizes the transform from the world.
        void SyncTransformFromWorld();
        /// Forces the synchronization from the actor.
        void ForceSyncFromActor();
        /// Updates the transform of a collider.
        void UpdateColliderTransform(BulletColliderComponent* pCollider);

        /// Rebuilds the rigid body.
        void Rebuild();
        /// Replaces the old shape of a collider.
        void UpdateColliderShape(BulletColliderComponent* pCollider, btCollisionShape* pOldShape);

        /// Sets the body type.
        void SetType(BodyType pType);

        /// Sets the linear factor on each axis, where 0 locks the axis.
        inline void LockAxes(const Vector3D& pLockAxes)
        {
            if (mRigidBody && mLockAxes != pLockAxes)
            {
                mLockAxes = pLockAxes;
                mRigidBody->setLinearFactor(Zephyrus::Physics::ToBtVec3(mLockAxes));
            }
        }
        /// Sets the angular factor on each axis, where 0 locks the axis.
        inline void LockAngle(const Vector3D& pLockAngle)
        {
            if (mRigidBody && mLockAngles != pLockAngle)
            {
                mLockAngles = pLockAngle;
                mRigidBody->setAngularFactor(Zephyrus::Physics::ToBtVec3(mLockAngles));
            }
        }

        /// Sets the friction.
        inline void SetFriction(float pFriction)
        {
            if (mRigidBody && mFriction != pFriction)
            {
                mFriction = pFriction;
                mRigidBody->setFriction(mFriction);
            }
        }
        /// Sets the restitution.
        inline void SetRestitution(float pRestitution)
        {
            if (mRigidBody && mRestitution != pRestitution)
            {
                mRestitution = pRestitution;
                mRigidBody->setRestitution(mRestitution);
            }
        }

        /// Returns the angular velocity.
        inline Vector3D GetAngularVelocity() const
        {
            if (mRigidBody)
            {
                btVector3 vec = mRigidBody->getAngularVelocity();
                return Vector3D(vec.x(), vec.y(), vec.z());
            }
            return  Vector3D(0);
        }
        /// Sets the angular velocity.
        inline void SetAngularVelocity(const Vector3D& pAngularVelocity)
        {
            if (mRigidBody)
            {
                mRigidBody->setAngularVelocity(Zephyrus::Physics::ToBtVec3(pAngularVelocity));
            }
        }

        /// Returns the linear velocity.
        inline Vector3D GetVelocity() const
        {
            if (mRigidBody)
            {
                btVector3 vec = mRigidBody->getLinearVelocity();
                return Vector3D(vec.x(), vec.y(), vec.z());
            }
            return Vector3D(0);
        }

        /// Sets the linear velocity.
        inline void SetVelocity(const Vector3D& pVelocity)
        {
            if (mRigidBody)
            {
                mRigidBody->setLinearVelocity(Zephyrus::Physics::ToBtVec3(pVelocity));
            }
        }

        /// Sets the world transform of the rigid body.
        inline void SetWorldTransform(const Vector3D& pPosition, const Quaternion& pRotation)
        {
            if (mRigidBody)
            {
                btTransform transform = btTransform::getIdentity();
                transform.setOrigin(Zephyrus::Physics::ToBtVec3(pPosition));
                transform.setRotation(Zephyrus::Physics::ToBtQuat(pRotation));

                mRigidBody->setWorldTransform(transform);
            }
        }
        /// Returns the world transform of the rigid body.
        inline btTransform GetWorldTransform() const
        {
            if (mRigidBody)
            {
                return mRigidBody->getWorldTransform();
            }
            return btTransform::getIdentity();
        }

        void SetActive(bool pActive) override;

        /// Converts a string to a body type.
        /// @return The matching body type, or BodyType::Dynamic if the string is unknown.
        inline BodyType StringToBodyType(const std::string& pString) {
            if (pString == "dynamic") return BodyType::Dynamic;
            if (pString == "kinematic") return BodyType::Kinematic;
            if (pString == "static") return BodyType::Static;
            return BodyType::Dynamic;
        }

        /// Converts a body type to a string.
        /// @return The matching string, or "dynamic" if the type is unknown.
        inline const char* BodyTypeToString(BodyType pState) {
            switch (pState) {
            case BodyType::Dynamic: return "dynamic";
            case BodyType::Kinematic: return "kinematic";
            case BodyType::Static:   return "static";
            }
            return "dynamic";
        }
    };
}