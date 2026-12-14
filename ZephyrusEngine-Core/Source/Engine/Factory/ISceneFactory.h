#pragma once

#include "Scene.h"

namespace Zephyrus::Scenes {
	class Scene;
}

class ISceneContext;

using Zephyrus::Scenes::Scene;

namespace Zephyrus::Factory 
{
	/// Represents a factory that populates scenes.
	class ISceneFactory
	{
	public:
		/// Destructs the scene factory.
		virtual ~ISceneFactory() = default;
		/// Populates a scene from a file.
		virtual bool PopulateSceneFromFile(Scene* pSceneRef, const std::string& pFilePath) = 0;
	};

}