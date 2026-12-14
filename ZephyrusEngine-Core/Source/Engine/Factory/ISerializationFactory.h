#pragma once
#include "IDeserializer.h"
#include "ISerializer.h"
#include <memory>

namespace Zephyrus::Factory
{
    /// Represents a factory of serializers and deserializers.
    class ISerializationFactory
    {
    public:
        /// Destructs the serialization factory.
        virtual ~ISerializationFactory() = default;
        /// Creates a deserializer.
        virtual std::unique_ptr<Serialization::IDeserializer> CreateDeserializer() = 0;
        /// Creates a serializer.
        virtual std::unique_ptr<Serialization::ISerializer> CreateSerializer() = 0;
    };
}