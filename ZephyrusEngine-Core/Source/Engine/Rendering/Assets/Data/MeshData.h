#pragma once
#include <vector>
#include "Vertex.h"
#include <string>

namespace Zephyrus::Assets 
{
    /// Represents the data of a mesh.
    struct MeshData
    {
        std::vector<Zephyrus::Render::Vertex> Vertices;
        std::vector<uint32_t> Indices;
        std::string SourceFileId;

        /// Converts the vertices to a flat array of floats.
        /// Each vertex holds its position, normal, and texture coordinates, with Y and Z swapped and V flipped.
        std::vector<float> ToVerticeArray() const
        {
            std::vector<float> array;
            array.reserve(Vertices.size() * 8);
            for (auto& v : Vertices)
            {
                array.push_back(v.Position.x);
                array.push_back(v.Position.z);
                array.push_back(v.Position.y);

                array.push_back(v.Normal.x);
                array.push_back(v.Normal.z);
                array.push_back(v.Normal.y);

                array.push_back(v.TexCoord.x);
                array.push_back(-v.TexCoord.y);
            }
            return array;
        }
    };
}