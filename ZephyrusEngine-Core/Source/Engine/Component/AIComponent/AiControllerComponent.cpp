#include "pch.h"
#include "AiControllerComponent.h"
#include "AI/NavGridManager.h"
#include "DebugRenderer.h"
#include "Physics/Bullet/PhysicWorld.h"
#include "Physics/Bullet/bulletConversion.h"
#include "Timer.h"

namespace Zephyrus::ActorComponent
{
	/// Represents the private implementation of the AI controller component.
	struct AiControllerComponent::Impl
	{
		Impl() = default;

		/// The position to move to, if any.
		std::optional<Vector3D> mTarget{ std::nullopt };

		/// The nodes to follow to reach the target.
		std::vector<AI::GridNode*> mPath;
		/// The node that the actor is moving towards.
		AI::GridNode* mCurrentNodeTarget{ nullptr };
		/// The index of the current node in the path.
		unsigned int mNodeIndex{ 0u };

		bool mRecomputePath{ false };
		bool mShouldMove{ true };

		/// The squared distance to the current node when it was chosen.
		float mLastDistance{ 0.0f };
		/// Whether the next node is higher, so the actor must reach it precisely.
		bool mNeedPreciseMovements{ false };
	};

	AiControllerComponent::AiControllerComponent(Actor* pOwner)
		: Component(pOwner, "AiControllerComponent"), mImpl(std::make_unique<Impl>())
	{
	}

	AiControllerComponent::~AiControllerComponent()
	{
	}

	void AiControllerComponent::Deserialize(Serialization::IDeserializer& pReader)
	{
		Component::Deserialize(pReader);
	}

	void AiControllerComponent::Serialize(Serialization::ISerializer& pWriter)
	{
		Component::BeginSerialize(pWriter);
		Component::EndSerialize(pWriter);
	}

	std::vector<PropertyDescriptor> AiControllerComponent::GetProperties()
	{
		return {};
	}

	void AiControllerComponent::OnStart()
	{
		mOwner->AddTag("AI");
	}

	void AiControllerComponent::Update()
	{
		if (mImpl->mTarget)
		{
			if (mImpl->mRecomputePath)
			{
				mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->FlushDebugBoxes(10);
				mImpl->mPath.clear();
				mImpl->mCurrentNodeTarget = nullptr;
				mImpl->mNodeIndex = 0;
				auto startNode = mOwner->GetSceneContext()->GetNavGridManager()->GetNearestNodeFromWorldPosition(mOwner->GetPosition());
				auto endNode = mOwner->GetSceneContext()->GetNavGridManager()->GetNearestNodeFromWorldPosition(mImpl->mTarget.value());
				if (startNode == endNode || !startNode || !endNode)
				{
					mImpl->mShouldMove = false;
					return;
				}
				mImpl->mPath = mOwner->GetSceneContext()->GetNavGridManager()->GetShortestPath(startNode, endNode);

				mOwner->GetSceneContext()->GetNavGridManager()->SmoothPath(mImpl->mPath);

				if (mImpl->mPath.empty())
				{
					ZP_WARN("Path Empty");
					return;
				}

				for (auto node : mImpl->mPath)
				{
					Debug::DebugBox box = Debug::DebugBox(node->NodePosition, Vector3D(0.25), {}, Vector3D(1.0, 0.5, 0.0));
					mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->AddDebugBox(box, 10);
				}

				mImpl->mCurrentNodeTarget = mImpl->mPath[mImpl->mNodeIndex];
				if (mImpl->mPath.size() > 1)
				{
					const auto dir1 = mImpl->mPath[mImpl->mNodeIndex + 1]->NodePosition.RemoveZ() - mImpl->mCurrentNodeTarget->NodePosition.RemoveZ();
					const auto dir2 = mOwner->GetPosition().RemoveZ() - mImpl->mCurrentNodeTarget->NodePosition.RemoveZ();
					if (Vector3D::Dot(dir1, dir2) > 0.0)
					{
						mImpl->mCurrentNodeTarget = mImpl->mPath[mImpl->mNodeIndex + 1];
					}
				}
				mImpl->mLastDistance = mOwner->GetPosition().DistanceSquared(mImpl->mCurrentNodeTarget->NodePosition);
				mImpl->mShouldMove = true;
				mImpl->mRecomputePath = false;
			}

			if (mImpl->mPath.empty())
				return;

			if (mImpl->mCurrentNodeTarget && mImpl->mShouldMove)
			{
				auto direction = mImpl->mCurrentNodeTarget->NodePosition - mOwner->GetPosition();
				direction.Normalize();

				Vector3D groundNormal(0, 0, 1);

				auto startPos = mOwner->GetPosition();
				auto endPos = mOwner->GetPosition().AddZ(-mOwner->GetSize().z);
				HitResult hit;
				mOwner->GetSceneContext()->GetPhysicsWorld()->LineTrace(startPos, endPos, hit, { mOwner });
				auto line = Debug::DebugLine(startPos, endPos, {}, Vector3D(1, 0, 0));
				mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->AddDebugLine(line, 5);

				if (hit.HasHit) {
					groundNormal = hit.Normal;
				}

				auto rb = mOwner->GetRigidBody();
				if (!rb)
				{
					return;
				}

				if (mImpl->mShouldMove) // chut on ne regarde pas cette implementation hasardeuse qui date
				{
					btRigidBody* body = rb->GetRigidBody();
					body->activate(true);

					btVector3 desiredDir = btVector3(direction.x, direction.y, 0).normalize();

					btVector3 slopeDir = desiredDir - (desiredDir.dot(Physics::ToBtVec3(groundNormal)) * Physics::ToBtVec3(groundNormal));
					slopeDir.normalize();

					float speed = 5.0f;
					btVector3 targetVelocity = slopeDir * speed;

					btVector3 currentVel = body->getLinearVelocity();

					float accelerationTime = 0.1f;
					btVector3 steeringForce = (targetVelocity - currentVel) / accelerationTime;

					float maxForce = 50.0f;
					if (steeringForce.length2() > maxForce * maxForce) 
					{
						steeringForce = steeringForce.normalize() * maxForce;
					}

					body->applyCentralForce(steeringForce);
				}

				float distance = mImpl->mCurrentNodeTarget->NodePosition.DistanceSquared(hit.HitPoint);
				float factor = 0.35f;

				bool goNext = mImpl->mNeedPreciseMovements ? mImpl->mCurrentNodeTarget->NodePosition.NearlyEquals(hit.HitPoint, 0.1f) : distance < mImpl->mLastDistance * factor;

				if (mImpl->mCurrentNodeTarget != mImpl->mPath.back() && mImpl->mCurrentNodeTarget->NodePosition.NearlyEquals(hit.HitPoint, 0.1f))
				{
					mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->FlushDebugLines(5);
					mImpl->mNodeIndex++;

					auto nextNode = mImpl->mPath[mImpl->mNodeIndex];
					auto nextNextNode = nextNode;
					if (mImpl->mNodeIndex + 1 < mImpl->mPath.size())
					{
						nextNextNode = mImpl->mPath[mImpl->mNodeIndex + 1];
					}

					if (nextNextNode->NodePosition.z > hit.HitPoint.z)
					{
						mImpl->mNeedPreciseMovements = true;
					}
					else
					{
						mImpl->mNeedPreciseMovements = false;
					}
					mImpl->mCurrentNodeTarget = nextNode;
					mImpl->mLastDistance = mImpl->mCurrentNodeTarget->NodePosition.DistanceSquared(hit.HitPoint);
					auto line = Debug::DebugLine(mImpl->mCurrentNodeTarget->NodePosition.AddZ(0.6f), mImpl->mCurrentNodeTarget->NodePosition, {}, Vector3D(1, 1, 0));
					mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->AddDebugLine(line, 5);
					return;	
				}
				else if (mImpl->mCurrentNodeTarget == mImpl->mPath.back() && mImpl->mCurrentNodeTarget->NodePosition.NearlyEquals(hit.HitPoint, 0.5f))
				{
					mImpl->mShouldMove = false;
					btRigidBody* body = rb->GetRigidBody();
					body->activate(true);
					body->setLinearVelocity(btVector3(0, 0, 0));
					body->activate(false);
				}
			}
		}
	}

	void AiControllerComponent::SetTarget(const Vector3D& pTarget)
	{
		mImpl->mTarget = pTarget;
		mImpl->mRecomputePath = true;
	}

	void AiControllerComponent::ResetTarget()
	{
		mImpl->mTarget = std::nullopt;
		mImpl->mPath.clear();
	}


}
