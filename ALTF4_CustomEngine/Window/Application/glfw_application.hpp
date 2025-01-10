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
	// represents the mode to launch the application in
	enum class LaunchMode : char
	{
		Editor,
		Standalone
	};

	// configuration wrapper for initialisation
	struct Config
	{
		// success check
		bool success;
		
		// window settings
		std::string title;	
		int width;
		int height;

		// engine settings
		// LaunchMode mode;
		std::string scene;
		int fps;
		int maxObjects;
		float fixedDeltaTime;
	};

	// Loads configuration settings from path.
	Config LoadConfig(std::string const& filePath);

	struct GLFWApplication {
	
		// Initialises the GLFW context window with the given width, height and window title
		static bool Initialise(Config windowsConfig);

		// Updates the delta time, and FPS with the given interval (also prints the FPS to console)
		// If reset is enabled, this will ensure the next frame will be treated as the first frame of the application
		static void UpdateTime(double fpsInterval = 1.0, bool reset = false);

		// Sets the window title
		static void SetWindowTitle();

		// GLFW Callback function for when a file in dropped into the window
		static void DropCallback(GLFWwindow* window, int count, const char** paths);

		// GLFW Callback function for when a GLFW function fails
		static void ErrorCallback(int error, char const* desctiption);

		// GLFW Callback function for when the application is not focussed or focussed
		static void FocusCallback(GLFWwindow* window, int focused);

		// GLFW Callback function when the window gets resized
		static void FrameBufferSizeCallback(GLFWwindow* window, int width, int height);

		// GLFW function to force the application to minimise
		static void ForceMinimise();

		// GLFW Set FPS Limit for Application
		static void SetFpsLimit(double fpsLimit);

		// GLFW Set Fixed Delta Time for Application
		static void SetFixedDeltaTime(double fixedDt);

		// Sets the window size
		static void SetWindowSize(int width, int height);

		// Sets the window to full screen mode
		static void SetFullscreen();

		// Sets the window to windowed mode
		static void SetWindowed();

		// Set the cursor visibility
		static void SetCursorVisible(bool active);

		// Terminates the glfw application
		static void Quit();

		//===================//
		// Data Members
		//===================//
				
		// Pointer to the GLFW window
		static inline GLFWwindow* ptrWindow;

		// Target FPS of the application (Capped FPS)
		static inline GLdouble targetFps;

		// Target Frame Time of the application
		static inline GLdouble targetFrameTime;

		// Calculated FPS of the application
		static inline GLdouble fps;

		// Calculated FPS of the application
		static inline GLdouble fixedDeltaTime;

		// Calculated number of frames to process
		static inline GLint fixedTimeSteps;

		// Is the window focused
		static inline bool windowFocused;

		// Is the window fullscreen
		static inline bool isFullscreen;

		// Width of the window in windowedMode (based on configs)
		static inline GLint windowedModeWindowWidth;

		// Height of the window in windowedMode (based on configs)
		static inline GLint windowedModeWindowHeight;

		// Width of the window
		static inline GLint windowWidth;

		// Height of the window
		static inline GLint windowHeight;

		// Scale of the window with respects to 1920, 1080
		static inline GLdouble windowScale;

		// Width of the monitor
		static inline GLint monitorWidth;

		// Height of the monitor
		static inline GLint monitorHeight;

		// Hard coded values to represent when windowScale is 1.0
		static const inline GLint windowDefaultWidth{ 1920 };
		static const inline GLint windowDefaultHeight{ 1080 };

		// Aspect Ratio of the window
		static inline GLdouble windowAspectRatio;

		// Default aspect ratio for the window calculated using the default width and height
		static const inline GLdouble windowDefaultAspectRatio{ static_cast<GLdouble>(windowDefaultWidth) / windowDefaultHeight };

		// Time between previous and current frames
		static inline GLdouble deltaTime;

		// Title of the window
		static inline std::string windowTitle;

		// Launch mode
		static inline Window::LaunchMode mode;
	};
}
#endif// __GLFW_APPLICATION__