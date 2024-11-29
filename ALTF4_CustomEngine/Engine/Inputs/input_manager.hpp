/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_manager.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the input manager class.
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

// For Camera Manager for camera transform
#include "../Camera/camera_manager.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class InputManager
	{

	public:

		// Initialises the private variables with default values and GLFW Keys/Buttons for the list
		InputManager(CameraManager& cameraManager_);

		// Function that records and compiles all inputs taken into the statelists
		void ProcessInput(GLFWwindow* window);

		// Checks if the key indicated is pressed
		bool CheckKeyPressed(int key) { return keyStateList_[key]; };

		// Checks if the key indicated is released
		bool CheckKeyReleased(int key);

		// Checks if the key indicated has been triggered (pressed and quickly released)
		bool CheckKeyTriggered(int key);

		// Checks if the key indicated is being held down
		bool CheckKeyHeld(int key);

		// Sets the keyStateList_ and prevKeyStateList_ with true or false depending on if it is pressed
		void SetKeyState(int key, bool state);

		// Checks if the mouse button has been pressed
		bool CheckMouseButtonPressed(int button) { return mouseButtonStateList_[button]; };

		// Checks if the mouse button has been released
		bool CheckMouseButtonReleased(int button);

		// Checks if the mouse button indicated has been triggered (pressed and quickly released)
		bool CheckMouseButtonTriggered(int button);

		// Checks if the mouse button indicated is being held down
		bool CheckMouseButtonHeld(int button);

		// Sets the mouseButtonStateList_ and prevMouseButtonList_ with true or false depending on if it is pressed
		void SetMouseButtonState(int button, bool state);

		// Returns the current mouse position in screen coordinates
		Vector2D CheckMousePos() const { return mousePos_; };

		// Returns the current mouse position in world coordinates
		// Vector2D GetMouseWorldPos(); 

		void Clear();

	protected:

		// Map of keys and their pressed states
		// For a list of keys https://www.glfw.org/docs/3.3/group__keys.html#gabf48fcc3afbe69349df432b470c96ef2
		std::unordered_map<int, bool> keyStateList_;

		// Map of previously recorded keys and their pressed states
		// For a list of keys https://www.glfw.org/docs/3.3/group__keys.html#gabf48fcc3afbe69349df432b470c96ef2
		std::unordered_map<int, bool> prevKeyStateList_;

		// Map of mouse buttons and their pressed states
		// For a list of mouse buttons https://www.glfw.org/docs/3.3/group__buttons.html#ga3e2f2cf3c4942df73cc094247d275e74
		std::unordered_map<int, bool> mouseButtonStateList_;

		// Map of previously recorded mouse buttons and their pressed states
		// For a list of mouse buttons https://www.glfw.org/docs/3.3/group__buttons.html#ga3e2f2cf3c4942df73cc094247d275e74
		std::unordered_map<int, bool> prevMouseButtonList_;

		// Vector2D containing the mouse Xpos and Ypos values
		Vector2D mousePos_;

		CameraManager& cameraManager;
	};//end of class InputSystem

}//end of namespace Engine
#endif// __INPUT_MANAGER__