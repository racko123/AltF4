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

	void InputSystem::Initialise()
	{
		//register Input component
		componentManager_.RegisterComponent<InputComponent>("InputComponent");
	}

	void InputSystem::Update()
	{
		//retrieve object pool for input
		ObjectPool<InputComponent>& inputPool = componentManager_.GetComponentPool<InputComponent>();
		for (size_t index : inputPool.GetAllActiveObjectIndexes())
		{
			InputComponent& InputComponent = inputPool.GetObjectReference(index);

			// Updates values
			// Note ask kori or someone if glfwSetKeyCallbacks are supposed to be here or glfw_app
			//also where event callback is meant to be placed
		}
	}

	void InputSystem::Terminate() {}

	void InputSystem::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(key);
		UNREFERENCED_PARAMETER(scancode);
		UNREFERENCED_PARAMETER(action);
		UNREFERENCED_PARAMETER(mods);
	}

	void InputSystem::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(button);
		UNREFERENCED_PARAMETER(action);
		UNREFERENCED_PARAMETER(mods);
	}

	void InputSystem::MousePosCallback(GLFWwindow* window, double xpos, double ypos)
	{
		UNREFERENCED_PARAMETER(window);
		UNREFERENCED_PARAMETER(xpos);
		UNREFERENCED_PARAMETER(ypos);
	}

	void InputSystem::setIsKeyPressed(int key, bool isPressed)
	{
		UNREFERENCED_PARAMETER(key);
		UNREFERENCED_PARAMETER(isPressed);
	}

	void InputSystem::setIsMouseButtonPressed(int button, bool isPressed)
	{
		UNREFERENCED_PARAMETER(button);
		UNREFERENCED_PARAMETER(isPressed);
	}

	bool InputSystem::getIsKeyPressed(int key)
	{
		UNREFERENCED_PARAMETER(key);
		return false;
	}

	bool InputSystem::getIsMouseButtonPressed(int button)
	{
		UNREFERENCED_PARAMETER(button);
		return false;
	}

}