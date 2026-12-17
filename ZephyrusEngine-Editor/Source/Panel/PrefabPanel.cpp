#include "PrefabPanel.h"
#include "EditorUI/ImGuiUtils.h"
#include "AssetsManager.h"
#include "SceneManager.h"
#include "PrefabFactory.h"
#include "../EditorApplication/EventSystem/EventSystem.h"
#include "../EditorApplication/EventSystem/Event/SpawnPrefabEvent.h"
#include "Interface/ITexture2D.h"
#include "EditorUI/EditorContentIds.h"

using Zephyrus::Assets::AssetsManager;

namespace Zephyrus
{
	PrefabPanel::PrefabPanel(ISceneContext* pSceneContext, const std::string& pName)
		: Panel(pSceneContext, pName)
	{
	}

	PrefabPanel::~PrefabPanel()
	{
	}

	void PrefabPanel::Draw()
	{
		if (!mDrawPanel)
		{
			return;
		}
		Panel::BeginDraw();
		ImGui::Begin(mName.c_str());

		Zephyrus::Assets::ITexture2D* arrowTex = AssetsManager::GetInstance().LoadTexture(TEX_PREFAB36_ICON);
		ImTextureID myIcon = (ImTextureID)(intptr_t)arrowTex->GetHandle();

		ImVec2 iconSize(36.0f, 36.0f);
		ImVec2 buttonSize(330.0f, 48.0f);

		ImGuiWindow* window = ImGui::GetCurrentWindow();
		ImVec2 pos = ImGui::GetCursorScreenPos();
		ImVec2 windowSize = ImGui::GetContentRegionAvail();

		pos.x += (windowSize.x * 0.5f - buttonSize.x * 0.5f) + 5.0f;
		pos.y += 20.0f;

		ImGui::SetCursorScreenPos(pos);

		auto prefabList = mContext->GetPrefabFactory()->GetPrefabFiles("../Content/Prefabs");

		for (int i = 0; i < prefabList.size(); i++)
		{
			if (ZP::UI::ImageTextButton(myIcon, buttonSize, iconSize, pos, prefabList[i].c_str(), ZP::UI::gFonts.medium))
			{
				SpawnPrefabEvent* event = new SpawnPrefabEvent(mContext, prefabList[i].c_str());
				EventSystem::DoEvent(event);
			}
			pos.y += buttonSize.y + 10;
		}

		ImGui::End();
		Panel::EndDraw();
	}
}