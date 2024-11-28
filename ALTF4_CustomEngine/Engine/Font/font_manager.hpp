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

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"

// Reference to the Text Component
#include "../Systems/Graphics/text_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class FontManager
	{
	public:
		// Default constructor for FontManager
		FontManager();

		// Function to render text strings
		static void RenderText(FontLoader* currentFont, const std::string& text, Vector2D position, float scale, TextAlignment textAlignment);

		// static variables for VAO and VBO specifically for text rendering
		static inline GLuint textVAO, textVBO;
	};

} //end of namespace Engine

#endif	// __FONT_MANAGER__