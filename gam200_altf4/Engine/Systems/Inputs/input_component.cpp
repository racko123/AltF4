/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_component.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the input component class.
\log        23/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "input_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// default constructor
	InputComponent::InputComponent() : mousePos{ 0.0f,0.0f }
	{
		// Initializes the map with all default 
		// GLFW keys and sets to false
		for (int key = GLFW_KEY_SPACE;
			key <= GLFW_KEY_LAST;
			++key)
		{
			keyStateList[key] = false;
		}

		// Initializes the map with all default
		// GLFW mouse buttons and sets to false
		for (int mouseButton = GLFW_MOUSE_BUTTON_1;
			mouseButton <= GLFW_MOUSE_BUTTON_MIDDLE;
			++mouseButton)
		{
			mouseButtonStateList[mouseButton] = false;
		}
	}

	std::string InputComponent::Serialize()
	{
		return "";
	}

	void InputComponent::Deserialize(std::string const& data)
	{
		UNREFERENCED_PARAMETER(data);
	}

}//end of namespace Engine