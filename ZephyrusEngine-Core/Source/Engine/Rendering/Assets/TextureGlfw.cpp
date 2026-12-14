#include "pch.h"
#include "TextureGlfw.h"

#include "stb_image.h"
#include "Log.h"

Zephyrus::Assets::TextureGlfw::~TextureGlfw()
{
    stbi_image_free(mData);
}

bool Zephyrus::Assets::TextureGlfw::Load(const std::string& pFilePath)
{
    mFilePath = pFilePath;

    int width, height, channels;

    unsigned  char* data = stbi_load(pFilePath.c_str(), &width, &height, &channels, 0);

    if (!data)
    {
        ZP_CORE_ERROR("Failed to load texture file: " + pFilePath);
        return false;
    }
	
    mWidth = width;
    mHeight = height;
    mData = data;

    return true;
}
