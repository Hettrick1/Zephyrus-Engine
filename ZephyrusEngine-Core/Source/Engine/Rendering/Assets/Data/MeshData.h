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
                array.push_back(v.position.x);
                array.push_back(v.position.z);
                array.push_back(v.position.y);

                array.push_back(v.normal.x);
                array.push_back(v.normal.z);
                array.push_back(v.normal.y);

                array.push_back(v.texCoord.x);
                array.push_back(-v.texCoord.y);
            }
            return array;
        }
    };
}