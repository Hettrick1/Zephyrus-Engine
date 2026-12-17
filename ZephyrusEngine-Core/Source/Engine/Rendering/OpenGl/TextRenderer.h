#pragma once

#include "Vector2D.h"
#include "Vector3D.h"
#include "Matrix4DRow.h"
#include "Interface/IShaderProgram.h"
#include "Window.h"
#include "TextAlignmentEnum.h"
#include <map>

namespace Zephyrus::Assets
{
    class IFont;
}

using Zephyrus::Application::Window;
using Zephyrus::UI::TextAlignment;

namespace Zephyrus::Render 
{
    /// Represents the singleton that renders text. 
    /// TODO : Migrate to a non-singleton class.
    class TextRenderer
    {
    private:
        /// Destructs the text renderer.
        ~TextRenderer() = default;
        /// Constructs the text renderer.
        TextRenderer() = default;
        TextRenderer(const TextRenderer&) = delete;
        TextRenderer& operator=(const TextRenderer&) = delete;

        unsigned int mTextVAO{ 0 }, mTextVBO{ 0 };
        Window* mWindow{ nullptr };
        IShader* mVertexShader{ nullptr };
        IShader* mFragmentShader{ nullptr };
        IShaderProgram* mShaderProgram;
        Matrix4DRow mProjection;
    public:
        /// Returns the instance of the text renderer.
        static TextRenderer& Instance();

        /// Initializes the text renderer with a window.
        bool Init(Window& pWindow);

        /// Renders a text.
        /// @param pPos The position of the text baseline, which the alignment is relative to.
        void RenderText(std::string pText, const Vector2D& pPos, float pScale, Vector4D pColor, Assets::IFont* pFont, TextAlignment pAlignment, IShaderProgram* pShaderProgram = nullptr);

        /// Computes the width of a text.
        float ComputeTextWidth(const std::string& pText, float pScale, const Assets::IFont* pFont);
    };

}