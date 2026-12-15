#pragma once
#include <vector>

#include "ITextureBase.h"

namespace Zephyrus::Assets
{
	/// Represents a cube map texture.
	class ICubeMapTexture : public ITextureBase
	{
	public:
		/// Destructs the cube map texture.
		virtual ~ICubeMapTexture() = default;

		/// Loads the cube map from the paths of its faces.
		virtual bool Load(const std::vector<std::string>& pCubePaths) = 0;
		/// Returns the file IDs of the faces.
		virtual inline std::vector<std::string> GetFaceFileIds() const = 0;
		/// Sets the temporary file IDs. 
		/// Used by the undo/redo events in the editor. You shouldn't use this method.
		virtual void SetTempFileIds(const std::vector<std::string>& pFilePath) = 0;
		/// Returns the temporary file IDs. 
		/// Used by the undo/redo events in the editor. You shouldn't use this method.
		virtual std::vector<std::string> GetTempFileIds() const = 0;
	};
}