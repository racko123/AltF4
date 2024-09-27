////////////////////////////////////////////////////////////////////////////////////////////
// DEPRECATED                                                                             //
// A PLACEHOLDER IMPLEMENTATION FOR WINDOWS APPLICATION, REPLACED BY GLFW                 //
////////////////////////////////////////////////////////////////////////////////////////////

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		window_application.hpp
*/
//========================================================================================//

// Header Guard
#ifndef __WINDOW_APPLICATION__ 
#define __WINDOW_APPLICATION__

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
	class WindowApplication
	{
		public:
			// Loads configuration settings from path.
			bool LoadConfig(std::wstring const& filePath);

			// Initialises the window application with the given instance and command show.
			bool Initialise(HINSTANCE hInstance, int nCmdShow);

			// Registers the window class with the specified instance.
			ATOM RegisterWindowClass(HINSTANCE hInstance);

			// Runs the main application loop.
			bool Run();

			// Cleans up and terminates the window application.
			void Terminate();

			// Returns the width of the window.
			int GetWindowWidth() const;

			// Returns the height of the window.
			int GetWindowHeight() const;

		private:
			// Handle to the application instance.
			HINSTANCE hInstance_;
			// Title of the window.
			std::wstring windowTitle_;
			// Name of the window class.
			std::wstring windowClassName_;
			// Handle to the window.
			HWND windowHandle_;
			// Message structure for window messages.
			MSG windowMessage_;

			// Width of the window.
			int width_;
			// Height of the window.
			int height_;
	};
}
#endif __WINDOW_APPLICATION__