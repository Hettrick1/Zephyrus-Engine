#pragma once
#include "Panel.h"

namespace Zephyrus
{
	class PrefabPanel : public Panel
	{
	private:
	public:
		PrefabPanel(ISceneContext* pSceneContext, const std::string& pName);
		~PrefabPanel();
		void Draw() override;
	};
}