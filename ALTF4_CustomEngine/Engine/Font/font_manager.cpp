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
    void FontManager::LoadFonts(const std::string& fontName, unsigned int fontSize)
    {
        std::string fontPath = std::filesystem::current_path().string() + "/Assets/Fonts/" + fontName + ".ttf";
        auto newFont = std::make_unique<FontLoader>();
        newFont->LoadFont(fontPath, fontSize);
        fonts[fontName] = std::move(newFont);
    }

    FontLoader* FontManager::getFont(const std::string& fontName) const {
        auto it = fonts.find(fontName);
        if (it != fonts.end()) {
            return it->second.get();
        }
        std::cerr << "ERROR: Font '" << fontName << "' not found." << std::endl;
        return nullptr;
    }

}//end of namespace Engine
