#pragma once

#include "Data/FrameData.h"

namespace Zephyrus::Render
{
    /// Represents the OpenGL uniform buffer of the frame data.
    class FrameUboOpenGL
    {
    private:
        unsigned int mBuffer{ 0 };

    public:
        /// Constructs a frame uniform buffer.
        FrameUboOpenGL() = default;
        /// Destructs the frame uniform buffer.
        ~FrameUboOpenGL();

        FrameUboOpenGL(const FrameUboOpenGL&) = delete;
        void operator=(FrameUboOpenGL const&) = delete;

        /// Initializes the buffer.
        void Initialize();
        /// Uploads the frame data to the buffer.
        void UpdateData(const FrameData& pData);

        /// Returns the ID of the buffer.
        unsigned int GetBuffer() const { return mBuffer; }
    };

}

