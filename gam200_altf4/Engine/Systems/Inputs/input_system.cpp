/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_system.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the input system class.
\log        23/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "input_system.hpp"

namespace Engine
{
	InputSystem::InputSystem(Engine::ComponentManager& cm)
		: Engine::System("InputSystem", cm) {}

	//InputSystem::InputSystem(EventSystem& eventSystem){}

	void InputSystem::Initialise()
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

	void InputSystem::Update()
	{
		glfwSetKeyCallback(Window::GLFWApplication::ptrWindow_, KeyCallback);
	}

	void InputSystem::Terminate()
	{
		keyStateList.clear();
		mouseButtonStateList.clear();
	}

	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(scancode);
		UNREFERENCED_PARAMETER(mods);

		if (action == GLFW_PRESS)
		{
			/*InputSystem::SetKeyState(key, true);*/
		}
		else if (action == GLFW_RELEASE)
		{
			/*InputSystem::SetKeyState(key, false);*/
		}

	}

	void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(button);
		UNREFERENCED_PARAMETER(action);
		UNREFERENCED_PARAMETER(mods);
	}

	void MousePosCallback(GLFWwindow* window, double xpos, double ypos)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(xpos);
		UNREFERENCED_PARAMETER(ypos);
	}

	void InputSystem::SetKeyState(int key, bool state)
	{
		/*keyStateList[key] = state;*/
	}

}