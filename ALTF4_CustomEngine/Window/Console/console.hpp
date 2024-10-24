/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.hpp
\author		Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief		This file contains function declarations for the console class.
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

#include <exception>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>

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
			static bool Initialise();

			// Cleans up and closes the console
			static void Terminate();

			// Handles exception by logging the error message
			static void HandleException(std::exception const& exception);

			// Generates a error report to a file
			static void GenerateErrorReport(std::string const& errorMessage);

			// Function to print calculated FPS to console
			// Use in game loop by calling console.PrintFps()
			static void PrintFps();

			// Log message and print to std::cout
			static void Log(std::string const& message);

			// Clear console logs
			static void ClearLogs();

			// Get console logs
			static std::vector<std::string> const& GetLogs();

		private:
			// Pointer to the console file stream
			// FILE* consoleFile_;
			static std::vector<std::string> consoleLogs_;
	};
}

#endif// __CONSOLE__