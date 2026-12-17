#pragma once
#include "HudElement.h"
#include "IRenderer.h"
#include <vector>

namespace Zephyrus::UI 
{
    /// Represents the manager of the HUD elements.
    class HudManager
    {
    private:
        std::vector<HudElement*> mHudElements;
    public:
        /// Adds a HUD element.
        void AddElement(HudElement* pElement);

        /// Removes a HUD element.
        void RemoveElement(HudElement* pElement);

        /// Draws the HUD elements.
        void Draw(Zephyrus::Render::IRenderer& pRenderer);

        /// Unloads all the HUD elements.
        void Unload();
    };
}