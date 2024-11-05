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
#include "font_manager.hpp"

// Font loader reference
#include "font_loader.hpp"

namespace Engine
{
    FontManager::FontManager()
    {
        // set up text VAO and VBO
        glCreateVertexArrays(1, &textVAO);
        glCreateBuffers(1, &textVBO);

        // Bind and set up VAO/VBO
        glBindVertexArray(textVAO);
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    void FontManager::LoadFonts(const std::string& fontName, unsigned int fontSize)
    {
        std::string fontPath = std::filesystem::current_path().string() + "/Assets/Fonts/" + fontName + ".ttf";
        auto newFont = std::make_unique<FontLoader>();
        newFont->LoadFont(fontPath, fontSize);

        Window::Console::Log("Loaded Font File: " + fontName);

        fonts.emplace(fontName, std::move(newFont));
    }

    FontLoader* FontManager::getFont(const std::string& fontName) {
        auto it = fonts.find(fontName);
        if (it != fonts.end()) {
            return it->second.get();
        }
        std::cerr << "ERROR: Font '" << fontName << "' not found." << std::endl;
        return nullptr;
    }

}//end of namespace Engine
