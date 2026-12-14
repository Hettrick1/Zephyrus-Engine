#pragma once

#include "Vector2D.h"
#include <string>
#include <map>

namespace Zephyrus::Assets 
{
    /// Represents the metrics of a font character.
    struct CharacterInfo
    {
        Vector2D Size = Vector2D::Zero;
        Vector2D Bearing = Vector2D::Zero;
        unsigned int Advance = 0;
    };

    /// Represents a font.
    class IFont
    {
    public:
        /// Destructs the font.
        virtual ~IFont() = default;

        /// Loads the font at a pixel height.
        virtual bool Load(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight) = 0;
        /// Unloads the font.
        virtual void Unload() = 0;

        /// Returns the metrics of the characters.
        virtual const std::map<char, CharacterInfo>& GetCharacters() const = 0;

        /// Binds the texture of a character to a slot.
        virtual void BindCharacterTexture(char pChar, unsigned int pTextureSlot = 0) const {}
    };
}