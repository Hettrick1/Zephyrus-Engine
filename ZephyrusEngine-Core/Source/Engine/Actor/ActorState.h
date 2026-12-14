#pragma once
#include <string>

namespace Zephyrus::ActorComponent 
{
    /// Defines the lifecycle states of an actor.
    enum class ActorState 
    {
        Active,
        Paused,
        Dead
    };

    /// Converts a string to an actor state.
    /// @return The matching actor state, or ActorState::Active if the string is unknown.
    inline ActorState StringToActorState(const std::string& str) {
        if (str == "active") return ActorState::Active;
        if (str == "paused") return ActorState::Paused;
        if (str == "dead") return ActorState::Dead;
        return ActorState::Active;
    }

    /// Converts an actor state to a string.
    /// @return The matching string, or "active" if the state is unknown.
    inline const char* ActorStateToString(ActorState state) {
        switch (state) {
        case ActorState::Active: return "active";
        case ActorState::Paused: return "paused";
        case ActorState::Dead:   return "dead";
        }
        return "active";
    }
}