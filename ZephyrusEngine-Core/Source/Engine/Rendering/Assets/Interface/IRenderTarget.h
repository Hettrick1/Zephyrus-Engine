#pragma once

#include <iostream>
#include "Vector2D.h"

namespace Zephyrus::Render 
{
    /// Represents a target that a scene is rendered to.
    class IRenderTarget
    {
    protected:
        /// Initializes the render target.
        virtual void initRenderTarget() = 0;
        /// Destroys the render target.
        virtual void destroyRenderTarget() = 0;

    public:
        /// Destructs the render target.
        virtual ~IRenderTarget() = default;

        /// Binds the render target.
        virtual void Bind() = 0;
        /// Unbinds the render target.
        virtual void Unbind() = 0;

        /// Resizes the render target.
        virtual void Resize(int pWidth, int pHeight) = 0;

        /// Returns the dimensions of the render target.
        virtual Vector2D GetDimensions() const = 0;
        /// Returns the color texture. If the texture is resized, this function need to be called again.
        virtual unsigned int GetColorTexture() const = 0;
        /// Returns the depth texture. If the texture is resized, this function need to be called again.
        virtual unsigned int GetDepthTexture() const = 0;
    };
}