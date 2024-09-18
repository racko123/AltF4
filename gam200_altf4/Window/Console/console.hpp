/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the Console class, which provides a
            console for debug logging through std::cout and std::cerr.
\log		11/09/24 - Created file
			19/09/24 - Updated PrintFps() function
*/
//========================================================================================//

// Header Guard
#ifndef __CONSOLE__ 
#define __CONSOLE__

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
	// A class for managing console input and output streams with exception handling
	class Console
	{
		public:
			// Initialises the console and redirects the input and output streams
			bool Initialise();

			// Cleans up and closes the console
			void Terminate();

			// Handles exception by logging the error message
			void HandleException(std::exception const& exception);

			// Generates a error report to a file
			void GenerateErrorReport(std::string const& errorMessage);

			// Function to print calculated FPS to console
			// Use in game loop by calling console.PrintFps()
			void PrintFps();

		private:
			// Pointer to the console file stream
			FILE* consoleFile_;
	};
}

#endif __CONSOLE__