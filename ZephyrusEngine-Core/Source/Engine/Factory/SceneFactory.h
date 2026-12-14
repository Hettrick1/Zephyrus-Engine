#pragma once

#include "ISceneFactory.h"

namespace Zephyrus::Factory 
{
	/// Represents a factory that populates scenes.
	class SceneFactory : public ISceneFactory
	{
	private:
		ISceneContext* mSceneContext{ nullptr };
	public:
		/// Constructs a scene factory.
		explicit SceneFactory(ISceneContext* pSceneContext);
		/// Destructs the scene factory.
		~SceneFactory() override = default;
		bool PopulateSceneFromFile(Scene* pSceneRef, const std::string& pFilePath) override;
	};
}