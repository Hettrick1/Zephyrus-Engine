#pragma once

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include "Window.h"
#include "IRenderer.h"
#include "Scene.h"
#include "Timer.h"
#include "InputManager.h"
#include "SceneManager.h"
#include <iostream>
#include <vector>

using Zephyrus::Inputs::InputManager;

namespace Zephyrus::Application 
{
	/// Represents the application that manages the game loop, window, rendering, input, and scene.
	class GameApplication
	{
	private:
		std::string mProjectName;
		Window* mGameWindow{ nullptr };
		Zephyrus::Scenes::SceneManager* mSceneManager{ nullptr };
		Zephyrus::Render::IRenderer* mRenderer{ nullptr };
		std::string mEditorConfigFile;
		std::string mStartMapId;
		bool mIsRunning{ true };
	public:
		/// Constructs the application.
		GameApplication(const std::string& pTitle, const std::string& pGameConfigFile);
		/// Destructs the application.
		~GameApplication();

		GameApplication(GameApplication const&) = delete;
		void operator=(GameApplication const&) = delete;

		/// Initializes the game systems and window.
		void Initialize();
		/// Initializes the editor configuration.
		void InitializeEditorConfig();

		/// Runs the main game loop.
		void Loop();

		/// Updates the game.
		void Update();
		/// Renders the game.
		void Render();
		/// Processes the inputs.
		void Input();

		/// Closes and cleans up the game.
		void Close();
	};

}