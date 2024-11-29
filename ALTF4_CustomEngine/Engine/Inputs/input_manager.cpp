/*= ====================================================================================== =//
| All content � 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_manager.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the input manager class.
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

	InputManager::InputManager(CameraManager& cameraManager_) : cameraManager(cameraManager_)
	{
		
		for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key) {
			keyStateList_[key] = false;
			prevKeyStateList_[key] = false;
		}

		for (int button = GLFW_MOUSE_BUTTON_1; button <= GLFW_MOUSE_BUTTON_MIDDLE; ++button) {
			mouseButtonStateList_[button] = false;
			prevMouseButtonList_[button] = false;
		}
	}

	void InputManager::ProcessInput(GLFWwindow* window)
	{
		double xPos, yPos;
		glfwGetCursorPos(window, &xPos, &yPos);
		mousePos_.x = static_cast<float>(xPos);
		mousePos_.y = static_cast<float>(yPos);

		for (auto i = keyStateList_.begin(); i != keyStateList_.end(); i++)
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

		for (auto i = mouseButtonStateList_.begin(); i != mouseButtonStateList_.end(); i++)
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
		prevKeyStateList_[key] = keyStateList_[key];
		// Update the current state
		keyStateList_[key] = state;
	}

	bool InputManager::CheckKeyReleased(int key)
	{
		if (prevKeyStateList_[key] == true && keyStateList_[key] == false) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckKeyTriggered(int key)
	{
		if (prevKeyStateList_[key] == false && keyStateList_[key] == true) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckKeyHeld(int key)
	{
		if (prevKeyStateList_[key] == true && keyStateList_[key] == true) {
			return true;
		}
		return false;
	}

	void InputManager::SetMouseButtonState(int key, bool state)
	{
		// Update the previous state first
		prevMouseButtonList_[key] = mouseButtonStateList_[key];
		// Update the current state
		mouseButtonStateList_[key] = state;
	}

	bool InputManager::CheckMouseButtonReleased(int key)
	{
		if (prevMouseButtonList_[key] == true && mouseButtonStateList_[key] == false) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckMouseButtonTriggered(int button)
	{
		if (prevMouseButtonList_[button] == false && mouseButtonStateList_[button] == true) {
			return true;
		}
		return false;
	}

	bool InputManager::CheckMouseButtonHeld(int button)
	{
		if (prevMouseButtonList_[button] == true && mouseButtonStateList_[button] == true) {
			return true;
		}
		return false;
	}

	void InputManager::Clear()
	{
		keyStateList_.clear();
		mouseButtonStateList_.clear();
	}

	// Vector2D InputManager::GetMouseWorldPos()
	// {
	// 	// Map X from [0, screenWidth] to [-worldWidth / 2, worldWidth / 2]
	// 	float worldX = 
	// 		(mousePos_.x / Window::GLFWApplication::windowDefaultWidth) * 
	// 		Window::GLFWApplication::windowWidth - (Window::GLFWApplication::windowWidth / 2);
	// 
	// 	// Map Y from [0, screenHeight] to [worldHeight / 2, -worldHeight / 2] (flip Y-axis for screen coordinates)
	// 	float worldY = 
	// 		(1.0f - mousePos_.y / Window::GLFWApplication::windowDefaultHeight) * 
	// 		Window::GLFWApplication::windowHeight - (Window::GLFWApplication::windowHeight / 2);
	// 
	// 	return Vector2D(worldX, worldY);
	// }
}