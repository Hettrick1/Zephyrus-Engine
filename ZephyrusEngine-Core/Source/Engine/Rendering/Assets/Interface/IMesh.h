#pragma once

#include <string>
#include <cstdint>

namespace Zephyrus::Assets 
{
    /// Represents a mesh.
    class IMesh
    {
    public:
        /// Destructs the mesh.
        virtual ~IMesh() = default;
        /// Binds the mesh.
        virtual void Bind() const = 0;
        /// Unbinds the mesh.
        virtual void Unbind() const = 0;
        /// Returns the number of vertices.
        virtual uint32_t GetVertexCount() const = 0;
        /// Returns the file ID of the mesh.
        virtual std::string GetFileId() const = 0;
    };
}