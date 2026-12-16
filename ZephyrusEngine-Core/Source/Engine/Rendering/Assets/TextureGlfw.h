#pragma once

#include "Interface/ITexture2D.h"
#include "glew.h"
#include "GLFW/glfw3.h"

namespace Zephyrus::Assets
{
	/// Represents an image loaded from a file.
	class TextureGlfw
	{
	private:
		unsigned int mTextureID{ 0u };
		int mWidth{ 0 };
		int mHeight{ 0 };
		unsigned char* mData{ nullptr };
		std::string mFilePath{ "" };

	public:
		/// Constructs a texture.
		TextureGlfw() = default;
		/// Destructs the texture.
		~TextureGlfw();

		TextureGlfw(const TextureGlfw&) = delete;
		void operator=(TextureGlfw const&) = delete;

		/// Loads the image from a file.
		bool Load(const std::string& pFilePath);

		/// Returns the width of the image.
		int GetWidth() const { return mWidth; }
		/// Returns the height of the image.
		int GetHeight() const { return mHeight; }

		/// Returns the pixel data of the image.
		unsigned char* GetDatas() const { return mData; }
	};

}
