#pragma once

namespace Zephyrus::Material
{
    /// Represents a listener of the material changes.
    class IBaseMaterialListener
    {
    public:
        /// Destructs the material listener.
        virtual ~IBaseMaterialListener() = default;
        /// Receives a material update.
        virtual void UpdateMaterial() = 0;
    };
}