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


#include "input_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class InputSystem : public Engine::System
	{

	public:
		InputSystem(Engine::ComponentManager& cm);

		//pure virtual functions must be overidden in derived classes
		void Initialise() override;
		void Update() override;
		void Terminate() override;

		// Callback functions receive data from the glfwSet****Callback and perform logic
		static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
		static void MousePosCallback(GLFWwindow* window, double xpos, double ypos);

		// Set the pressed state of the mouse and key
		static void setIsKeyPressed(int key, bool isPressed);
		static void setIsMouseButtonPressed(int button, bool isPressed);

		// Gets the pressed state of the mouse and key
		bool getIsKeyPressed(int key);
		bool getIsMouseButtonPressed(int button);

	};//end of class InputSystem

}//end of namespace Engine
#endif __INPUT_SYSTEM__