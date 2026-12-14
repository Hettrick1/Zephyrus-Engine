#pragma once

#include "ITextureBase.h"

namespace Zephyrus::Assets 
{
    /// Represents a 2D texture.
    class ITexture2D : public ITextureBase
    {
    public:
        /// Destructs the 2D texture.
        virtual ~ITexture2D() override = default;

        /// Loads the texture from a file.
        virtual bool Load(const std::string& pFilePath, const std::string& pFileId) = 0;

        /// Returns the file ID of the texture.
        virtual std::string GetTextureFileId() const = 0;
    };
}
