#include "pch.h"
#include "DoomPC.h"

#include "InputActionBool.h"
#include "InputActionAxis2D.h"
#include "InputManager.h"
#include "Actor.h"
#include "Log.h"
#include "Timer.h"
#include "FlipbookComponent.h"
#include "Scene.h"
#include "SceneManager.h"
#include "DoomPlayerComponent.h"
#include "Bullet/CapsuleColliderComponent.h"

namespace Zephyrus::ActorComponent
{
	DoomPC::DoomPC(Actor* pOwner, int pUpdateOrder)
		: Component(pOwner, "DoomPC", pUpdateOrder), goRight(true), goLeft(true), goForward(true), goBackward(true)
	{

		auto& mouseAxis = mOwner->GetSceneContext()->GetInputManager()->CreateAxis2D("Mouse");
		mouseAxis.mIsMouseAxis = true;
		mouseAxis.mOnTriggered = [this](Vector2D delta){ Rotate(delta); };
		mOwner->GetSceneContext()->GetInputManager()->SetCursorRelative(true);

		auto& moveAxis = mOwner->GetSceneContext()->GetInputManager()->CreateAxis2D("Movement");
		moveAxis.BindKeyValue(GLFW_KEY_W, {0.0f, 1.0f});
		moveAxis.BindKeyValue(GLFW_KEY_S, {0.0f, -1.0f});
		moveAxis.BindKeyValue(GLFW_KEY_A, {-1.0f, 0.0f});
		moveAxis.BindKeyValue(GLFW_KEY_D, {1.0f, 0.0f});
		moveAxis.mOnTriggered = [this](Vector2D delta){ Move(delta); };
	}

	DoomPC::~DoomPC()
	{

	}

	void DoomPC::Deserialize(Serialization::IDeserializer& pReader)
	{
		Component::Deserialize(pReader);
	}

	void DoomPC::Serialize(Serialization::ISerializer& pWriter)
	{
		Component::Serialize(pWriter);
	}

	void DoomPC::OnStart()
	{
		Component::OnStart();
		auto rb = mOwner->GetRigidBody();
		if (rb && rb->GetRigidBody())
		{
			rb->GetRigidBody()->setDamping(0.9f, 0.0f);
			rb->SetFriction(15.0f);
		}
	}

	void DoomPC::Move(Vector2D axis)
	{
		// REWORK MOVEMENTS

		mIsMoving = true;
		CameraComponent* cam = mOwner->GetComponentOfType<CameraComponent>();
		Vector3D forward = cam->GetWorldTransform().GetYAxis();
		Vector3D right   = cam->GetWorldTransform().GetXAxis();

		Vector3D moveDir = forward * axis.y + right * -axis.x;

		if (moveDir.LengthSq() > 0.0f)
		{
			auto rb = mOwner->GetRigidBody();
			if (rb && rb->GetRigidBody())
			{
				btRigidBody* body = rb->GetRigidBody();
				body->activate(true);
				
				btVector3 vel = body->getLinearVelocity();
				btVector3 target(moveDir.x * moveSpeed, moveDir.y * moveSpeed, vel.z());
				float factor = 0.3f; // lerp pour lisser
				btVector3 smoothVel = vel.lerp(target, factor);
				body->setLinearVelocity(smoothVel);
			
				moveDir.Normalize();

				//ZP_CORE_LOAD(Physics::FromBtVec3(body->getLinearVelocity()).ToString());
			}
		}
	}

	void DoomPC::Rotate(Vector2D axis)
	{
		CameraComponent* cam = mOwner->GetComponentOfType<CameraComponent>();
		
		float sensitivity = 5.0f;
		axis.x *= Timer::deltaTime;
		mYaw += axis.x * sensitivity;
		float yawRad = zpMaths::ToRad(mYaw);
		Quaternion qYaw(Vector3D::unitZ, yawRad);
		
		cam->SetRelativeRotation(qYaw);
	}

	void DoomPC::Shoot()
	{
	}

	void DoomPC::Update()
	{
		Component::Update();
	}
}
