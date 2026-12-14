#pragma once

#include "Vector3D.h"
#include <functional>

namespace Zephyrus::Factory
{
	class ComponentFactory;
}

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
	class ActorDrawer
	{
	private:
		Vector3D mOldActorTransform{ 0 };
		bool mKeepRatio{ true };
		Vector3D mOriginalSize{ 0 };

		float mLabelWidth{ 80.0f };

		unsigned int mSelected{ 0 };
		bool mSelfSelected{ true };
		ActorComponent::Actor* mCurrentActor{ nullptr };
		ActorComponent::Component* mActiveComponent{ nullptr };
	public:
		ActorDrawer() = default;
		~ActorDrawer() = default;

		void DrawActorInfos(ActorComponent::Actor* pActor);
		void SetActorTransform(ActorComponent::Actor* pActor, const std::string& label, float step, const Vector3D& initialValue, const std::function<void(const Vector3D&)>& realTimeSetter, const std::function<void(Zephyrus::ActorComponent::Actor*, const Vector3D&, const Vector3D&)>& eventSetter);
		void SetComponentTransform(ActorComponent::Component* pComponent, const std::string& label, float step, const Vector3D& initialValue, const std::function<void(const Vector3D&)>& realTimeSetter, const std::function<void(Zephyrus::ActorComponent::Component*, const Vector3D&, const Vector3D&)>& eventSetter);

		ActorComponent::Component* DrawActorComponents(ActorComponent::Actor* pActor, Factory::ComponentFactory* compFactory);

	private:
		void CreateSetLocation(ActorComponent::Actor* pActor, const Vector3D& pCurrentPosition, const Vector3D& pNextPosition);
		void CreateSetRotation(ActorComponent::Actor* pActor, const Vector3D& pCurrentPosition, const Vector3D& pNextPosition);
		void CreateSetSize(ActorComponent::Actor* pActor, const Vector3D& pCurrentPosition, const Vector3D& pNextPosition);

		bool DrawComponentTree(ActorComponent::Component* pComponent);
		void DeleteComponentRootAndChildren(ActorComponent::Actor* actor, ActorComponent::Component* comp);
	};
}