/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		main.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the entry point of the application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Pre-compiled headers for the core engine
#include "Engine/core.hpp"

// TEMPORARY Game Loop
#include "game_loop.cpp"

//===================//
//  DEFINITIONS
//===================//

int WINAPI wWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR lpCmdLine,
	_In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	// Initialise console
	Window::Console console;

	if (console.initialise() == false)
	{
		console.generateErrorReport("Failed to initialise console!");
		return 0;
	}
	std::cout << "Console Initialised" << std::endl;

	// Initialise window application
	Window::WindowApplication windowApplication;

	if (windowApplication.loadConfig(L"Assets/config.ini") == false)
	{
		std::cout << "Using default configurations" << std::endl;
	}
	
	windowApplication.registerClass(hInstance);

	if (windowApplication.initialise(hInstance, nCmdShow) == false)
	{
		console.generateErrorReport("Failed to create window application!");
		return 0;
	}

	std::cout << "Windows application created successfully" << std::endl;

	// Enable memory leak detection (DEBUG MODE only)
#ifdef _DEBUG
	Window::MemoryLeakDetector memoryLeakDetector;
	memoryLeakDetector.enableMemoryLeakDetection();
	// memoryLeakDetector.captureInitialMemoryState();
#endif	

	// Run application
	try
	{
		// TEMPORARY Game loop for debugging purposes
		StartGameLoop();
		while (windowApplication.run() == true)
		{
			UpdateGameLoop();
		}
	}
	catch (std::exception const& exception)
	{
		console.handleException(exception);
	}

	ExitGameLoop();
	
	// Clean resources
	std::cout << "Clearing resources..." << std::endl;
	windowApplication.terminate();
	std::cout << "Windows application terminated" << std::endl;;

	// Dump memory leaks (DEBUG MODE only)
#ifdef _DEBUG
	// memoryLeakDetector.captureCurrentMemoryState();
	// memoryLeakDetector.dumpMemoryLeaks();
#endif

	// End of program confirmation
	std::cout << "Press enter to close window" << std::endl;
	std::cin.get();

	// Terminate console
	console.terminate();

	return 0;
}