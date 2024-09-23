/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_component.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the input component class.
\log        23/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef INPUT_COMPONENT
#define INPUT_COMPONENT

//===================//
//  HEADERS
//===================//
// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class InputComponent : public Component
	{
	public:
		// default constructor
		InputComponent();

		std::string Serialize() override;

		void Deserialize(std::string const& data);

		// Map of keys and their pressed states
		// For a list of keys https://www.glfw.org/docs/3.3/group__keys.html#gabf48fcc3afbe69349df432b470c96ef2
		std::unordered_map<int, bool> keyStateList;

		// Map of mouse buttons and their pressed states
		// For a list of mouse buttons https://www.glfw.org/docs/3.3/group__buttons.html#ga3e2f2cf3c4942df73cc094247d275e74
		std::unordered_map<int, bool> mouseButtonStateList;

		// Vector2D containing the mouse Xpos and Ypos values
		Vector2D mousePos;

		// Maybe implement to disable inputs
		/*bool isEnabled;*/

	}; //end of class InputComponent
} //end of namespace Engine

#endif INPUT_COMPONENT