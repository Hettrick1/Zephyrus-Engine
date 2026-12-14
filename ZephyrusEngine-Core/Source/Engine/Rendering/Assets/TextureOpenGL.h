#pragma once

#include "Interface/ITexture2D.h"
#include "glew.h"

namespace Zephyrus::Assets
{
	/// Represents an OpenGL 2D texture.
	class TextureOpenGL : public ITexture2D
	{
	private:
		unsigned int mTextureID{ 0 };
		int mWidth{ 0 };
		int mHeight{ 0 };
		std::string mTextureFileId;
		TextureType mType{ TextureType::Texture2D };

	public:
		/// Constructs a texture.
		TextureOpenGL() = default;
		/// Destructs the texture.
		~TextureOpenGL() override;

		TextureOpenGL(const TextureOpenGL&) = delete;
		void operator=(TextureOpenGL const&) = delete;

		bool Load(const std::string& pFilePath, const std::string& pFileId) override;

		int GetWidth() const override { return mWidth; }
		int GetHeight() const override { return mHeight; }

		void Bind(unsigned int pSlot = 0) const override;

		void Unbind(unsigned int pSlot = 0) const override;

		uint64_t GetHandle() const override { return mTextureID; }

		std::string GetTextureFileId() const override { return mTextureFileId; }
		TextureType GetType() const override { return mType; }
		void SetType(TextureType pNewType) override { mType = pNewType; }
	};

}
