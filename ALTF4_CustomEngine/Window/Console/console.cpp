/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.cpp
\author		Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief		This file contains function definitions for the console class.
\log		07/09/24 - Created file
			19/09/24 - Updated PrintFps() function
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "console.hpp"

//===================//
//  DEFINITIONS
//===================//

std::vector<std::string> Window::Console::consoleLogs_;

// Initialises the console and redirects the input and output streams
bool Window::Console::Initialise()
{
	// Deprecated since we launching the executable as a console app
	
	//if (GetConsoleWindow() != NULL || AllocConsole() == false)
	//{
	//	return false;
	//}

	//freopen_s(&consoleFile_, "CONOUT$", "w", stdout);
	//freopen_s(&consoleFile_, "CONOUT$", "w", stderr);
	//freopen_s(&consoleFile_, "CONIN$", "r", stdin);

	return true;
}

// Cleans up and closes the console
void Window::Console::Terminate()
{
	// Deprecated since we launching the executable as a console app

	//FreeConsole();
}

// Handles exception by logging the error message
void Window::Console::HandleException(std::exception const& exception)
{
	std::cerr << "An exception is thrown, generating error report!" << std::endl;
	std::cerr << "====================================" << std::endl;
	std::cerr << exception.what() << std::endl;
	std::cerr << "====================================" << std::endl;
	GenerateErrorReport(exception.what());
}

// Generates a error report to a file
void Window::Console::GenerateErrorReport(std::string const& errorMessage)
{
	std::ofstream errorReportFile("error_report.txt", std::ios::app);

	if (errorReportFile.is_open() == false)
	{
		std::cerr << "Failed to generate report!" << std::endl;
		return;
	}

	errorReportFile << "====================================" << std::endl;
	errorReportFile << "Error Message: " << errorMessage << std::endl;
	errorReportFile << "====================================" << std::endl;

	errorReportFile.close();

	std::cerr << "Report generated in error_report.txt!" << std::endl;

}

// Function to print calculated FPS to console
// Use in game loop by calling console.PrintFps()
void Window::Console::PrintFps() 
{
	// This will store fps
	static int framesPerSecond = 0;

	// This will hold the time from the last checked
	static float lastTime = 0.0f;

	// Returns the number of milliseconds since System started converted to seconds
	float currentTime = 0.001f;

	//Counts number of frames / number of times game loops
	++framesPerSecond;

	//After 1 second has elapsed
	if (currentTime - lastTime >= 1.0f)
	{
		//Divide fps by time taken for accurate reading
		framesPerSecond /= static_cast<int>(currentTime - lastTime);

		//Reset lastTime to current time and print fps
		lastTime = currentTime;
		Window::Console::Log("FPS: " + std::to_string(framesPerSecond));
		framesPerSecond = 0;
	}

}

void Window::Console::Log(std::string const& message)
{
	consoleLogs_.push_back(message);
	std::cout << message << std::endl;
}

void Window::Console::ClearLogs()
{
	consoleLogs_.clear();
}

std::vector<std::string> const& Window::Console::GetLogs()
{
	return consoleLogs_;
}