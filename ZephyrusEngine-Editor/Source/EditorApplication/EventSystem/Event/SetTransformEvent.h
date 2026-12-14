#pragma once
#include "Event.h"
#include "Vector3D.h"
#include "Quaternion.h"

namespace Zephyrus::ActorComponent
{
	class Component;
}

namespace Zephyrus::ActorComponent
{
	class Actor;
}

namespace Zephyrus
{
	class SetActorPositionEvent : public Event
	{
	private:
		Vector3D mNextPosition;
		Vector3D mLastPosition;
		ActorComponent::Actor* mActor = nullptr;
	public:
		SetActorPositionEvent(ActorComponent::Actor* pActor, const Vector3D& pCurrentPosition, const Vector3D& pNextPosition);
		~SetActorPositionEvent() override;

		void Execute() override;
		void Undo() override;
	};

	class SetActorRotationEvent : public Event
	{
	private:
		Quaternion mNextRotation;
		Quaternion mLastRotation;
		ActorComponent::Actor* mActor = nullptr;
	public:
		SetActorRotationEvent(ActorComponent::Actor* pActor, const Quaternion& pCurrentRotation, const Quaternion& pNextRotation);
		~SetActorRotationEvent() override;

		void Execute() override;
		void Undo() override;
	};

	class SetActorSizeEvent : public Event
	{
	private:
		Vector3D mNextSize;
		Vector3D mLastSize;
		ActorComponent::Actor* mActor = nullptr;
	public:
		SetActorSizeEvent(ActorComponent::Actor* pActor, const Vector3D& pCurrentSize, const Vector3D& pNextSize);
		~SetActorSizeEvent() override;

		void Execute() override;
		void Undo() override;
	};

	class SetComponentPositionEvent : public Event
	{
	private:
		Vector3D mNextPosition;
		Vector3D mLastPosition;
		ActorComponent::Component* mComponent{ nullptr };
	public:
		SetComponentPositionEvent(ActorComponent::Component* pComponent, const Vector3D& pCurrentPosition, const Vector3D& pNextPosition);
		~SetComponentPositionEvent() override;

		void Execute() override;
		void Undo() override;
	};

	class SetComponentRotationEvent : public Event
	{
	private:
		Quaternion mNextRotation;
		Quaternion mLastRotation;
		ActorComponent::Component* mComponent{ nullptr };
	public:
		SetComponentRotationEvent(ActorComponent::Component* pComponent, const Quaternion& pCurrentRotation, const Quaternion& pNextRotation);
		~SetComponentRotationEvent() override;

		void Execute() override;
		void Undo() override;
	};

	class SetComponentSizeEvent : public Event
	{
	private:
		Vector3D mNextSize;
		Vector3D mLastSize;
		ActorComponent::Component* mComponent{ nullptr };
	public:
		SetComponentSizeEvent(ActorComponent::Component* pComponent, const Vector3D& pCurrentSize, const Vector3D& pNextSize);
		~SetComponentSizeEvent() override;

		void Execute() override;
		void Undo() override;
	};
}