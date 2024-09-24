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

		bool CheckKeyPressed(int key) { return keyStateList[key]; };
		bool CheckMouseButtonPressed(int button) { return mouseButtonStateList[button]; };

		void SetKeyState(int key, bool state);

	protected:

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

	};//end of class InputSystem

	// Callback functions receive data from the glfwSet****Callback and perform logic
	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	void MousePosCallback(GLFWwindow* window, double xpos, double ypos);

}//end of namespace Engine
#endif __INPUT_SYSTEM__