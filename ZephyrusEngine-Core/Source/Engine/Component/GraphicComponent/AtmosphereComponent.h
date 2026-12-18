#pragma once

#include "Component.h"

namespace Zephyrus::ActorComponent
{
    /// Represents a component that defines the fog of the scene.
    class AtmosphereComponent : public Component
    {
    private:
        float mFogStart{ 50.0f };
        float mFogEnd{ 200.0f };
        Vector4D mFogColor = Vector4D(0.6f, 0.7f, 0.9f, 1.0f);
    public:
        /// Constructs an atmosphere component.
        AtmosphereComponent(Actor* pOwner);

        void Deserialize(Serialization::IDeserializer& pReader) override;
        void Serialize(Serialization::ISerializer& pWriter) override;

        /// Creates an atmosphere component.
        static Component* Create(Actor* pOwner) { return new AtmosphereComponent(pOwner); }

        void OnStart() override;
        void OnEnd() override;
        std::vector<PropertyDescriptor> GetProperties() override;

        /// Returns the start distance of the fog.
        inline float GetFogStart() const { return mFogStart; }
        /// Returns the end distance of the fog.
        inline float GetFogEnd() const { return mFogEnd; }
        /// Returns the color of the fog without alpha.
        inline Vector3D GetFogColor() const { return mFogColor.xyz(); }
    };

}