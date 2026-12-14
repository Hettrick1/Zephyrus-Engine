#pragma once

#include "Interface/IFont.h"
#include "glew.h"

namespace Zephyrus::Assets 
{
    struct CharacterGL : CharacterInfo
    {
        unsigned int TextureID = 0;
    };

    class FontOpenGL : public IFont
    {
    private:
        std::map<char, CharacterGL> mCharacters;
        std::map<char, CharacterInfo> mCharactersInfos;
        std::string mFontFileId = "None";

    public:
        FontOpenGL() {}
        ~FontOpenGL() override;

        FontOpenGL(const FontOpenGL&) = delete;
        void operator=(FontOpenGL const&) = delete;

        bool Load(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight = 128) override;
        void Unload() override;
        const std::map<char, CharacterInfo>& GetCharacters() const override;

        void BindCharacterTexture(char pChar, unsigned int pTextureSlot = 0) const override;
    };
}