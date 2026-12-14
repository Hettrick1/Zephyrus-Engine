#pragma once
#include "HudElement.h"
#include "TextRenderer.h"
#include "TextAlignmentEnum.h"

namespace Zephyrus::UI {
    /// Represents a HUD element that displays a text.
    class HudText : public HudElement
    {
    private:
        std::string mText;
        float mScale{ 0.0f };
        Vector4D mColor;
        TextAlignment mAlignment;
        Assets::IFont* mFont{ nullptr };
        Render::IShaderProgram* mShaderProgram{ nullptr };
    public:
        HudText() = delete;
        /// Constructs a HUD text.
        HudText(ISceneContext* pContext, const std::string& pText, const Vector2D& pPos, float pScale, const Vector4D& pColor, TextAlignment pAlignment = TextAlignment::LEFT, Assets::IFont* pFont = nullptr);
        /// Destructs the HUD text.
        ~HudText() override = default;

        void Draw(Zephyrus::Render::IRenderer& pRenderer) override;

        /// Sets the text to display.
        void SetText(std::string pText);

        /// Sets the color of the text.
        void SetColor(Vector4D pColor);

        /// Returns the color of the text.
        inline Vector4D GetColor() const { return mColor; }

        /// Sets the shader program used to render the text.
        void SetShaderProgram(Render::IShaderProgram* pShaderProgram);
    };
}