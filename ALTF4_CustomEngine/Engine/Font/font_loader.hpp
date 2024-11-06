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
            void LoadFont(const std::string& fontPath, unsigned int fontSize);

        //protected:
            // Map container that holds all the characters
            std::unordered_map<char, Character> characters_;

            // Function to load character glyphs into the map
            void LoadCharacters();

            void Setup()
            {
                glGenVertexArrays(1, &VAO);
                glGenBuffers(1, &VBO);

                // Bind the VAO and VBO
                glBindVertexArray(VAO);
                glBindBuffer(GL_ARRAY_BUFFER, VBO);

                // Allocate memory for 6 vertices per character quad (two triangles), each with 4 values (x, y, tex_x, tex_y)
                glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);

                // Configure the vertex attribute pointers for position and texture coordinates
                glEnableVertexAttribArray(0);
                glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);

                glBindBuffer(GL_ARRAY_BUFFER, 0);
                glBindVertexArray(0);
            }

            GLuint VAO;
            GLuint VBO;

        private:
            FT_Library ft_;
            FT_Face face_;
            unsigned int fontSize_{ 48 };

    };

}//end of namespace Engine

#endif// __FONT_LOADER__