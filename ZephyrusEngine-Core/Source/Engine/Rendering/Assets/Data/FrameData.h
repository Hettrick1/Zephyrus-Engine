#pragma once

#include "Vector3D.h"
#include  "Vector2D.h"

namespace Zephyrus::Render
{
    /// Represents the data shared by the shaders for a frame.
    struct FrameData
    {
        /// Constructs the frame data with default values.
        FrameData() :
            CameraPos(Vector3D(0.0f, 0.0f, 0.0f)),
            Time(0.0f),
            ScreenWidth(1920.0f),
            ScreenHeight(1920.0f),
            FogStart(50.0f),
            FogEnd(200.0f),
            FogColor(Vector3D(0.0f, 0.0f, 0.0f))
        {}

        Vector3D CameraPos;
        float Time;
        float ScreenWidth;
        float ScreenHeight;
        float FogStart;
        float FogEnd;
        Vector3D FogColor;
    };
}