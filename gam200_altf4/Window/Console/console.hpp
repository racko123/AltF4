/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the Console class, which provides a
            console for debug logging through std::cout and std::cerr.
\log		11/09/24 - Created file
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
			bool initialise();

			// Cleans up and closes the console
			void terminate();

			// Handles exception by logging the error message
			void handleException(std::exception const& exception);

			// Generates a error report to a file
			void generateErrorReport(std::string const& errorMessage);

		private:
			// Pointer to the console file stream
			FILE* consoleFile_;
	};
}

#endif __CONSOLE__