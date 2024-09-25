/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_system.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the input system class.
\log        23/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __INPUT_SYSTEM__
#define __INPUT_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Inherit from System
#include "../system.hpp"

// For GLFW window
#include "../../Window/Application/glfw_application.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class InputSystem : public Engine::System
	{

	public:
		InputSystem(Engine::ComponentManager& cm);
		//InputSystem(EventSystem& eventSystem);

		//pure virtual functions must be overidden in derived classes
		void Initialise() override;
		void Update() override;
		void Terminate() override;

		void ProcessInput(GLFWwindow* window);

		bool CheckKeyPressed(int key) { return keyStateList[key]; };
		bool CheckKeyReleased(int key);
		void SetKeyState(int key, bool state);

		bool CheckMouseButtonPressed(int button) { return mouseButtonStateList[button]; };
		bool CheckMouseButtonReleased(int button);
		void SetMouseButtonState(int button, bool state);

		Vector2D CheckMousePos() const { return mousePos; };

	protected:

		// Map of keys and their pressed states
		// For a list of keys https://www.glfw.org/docs/3.3/group__keys.html#gabf48fcc3afbe69349df432b470c96ef2
		std::unordered_map<int, bool> keyStateList;
		std::unordered_map<int, bool> prevKeyStateList;

		// Map of mouse buttons and their pressed states
		// For a list of mouse buttons https://www.glfw.org/docs/3.3/group__buttons.html#ga3e2f2cf3c4942df73cc094247d275e74
		std::unordered_map<int, bool> mouseButtonStateList;
		std::unordered_map<int, bool> prevMouseButtonList;

		// Vector2D containing the mouse Xpos and Ypos values
		Vector2D mousePos;

		// Maybe implement to disable inputs
		/*bool isEnabled;*/

	};//end of class InputSystem

}//end of namespace Engine
#endif __INPUT_SYSTEM__