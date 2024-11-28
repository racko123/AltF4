/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
@file    	font_loader.cpp
@author  	Ang Jing Ting (a.jingting@digipen.edu)
@brief    	This file contains function defitions for functions that will
            deal with loading font files.
@log		31/10/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS
//===================//

// Main header
#include "font_loader.hpp"

namespace Engine
{
    void FontLoader::LoadFont(const std::string& fontPath, unsigned int fontSize)
    {
        if (FT_Init_FreeType(&ft_))
        {
            THROW_ERROR("Could not initialize FreeType Library.");
        }

        //std::string fontPath = std::filesystem::current_path().string() + "/Assets/Fonts";
        if (FT_New_Face(ft_, fontPath.c_str(), 0, &face_))
        {
            THROW_ERROR("Could not load font.");
        }

        fontSize_ = fontSize;
        FT_Set_Pixel_Sizes(face_, 0, fontSize_);
        LoadCharacters();

        // free FreeType resources
        FT_Done_Face(face_);
        FT_Done_FreeType(ft_);
    }

    unsigned int FontLoader::GetDefaultFontSize() const
    {
        return fontSize_;
    }

    void FontLoader::LoadCharacters()
    {
        // clear the map (if any)
        characters.clear();

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // disable byte-alignment restriction

        for (unsigned char c = 0; c < 128; c++)
        {
            // load character glyph 
            if (FT_Load_Char(face_, c, FT_LOAD_RENDER))
            {
                std::cout << "ERROR: Failed to load Glyph for character: " << c << std::endl;
                continue;
            }

            // generate texture
            GLuint texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);
            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RED,
                face_->glyph->bitmap.width,
                face_->glyph->bitmap.rows,
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                face_->glyph->bitmap.buffer
            );

            // set texture options
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            // now store character for later use
            Character character = {
                texture,
                glm::ivec2(face_->glyph->bitmap.width, face_->glyph->bitmap.rows),
                glm::ivec2(face_->glyph->bitmap_left, face_->glyph->bitmap_top),
                static_cast<unsigned int>(face_->glyph->advance.x)
            };
            characters.insert(std::pair<char, Character>(c, character));
        }
    }

}//end of namespace Engine
