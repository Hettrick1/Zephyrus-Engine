#include "UtilsPanel.h"
#include "Assets/AssetsManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Interface/ITexture2D.h"
#include "EditorUI/EditorContentIds.h"
#include <cstdlib>

#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

using Zephyrus::Assets::AssetsManager;

namespace Zephyrus
{
    UtilsPanel::UtilsPanel(ISceneContext* pSceneContext, const std::string& pName, float pPanelSizeY)
        : Panel(pSceneContext, pName), mPaneSizeY(pPanelSizeY)
    {
    }

    UtilsPanel::~UtilsPanel()
    {
    }

    void UtilsPanel::Draw()
    {
        BeginDrawPanelWindow();

        ImVec2 windowSize = ImGui::GetContentRegionAvail();
        ImVec2 buttonSize = ImVec2(200, mPaneSizeY - 15);

        DrawSaveButton(windowSize, buttonSize);

        ImGui::SameLine();

        ImGui::SetCursorPosY(buttonSize.y - 10);
        std::string sceneName;
        if (mContext->GetActiveScene()->GetIsSaved())
        {
            sceneName = mContext->GetActiveScene()->GetTitle();
        }
        else
        {
            sceneName = mContext->GetActiveScene()->GetTitle() + "*";
        }
        ImGui::Text(sceneName.c_str());

        ImGui::SameLine();

        DrawPlayButon(windowSize, buttonSize);

        ImGui::SameLine();

        DrawDropDownButton(windowSize);

        ImGui::Separator();

        EndDrawPanelWindow();
    }

    void UtilsPanel::BeginDrawPanelWindow()
    {
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0));
        ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.0f, 0.0f, 0.0f, 0.0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, mPaneSizeY));

        ImGui::Begin("CenterPanel", nullptr, flags);
    }

    void UtilsPanel::EndDrawPanelWindow()
    {
        ImGui::End();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
    }

    void UtilsPanel::DrawPlayButon(const ImVec2& pWindowSize, const ImVec2& pButtonSize)
    {
        ImVec2 pos = ImVec2((pWindowSize.x - pButtonSize.x - 20) * 0.5f, (pWindowSize.y - pButtonSize.y) * 0.5f + (15 * 0.5f));
        ImGui::SetCursorPos(pos);

        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.81176f, 0.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.1f, 0.1f, 0.1f, 1.0));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 3.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.0f);

        std::string selectedOptionText;

        switch (mSelectedOption)
        {
        case LaunchGameMode::Standalone:
            selectedOptionText = "Play in Standalone";
            break;
        case LaunchGameMode::Editor:
            selectedOptionText = "Play in Editor";
            break;
        default:
            selectedOptionText = "Play";
            break;
        }

        if (ImGui::Button(selectedOptionText.c_str(), pButtonSize))
        {
            LaunchGame();
        }

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);
    }

    void UtilsPanel::DrawDropDownButton(const ImVec2& pWindowSize)
    {
        float x = ImGui::GetCursorPosX();
        float y = ImGui::GetCursorPosY();

        ImVec2 size(20.0f, 30.0f);
        ImVec2 popupPos;

        popupPos.x = pWindowSize.x * 0.5f - 30.0f;
        popupPos.y = pWindowSize.y + 54.5f;

        Zephyrus::Assets::ITexture2D* arrowTex = AssetsManager::GetInstance().LoadTexture(TEX_ARROWDOWN_ICON);
        mMyIcon = (ImTextureID)(intptr_t)arrowTex->GetHandle();
        ImVec2 iconSize(24, 24);

        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.81176f, 0.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.1f, 0.1f, 0.1f, 1.0));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 3.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.0f);

        bool pressed = ImGui::ImageButton("arrow_btn", mMyIcon, iconSize);

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);

        if (pressed)
        {
            ImGui::OpenPopup("PlayMode");
            ImGui::SetNextWindowPos(popupPos);
        }

        DrawDropMenuOptions();
    }

    void UtilsPanel::DrawDropMenuOptions()
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        if (ImGui::BeginPopup("PlayMode"))
        {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 10));
            if (ImGui::MenuItem("Play in Standalone", nullptr, mSelectedOption == LaunchGameMode::Standalone))
            {
                mSelectedOption = LaunchGameMode::Standalone;
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Play in Editor", nullptr, mSelectedOption == LaunchGameMode::Editor))
            {
                mSelectedOption = LaunchGameMode::Editor;
            }
            ImGui::PopStyleVar();
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);
    }

    void UtilsPanel::DrawSaveButton(const ImVec2& pWindowSize, const ImVec2& pButtonSize)
    {
        ImGui::SetCursorPos(ImVec2(390.0f, (pWindowSize.y - pButtonSize.y) * 0.5f + (15 * 0.5f)));
        Zephyrus::Assets::ITexture2D* arrowTex = AssetsManager::GetInstance().LoadTexture(TEX_SAVE24_ICON);
        ImTextureID myIcon = (ImTextureID)(intptr_t)arrowTex->GetHandle();

        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.81176f, 0.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_BorderShadow, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.1f, 0.1f, 0.1f, 1.0));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.5f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.0f);

        if (ImGui::ImageButton("SaveBtn", myIcon, ImVec2(24, 24)))
        {
            mContext->GetActiveScene()->SaveScene();
        }

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);

        ImGui::SetCursorPos(ImVec2(0.0f, 0.0f));
    }

    void UtilsPanel::LaunchGame()
    {
        switch (mSelectedOption)
        {
        case LaunchGameMode::Standalone:
        {
            mContext->GetActiveScene()->SaveScene();
#ifdef _WIN32
            char path[MAX_PATH];
            GetModuleFileNameA(nullptr, path, MAX_PATH);
            std::string exePath(path);
            size_t pos = exePath.find_last_of("\\/");
            std::string finalPath = exePath.substr(0, pos);

            //TODO : Use the renamed game app .exe
            std::string runtimePath = finalPath + "\\..\\ZephyrusEngine-Runtime\\ZephyrusEngine-Runtime.exe";

            std::filesystem::path standalonePath = runtimePath;
            ShellExecuteA(nullptr, "open", standalonePath.make_preferred().string().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#endif
        }
        break;
        case LaunchGameMode::Editor:
            ZP_EDITOR_WARN("Not Implemented Yet !");
            break;
        default:
            ZP_EDITOR_ERROR("No launch option selected !");
            break;
        }
    }
}