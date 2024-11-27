/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color_component.hpp
@author  	a.jingting@digipen.edu
@brief    	This file contains the definition for the text component.
@log		31/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __TEXT_COMPONENT__ 
#define __TEXT_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	enum class TextAlignment
	{
		TopLeft,		// Text is aligned to the top-left corner.
		TopRight,		// Text is aligned to the top-right corner.
		Center,			// Text is centered both horizontally and vertically.
		BottomLeft,		// Text is aligned to the bottom-left corner.
		BottomRight,	// Text is aligned to the bottom-right corner.
		MiddleLeft,		// Text is aligned to the middle-left edge.
		MiddleRight,	// Text is aligned to the middle-right edge.
	};

	class TextComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		// Default constructor thaat initialize the model and shader ref to color
		TextComponent() : shaderRef_("text"), fontName(), textContent("Sample Text"), fontSize(48.0f), 
			textAlignment(TextAlignment::Center),textColor(PresetColor::COLOR_BLACK), isFollowCamera(false) {}

		// Get the reference to the shader program
		const std::string& GetShaderRef() const { return shaderRef_; };

		//===================//
		// Data Member
		//===================//
		std::string shaderRef_;
		std::string fontName;
		std::string textContent;
		TextAlignment textAlignment;
		bool isFollowCamera;
		float fontSize;
		Color4D textColor;
	};
}


#endif// __TEXT_COMPONENT__