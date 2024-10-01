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
#include "input_manager.hpp"

//===================//
//  DEFINITIONS
//===================//

namespace Engine
{
	
	InputManager::InputManager()
		: keyStateList(), mouseButtonStateList()
	{
	}

	void InputManager::ProcessInput(GLFWwindow* window)
	{
		double xPos, yPos;
		glfwGetCursorPos(window, &xPos, &yPos);
		mousePos.x = static_cast<float>(xPos);
		mousePos.y = static_cast<float>(yPos);

		for (auto i = keyStateList.begin(); i != keyStateList.end(); i++) 
		{

			int state = glfwGetKey(window, i->first);
			if (state == GLFW_PRESS)
			{
				SetKeyState(i->first, true);
			}
			else if (state == GLFW_REPEAT)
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

	void InputManager::SetKeyState(int key, bool state)
	{
		// Update the previous state first
		prevKeyStateList[key] = keyStateList[key];
		// Update the current state
		keyStateList[key] = state;
	}

	bool InputManager::CheckKeyReleased(int key)
	{
		if (prevKeyStateList[key] == true && keyStateList[key] == false) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckKeyTriggered(int key)
	{
		if (prevKeyStateList[key] == false && keyStateList[key] == true) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckKeyHeld(int key)
	{
		std::cout << prevKeyStateList[key] << ", " << keyStateList[key] << std::endl; // ???????? WHY DOES THIS TRIGGER THE IF (this is such a temporary fix bruh)
		if (prevKeyStateList[key] == true && keyStateList[key] == true) {
			return true;
		}
		return false;
	}

	void InputManager::SetMouseButtonState(int key, bool state) 
	{
		// Update the previous state first
		prevMouseButtonList[key] = mouseButtonStateList[key];
		// Update the current state
		mouseButtonStateList[key] = state;
	}

	bool InputManager::CheckMouseButtonReleased(int key)
	{
		if (prevMouseButtonList[key] == true && mouseButtonStateList[key] == false) {
			return true;
		}
		return false;
	}
	
	bool InputManager::CheckMouseButtonTriggered(int button)
	{
		if (prevMouseButtonList[button] == false && mouseButtonStateList[button] == true) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckMouseButtonHeld(int button)
	{
		if (prevMouseButtonList[button] == true && mouseButtonStateList[button] == true) {
			return true;
		}
		return false;
	}

	void InputManager::Clear()
	{
		keyStateList.clear();
		mouseButtonStateList.clear();
	}

}