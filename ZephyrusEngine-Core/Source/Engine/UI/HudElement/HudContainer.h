#pragma once
#include "HudElement.h"
#include "RendererOpenGl.h"

#include <vector>

namespace Zephyrus::UI 
{
    /// Represents a HUD element that groups other HUD elements.
    class HudContainer
        : public HudElement
    {

    private:
        std::vector<HudElement*> mElements;
    public:
        HudContainer() = delete;
        /// Constructs a HUD container.
        HudContainer(ISceneContext* pContext);
        /// Adds a HUD element to the container.
        void AddElement(HudElement* pElement);
        /// Removes a HUD element to the container.
        void RemoveElement(HudElement* pElement);

        void Draw(Zephyrus::Render::IRenderer& pRenderer) override;
    };
}