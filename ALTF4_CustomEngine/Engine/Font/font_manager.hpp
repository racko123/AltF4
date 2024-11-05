/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       font_manager.hpp
\author     Ang Jing Ting (a.jingting@digipen.edu)
\brief      This file includes function declarations for the font manager.
			
\log        31/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __FONT_MANAGER__
#define __FONT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Font loader reference
#include "font_loader.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class FontManager
	{
	public:
		FontManager();

		void LoadFonts(const std::string& fontName, unsigned int fontSize = 48);

		static inline GLuint textVAO, textVBO;

		static FontLoader* getFont(const std::string& fontName);
	private:

		static inline std::unordered_map<std::string, std::unique_ptr<FontLoader>> fonts;
	};

} //end of namespace Engine

#endif	// __FONT_MANAGER__