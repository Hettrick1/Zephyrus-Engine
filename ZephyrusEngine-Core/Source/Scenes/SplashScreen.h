#pragma once

#include "Scene.h"
#include "Interface/IShaderProgram.h"
#include "HudText.h"

namespace Zephyrus::Scenes 
{
	/// Represents a scene that displays the splash screen before loading the next scene.
	class SplashScreen : public Scene
	{
	private:
		Zephyrus::UI::HudText* mZephyrusText{ nullptr };
		Zephyrus::UI::HudText* mStudioText{ nullptr };
		Zephyrus::UI::HudText* mVersionText{ nullptr };
		std::string mNextScene;
		float mTime{ 0.0f };
	public:
		/// Constructs a splash screen.
		SplashScreen(ISceneContext* pContext, const std::string& pNextScene);
		/// Destructs the splash screen.
		~SplashScreen() override;
		void Start() override;
		void Update(float pDeltaTime) override;
		void Render() override;
		void Close() override;
	};
}