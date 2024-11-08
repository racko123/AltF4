/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
@file    	font_loader.hpp
@author  	Ang Jing Ting (a.jingting@digipen.edu)
@brief    	This file contains function declarations for functions that will
            deal with loading font files.
@log		31/10/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS GUARD
//===================//
#ifndef __FONT_LOADER__
#define __FONT_LOADER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

namespace Engine
{
    // Represents a single character in the font
    struct Character
    {
        unsigned int textureID;  // ID handle of the glyph texture
        glm::ivec2   size;       // Size of glyph
        glm::ivec2   bearing;    // Offset from baseline to left/top of glyph
        unsigned int advance;    // Offset to advance to next glyph
    };

    class FontLoader
    {
        public:
            // Function to load font
            void LoadFont(const std::string& fontPath, unsigned int fontSize = 48);

            // Map container that holds all the characters
            std::map<char, Character> characters;

            // Get the default font size
            unsigned int GetDefaultFontSize() const;

        protected:
            // Function to load character glyphs into the map
            void LoadCharacters();

        private:
            FT_Library ft_;
            FT_Face face_;
            unsigned int fontSize_;

    };

}//end of namespace Engine

#endif// __FONT_LOADER__