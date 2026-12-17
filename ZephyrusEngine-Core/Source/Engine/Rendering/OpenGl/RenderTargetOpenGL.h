#pragma once
#include <glew.h>
#include "../Interface/IRenderTarget.h"

namespace Zephyrus::Render 
{
    /// Represents an OpenGL render target.
    class RenderTargetOpenGL : public IRenderTarget 
    {
    private:
        unsigned int mFbo{ 0u };
        unsigned int mColorTexture{ 0u };
        unsigned int mDepthTexture{ 0u };

        int mWidth{ 800 };
        int mHeight{ 600 };

    private:
        void initRenderTarget() override;
        void destroyRenderTarget() override;

    public:
        /// Constructs a render target.
        RenderTargetOpenGL(int pWidth, int pHeight);
        /// Destructs the render target.
        ~RenderTargetOpenGL() override;

        void Bind() override;
        void Unbind() override;

        void Resize(int pWidth, int pHeight) override;

        inline Vector2D GetDimensions() const override { return { mWidth, mHeight }; }
        inline unsigned int GetColorTexture() const override { return mColorTexture; }
        unsigned int GetDepthTexture() const override { return mDepthTexture; }
    };

}