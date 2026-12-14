#pragma once

#include "PropertyMetadata.h"
#include <string>

namespace Zephyrus
{
    /// Defines the types of a property.
    enum class PropertyType
    {
        Float,
        Int,
        Bool,
        String,
        Color,
        Vec4,
        Vec3,
        Vec2,
        Quaternion,
        Texture2D,
        Font,
        Mesh,
        MaterialInstance,
        VectorTexture2D,
        Prefab,
        CubeMap,
        Component,
        ShaderVert,
        ShaderFrag,
        ShaderTesc,
        ShaderTese,
        ShaderGeom,
        ArrayMatFloat,
        ArrayMatInt,
        ArrayMatVector2D,
        ArrayMatVector3D,
        ArrayMatVector4D,
        ArrayMatTextureBase,
        TextureBase,
        Button,
    };

    /// Represents a property exposed to the editor.
    struct PropertyDescriptor
    {
        std::string name;
        /// A pointer to the value of the property.
        void* field{ nullptr };
        PropertyType type;

        /// Whether the value is itself a pointer.
        bool isPointer = false;
        Zephyrus::PropertyMetadata metadata = {};

        /// Constructs a property descriptor with metadata.
        PropertyDescriptor(const std::string& n, void* f, PropertyType t, const Zephyrus::PropertyMetadata& m)
            : name(n), field(f), type(t), metadata(m) {
        }

        /// Constructs a property descriptor without metadata.
        PropertyDescriptor(const std::string& n, void* f, PropertyType t)
            : name(n), field(f), type(t), metadata() {
        }
    };
}