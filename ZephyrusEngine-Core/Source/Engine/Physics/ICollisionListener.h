#pragma once
#include "Bullet/BulletColliderComponent.h"
#include "HitResult.h"

using Zephyrus::ActorComponent::BulletColliderComponent;

namespace Zephyrus::Physics 
{
	/// Represents a listener of the collision events.
	class ICollisionListener 
	{
	public:
		/// Destructs the collision listener.
		virtual ~ICollisionListener() = default;
		/// Receives a trigger enter event.
		virtual void OnTriggerEnter(BulletColliderComponent* pCollider, HitResult* pResult) {}
		/// Receives a trigger stay event.
		virtual void OnTriggerStay(BulletColliderComponent* pCollider, HitResult* pResult) {}
		/// Receives a trigger exit event.
		virtual void OnTriggerExit(BulletColliderComponent* pCollider, HitResult* pResult) {}
	};
}
