#pragma once
#include "Interface/ICubeMapTexture.h"

namespace Zephyrus::Assets 
{
	/// Represents an OpenGL cube map texture.
	class CubemapTextureOpenGL : public ICubeMapTexture
	{
	private:
		int mWidth{ 0 };
		int mHeight{ 0 };
		unsigned int mTextureId{ 0u };
		std::vector<std::string> mCubeFaceIds;
		std::vector<std::string> mTempFaceIds;
		TextureType mType{ TextureType::Cubemap };

	public:
		/// Constructs a cube map texture.
		CubemapTextureOpenGL() = default;
		bool Load(const std::vector<std::string>& pCubeIds) override;
		inline uint64_t GetHandle() const override { return mTextureId; }
		void Bind(unsigned int pSlot = 0) const override;
		void Unbind(unsigned int pSlot = 0) const override;

		int GetWidth() const override { return mWidth; }
		int GetHeight() const override { return mHeight; }

		std::vector<std::string> GetFaceFileIds() const override { return mCubeFaceIds; }
		void SetTempFileIds(const std::vector<std::string>& pFileIds) override { mTempFaceIds = pFileIds; }
		std::vector<std::string> GetTempFileIds() const override { return mTempFaceIds; }

		TextureType GetType() const override { return mType; }
		void SetType(TextureType pNewType) override { mType = pNewType; }
	};
}