/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		glfw_application.hpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains the declarations for the GLFWApplication class for
			creating and managing a Windows application using GLFW.
\log		22/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __GLFW_APPLICATION__ 
#define __GLFW_APPLICATION__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATION
//===================//

namespace Window
{
	class GLFWApplication {
	public:
		// Initialises the GLFW context window with the given width, height and window title
		static bool Initialise(GLint width, GLint height, std::string windowTitle);

		// GLFW Callback functions
		// Callback function if a GLFW function fails
		static void ErrorCallback(int error, char const* desctiption);

		// Callback function when the window gets resized
		static void FrameBufferSizeCallback(GLFWwindow* window, int width, int height);

		// Updates the delta time, and FPS with the given interval (also prints the FPS to console)
		static void UpdateTime(double fpsInterval = 1.0);

		// Returns the width of the window
		GLint GetWidth() const;

		// Returns the height of the window
		GLint GetHeight() const;

		// Returns the time between previous and current frames
		static const GLdouble GetDeltaTime();

		// Returns the title of the window
		//std::string GetWindowTitle() const;


		// Functions for debugging purposes
		// Callback function for keyboard inputs
		static void KeyboardCallback(GLFWwindow* window, int key, int scanCode, int action, int modifier);

		// Callback function for mouse button inputs
		static void mousebutton_cb(GLFWwindow* window, int mouseButton, int action, int modifier);

		// Callback function for mouse position
		static void mousepos_cb(GLFWwindow* window, double xPosition, double yPosition);

		// Setups callbacks for events used by the application
		static void SetupEventCallbacks();


		// public data members
		// Pointer to the GLFW window
		static inline GLFWwindow* ptrWindow_;
		// FPS of the application
		static inline GLdouble fps_;

	private:
		// Width of the window
		static inline GLint width_;
		// Height of the window
		static inline GLint height_;
		// Time between previous and current frames
		static inline GLdouble deltaTime_;
		// Title of the window
		static inline std::string windowTitle_;

	};
}
#endif