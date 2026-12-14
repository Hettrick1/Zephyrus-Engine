#pragma once
#include "../Interface/IMesh.h"
#include "../Data/MeshData.h"
#include "VertexArray.h"
#include <glew.h>
#include <memory>

namespace Zephyrus::Render 
{
    /// Represents an OpenGL mesh.
    class MeshOpenGL : public Assets::IMesh
    {
    private:
        std::unique_ptr<Zephyrus::Assets::VertexArrayOpenGL> mVertexArray;
        std::string mMeshFileId;

    public:
        /// Constructs a mesh from mesh data.
        explicit MeshOpenGL(const Assets::MeshData& pMeshData);
        /// Destructs the mesh.
        ~MeshOpenGL() override;

        MeshOpenGL(const MeshOpenGL&) = delete;
        void operator=(MeshOpenGL const&) = delete;

        void Bind() const override;
        void Unbind() const override;
        uint32_t GetVertexCount() const override { return mVertexArray->GetVerticeCount(); }
        std::string GetFileId() const override { return mMeshFileId; }
    };
}