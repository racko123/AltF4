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
			prevKeyStateList[key] = false;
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

	}

	void InputSystem::Terminate()
	{
		keyStateList.clear();
		mouseButtonStateList.clear();
	}

	void InputSystem::ProcessInput(GLFWwindow* window)
	{
		double xPos, yPos;
		glfwGetCursorPos(window, &xPos, &yPos);
		mousePos.SetX(static_cast<float>(xPos));
		mousePos.SetY(static_cast<float>(yPos));

		for (auto i = keyStateList.begin(); i != keyStateList.end(); i++) 
		{

			int state = glfwGetKey(window, i->first);
			if (state == GLFW_PRESS)
			{
				SetKeyState(i->first, true);
			}
			else if (state == GLFW_RELEASE)
			{
				SetKeyState(i->first, false);
			}
		}

		for (auto i = mouseButtonStateList.begin(); i != mouseButtonStateList.end(); i++) 
		{

			int state = glfwGetMouseButton(window, i->first);
			if (state == GLFW_PRESS)
			{
				SetMouseButtonState(i->first, true);
			}
			else if (state == GLFW_RELEASE)
			{
				SetMouseButtonState(i->first, false);
			}
		}
	}

	void InputSystem::SetKeyState(int key, bool state)
	{
		// Update the previous state first
		prevKeyStateList[key] = keyStateList[key];
		// Update the current state
		keyStateList[key] = state;
	}

	bool InputSystem::CheckKeyReleased(int key)
	{
		if (prevKeyStateList[key] == true && keyStateList[key] == false) {
			return true;
		}
		return false;
	}

	void InputSystem::SetMouseButtonState(int key, bool state) 
	{
		// Update the previous state first
		prevMouseButtonList[key] = mouseButtonStateList[key];
		// Update the current state
		mouseButtonStateList[key] = state;
	}

	bool InputSystem::CheckMouseButtonReleased(int key)
	{
		if (prevMouseButtonList[key] == true && mouseButtonStateList[key] == false) {
			return true;
		}
		return false;
	}
}