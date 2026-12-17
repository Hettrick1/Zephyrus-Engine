#pragma once

namespace Zephyrus::ActorComponent
{
    class Actor;
}
namespace Zephyrus
{
    class SelectedActorAccessor
    {
    public:
        virtual ~SelectedActorAccessor() = default;
        virtual ActorComponent::Actor* GetSelectedActor() const = 0;
    };
}
