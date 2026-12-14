#include "pch.h"
#include "FontOpenGL.h"

#include "FontOpenGL.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include "Log.h"

namespace Zephyrus::Assets 
{
	FontOpenGL::~FontOpenGL()
	{
		Unload();
	}

	bool FontOpenGL::Load(const std::string& pFontPath, const std::string& pFileId, unsigned int pPixelHeight)
	{
        FT_Library ft;
        if (FT_Init_FreeType(&ft))
        {
            ZP_CORE_ERROR("FREETYPE: Could not init FreeType Library");
            return false;
        }

        std::string font_name = pFontPath;
        if (font_name.empty())
        {
            ZP_CORE_ERROR("FREETYPE: Failed to load font_name");
            return false;
        }

        FT_Face face;
        if (FT_New_Face(ft, font_name.c_str(), 0, &face))
        {
            ZP_CORE_ERROR("FREETYPE: Failed to load font");
            return false;
        }
        else {
            // set size to load glyphs as
            FT_Set_Pixel_Sizes(face, 0, pPixelHeight);

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

            for (unsigned char c = 0; c < 128; c++)
            {
                if (FT_Load_Char(face, c, FT_LOAD_RENDER))
                {
                    ZP_CORE_ERROR("FREETYPE: Failed to load GLYPHS");
                    continue;
                }
                unsigned int texture;
                glGenTextures(1, &texture);
                glBindTexture(GL_TEXTURE_2D, texture);
                glTexImage2D(
                    GL_TEXTURE_2D,
                    0,
                    GL_RED,
                    face->glyph->bitmap.width,
                    face->glyph->bitmap.rows,
                    0,
                    GL_RED,
                    GL_UNSIGNED_BYTE,
                    face->glyph->bitmap.buffer
                );
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

                CharacterGL ch;
                ch.TextureID = texture;
                ch.Size = Vector2D(face->glyph->bitmap.width, face->glyph->bitmap.rows);
                ch.Bearing = Vector2D(face->glyph->bitmap_left, face->glyph->bitmap_top);
                ch.Advance = face->glyph->advance.x;

                mCharacters[static_cast<char>(c)] = ch;
                mCharactersInfos[static_cast<char>(c)] = ch;
            }
            glBindTexture(GL_TEXTURE_2D, 0);
        }
        FT_Done_Face(face);
        FT_Done_FreeType(ft);

	    mFontFileId = pFileId;
	    
        return true;
	}

	void FontOpenGL::Unload()
	{
        for (auto& charTex : mCharacters)
        {
            glDeleteTextures(1, &charTex.second.TextureID);
        }
        mCharacters.clear();
	}

    const std::map<char, CharacterInfo>& FontOpenGL::GetCharacters() const
    {
        return mCharactersInfos;
    }

	void FontOpenGL::BindCharacterTexture(char pChar, unsigned int pTextureSlot) const
	{
        auto it = mCharacters.find(pChar);
        if (it != mCharacters.end())
        {
            glActiveTexture(GL_TEXTURE0 + pTextureSlot);
            glBindTexture(GL_TEXTURE_2D, it->second.TextureID);
        }
	}
}
