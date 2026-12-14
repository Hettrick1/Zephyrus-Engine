#pragma once

/// Defines the texture formats of a framebuffer attachment.
enum class FramebufferTextureFormat
{
    None = 0,

    // Color
    RGBA8,

    // Depth/stencil
    DEPTH24STENCIL8,

    // Defaults
    Depth = DEPTH24STENCIL8
};