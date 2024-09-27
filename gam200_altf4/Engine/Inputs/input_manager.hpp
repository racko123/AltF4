/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_manager.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the input system class.
\log        23/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __INPUT_MANAGER__
#define __INPUT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// For GLFW window
#include "../../Window/Application/glfw_application.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class InputManager
	{

	public:
		InputManager();

		void ProcessInput(GLFWwindow* window);
		void EnableInput(bool state);

		bool CheckKeyPressed(int key) { return keyStateList_[key]; };
		bool CheckKeyReleased(int key);
		bool CheckKeyTriggered(int key);
		bool CheckKeyHeld(int key);
		void SetKeyState(int key, bool state);

		bool CheckMouseButtonPressed(int button) { return mouseButtonStateList_[button]; };
		bool CheckMouseButtonReleased(int button);
		bool CheckMouseButtonTriggered(int button);
		bool CheckMouseButtonHeld(int button);
		void SetMouseButtonState(int button, bool state);

		Vector2D CheckMousePos() const { return mousePos_; };

		void Clear();

	protected:

		// Map of keys and their pressed states
		// For a list of keys https://www.glfw.org/docs/3.3/group__keys.html#gabf48fcc3afbe69349df432b470c96ef2
		std::unordered_map<int, bool> keyStateList_;
		std::unordered_map<int, bool> prevKeyStateList_;

		// Map of mouse buttons and their pressed states
		// For a list of mouse buttons https://www.glfw.org/docs/3.3/group__buttons.html#ga3e2f2cf3c4942df73cc094247d275e74
		std::unordered_map<int, bool> mouseButtonStateList_;
		std::unordered_map<int, bool> prevMouseButtonList_;

		// Vector2D containing the mouse Xpos and Ypos values
		Vector2D mousePos_;

		// Maybe implement to disable inputs
		bool isEnabled_;

	};//end of class InputSystem

}//end of namespace Engine
#endif __INPUT_MANAGER__