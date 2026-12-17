#pragma once
#include "HudElement.h"
#include "RendererOpenGl.h"
#include "Interface/ITexture2D.h"
#include "Vector4D.h"

namespace Zephyrus::UI 
{
    /// Represents a HUD element that displays an image.
    class HudImage : public HudElement
    {
    private:
        Assets::ITexture2D* mTexture{ nullptr };
        float mWidth{ 0.0f };
        float mHeight{ 0.0f };
        Vector2D mOrigin;
        Vector4D mTint;
    public:
        HudImage() = delete;
        /// Constructs a HUD image.
        HudImage(ISceneContext* pContext, Assets::ITexture2D* pTexture, const Vector2D& pPosition, const Vector2D& pSize = 1, const Vector2D& pOrigin = 0);

        void Draw(Zephyrus::Render::IRenderer& pRenderer) override;

        /// Sets the texture to display.
        void SetTexture(Assets::ITexture2D* pTexture);

        /// Sets the tint color of the image.
        void SetTint(const Vector4D& pColor);
    };
}
