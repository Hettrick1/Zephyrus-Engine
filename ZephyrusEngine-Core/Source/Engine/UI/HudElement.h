#pragma once

#include "Vector2D.h"
#include "Vector4D.h"
#include "IRenderer.h"

class ISceneContext;

namespace Zephyrus::UI 
{
    /// Represents the base class of the HUD elements.
    class HudElement
    {
    protected:
        Vector2D mPosition;
        int mDrawOrder{ 0 };
        ISceneContext* mContext{ nullptr };
    public:
        /// Constructs a HUD element.
        HudElement(ISceneContext* pContext);
        /// Destructs the HUD element.
        virtual ~HudElement() = default;
        /// Draws the HUD element.
        virtual void Draw(Zephyrus::Render::IRenderer& pRenderer) = 0;

        /// Sets the position of the HUD element.
        void SetPosition(const Vector2D& pPosition);

        /// Returns the position of the HUD element.
        inline Vector2D GetPosition() const { return mPosition; }

        /// Sets the draw order of the HUD element.
        void SetDrawOrder(int pDrawOrder);
        /// Returns the draw order of the HUD element.
        inline int GetDrawOrder() const { return mDrawOrder; }
    };
}