#pragma once

#include "Component.h"
#include <unordered_map>
#include <string>
#include <functional>

using Zephyrus::ActorComponent::Actor;
using Zephyrus::ActorComponent::Component;

namespace Zephyrus::Factory 
{
    /// Represents a factory that creates components by name.
    class ComponentFactory
    {
    public:

        /// Constructs a component factory.
        explicit ComponentFactory();
        /// Destructs the component factory.
        ~ComponentFactory() = default;

        /// A function that creates a component for an actor.
        using Creator = std::function<Component* (Actor*)>;

        /// Registers a component type.
        bool Register(const std::string& pName, Creator pCreateFn);
        /// Registers all the component types.
        void RegisterAllComponents();

        /// Creates a component by name.
        Component* Create(const std::string& pName, Actor* pOwner);

        /// Returns a copy of the registered component names.
        inline std::vector<std::string> GetComponentNames() const { return mComponentNames; }

    private:
        std::unordered_map<std::string, Creator> mCreators;
        std::vector<std::string> mComponentNames;
    };

}