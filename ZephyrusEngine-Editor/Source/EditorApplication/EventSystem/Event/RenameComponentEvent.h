#pragma once
#include "Event.h"
#include <string>

namespace Zephyrus::ActorComponent
{
	class Component;
}

namespace Zephyrus
{
	class RenameComponentEvent : public Event
	{
	private:
		std::string mNewName;
		std::string mPreviousName;
		ActorComponent::Component* mComponentToRename{ nullptr };
	public:
		RenameComponentEvent(ActorComponent::Component* pComponentToRename, const std::string& pNewName);
		~RenameComponentEvent() override;

		void Execute() override;
		void Undo() override;
	};
}