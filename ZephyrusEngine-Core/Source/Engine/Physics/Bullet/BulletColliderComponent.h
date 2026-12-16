#pragma once
#include "Component.h"
#include "HitResult.h"

#include <btBulletDynamicsCommon.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>
#include <unordered_map>

namespace Zephyrus::Physics 
{ 
    class ICollisionListener; 
    struct HitResult;
}

using Zephyrus::Physics::HitResult;

namespace Zephyrus::ActorComponent 
{
    /// Represents the base class of the colliders.
    class BulletColliderComponent : public Component
    {
    protected:
        btCollisionShape* mShape{ nullptr };
        btGhostObject* mGhost{ nullptr };
        /// The overlaps found during the previous update.
        std::unordered_map<const btCollisionObject*, HitResult> mPreviousOverlaps;
        std::vector<Zephyrus::Physics::ICollisionListener*> mListeners;
        /// Whether the collider only detects overlaps.
        bool mIsQuery{ false };
        bool mIgnoreSelf{ true };
    public:
        /// Constructs a collider.
        BulletColliderComponent(Actor* pOwner, const std::string& pName = "");
        /// Destructs the collider.
        virtual ~BulletColliderComponent();

        virtual void Deserialize(Serialization::IDeserializer& pReader) override;
        void BeginSerialize(Serialization::ISerializer& pWriter) override;
        virtual void Serialize(Serialization::ISerializer& pWriter) override;
        void EndSerialize(Serialization::ISerializer& pWriter) override;

        void OnStart() override;
        void OnEnd() override;

        void SetActive(bool pActive) override;

        /// Returns the collision shape.
        btCollisionShape* GetShape() const { return mShape; }

        /// Creates the collider without a rigid body.
        void CreateColliderWithoutBody();
        /// Clears the ghost object.
        void ClearGhostObject();

        /// Sets whether the collider is a query.
        virtual void SetIsQuery(bool pIsQuery);
        /// Checks whether the collider is a query.
        inline bool GetIsQuery() const { return mIsQuery; }

        /// Updates the overlaps of the trigger.
        void UpdateTrigger();
        /// Updates the world transform of the collider.
        void UpdateWorldTransform();

        /// Rebuilds the collider.
        void RebuildCollider();

    public:
        /// Adds a collision listener.
        void AddListener(Zephyrus::Physics::ICollisionListener* pListener);
        /// Removes a collision listener.
        void RemoveListener(Zephyrus::Physics::ICollisionListener* pListener);

    public:
        /// Notifies the listeners that a collision has started.
        void NotifyListenersStarted(HitResult* pInfos);
        /// Notifies the listeners that a collision is ongoing.
        void NotifyListenersStay(HitResult* pInfos);
        /// Notifies the listeners that a collision has ended.
        void NotifyListenersEnded(HitResult* pInfos);
    };
}