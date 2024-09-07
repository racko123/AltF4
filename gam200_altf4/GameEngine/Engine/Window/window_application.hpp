/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		window_application.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the WindowApplication class for
			managing a Windows application.
\log		07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __WINDOWS__ 
#define __WINDOWS__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	/**********************************************************************************/
	/*!
	\brief
		A class that manages a Windows application window.
	*/
	/**********************************************************************************/
	class WindowApplication
	{
		public:
			/**********************************************************************************/
			/*!
			\brief
				A structure for configuring the WindowApplication.
			*/
			/**********************************************************************************/
			struct Config
			{
				// Windows class name
				std::wstring className;
				// Windows title
				std::wstring windowName;
				// The windows width
				int width;
				// The windows height
				int height;

				/**********************************************************************************/
				/*!
				\brief
					Default constructor for Config structure.
				*/
				/**********************************************************************************/
				Config();

				/**********************************************************************************/
				/*!
				\brief 
					Parameterised constructor for Config structure.

                \param[in] className (std::wstring const&)
					The window class name.

                \param[in] windowName (std::wstring const&)
					The window title.

                \param[in] width (int)
					The width of the window.

                \param[in] height (int)
					The height of the window.
				*/
				/**********************************************************************************/
				Config(std::wstring const& className, std::wstring const& windowName, 
					int width, int height);

				/**********************************************************************************/
				/*!
				\brief 
					Loads the configuration from a file.

				\param[in] filePath (std::wstring const&)
					Path to the configuration file.

				\return bool
					True if loading was successful, false otherwise.
				*/
				/**********************************************************************************/
				bool load(std::wstring const& filePath);
			};

			/**********************************************************************************/
			/*!
			\brief 
				Initialises the WindowApplication with the provided configuration.

			\param[in] hInstance (HINSTANCE)
				Handle to the current instance of the application.

			\param[in] hPrevInstance (HINSTANCE)
				Handle to the previous instance of the application.

			\param[in] pCmdLine (LPWSTR)
				Command-line arguments passed to the application.

			\param[in] nShowCmd (int)
				Controls how the window is shown.

			\param[in] config (Config const&)
				The window configuration.

			\return bool
				True if initialization was successful, false otherwise.
			*/
			/**********************************************************************************/
			bool init(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR pCmdLine,
				int nShowCmd, Config const& config);

			/**********************************************************************************/
			/*!
			\brief 
				Runs the application, entering the main loop to process events.
			*/
			/**********************************************************************************/
			void run();

			/**********************************************************************************/
			/*!
			\brief 
				Terminates the application, releasing any resources.
			*/
			/**********************************************************************************/
			void terminate();

			/**********************************************************************************/
			/*!
			\brief 
				Gets the current width of the window.

			\return int
				The width of the window.
			*/
			/**********************************************************************************/
			int getWidth() const;

			/**********************************************************************************/
			/*!
			\brief 
				Gets the current height of the window.

			\return int
				The height of the window.
			*/
			/**********************************************************************************/
			int getHeight() const;

		private:
			// Window class structure for registration
			WNDCLASS windowClass;
			// Handle to the window
			HWND windowHandle;
			// The current width of the window
			int width;
			// The current height of the window
			int height;
	};
}

#endif