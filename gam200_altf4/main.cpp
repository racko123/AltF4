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
	UNREFERENCED_PARAMETER(hInstance);
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);

	// Initialise console
	Window::Console console;

	if (console.Initialise() == false)
	{
		console.GenerateErrorReport("Failed to initialise console!");
		return 0;
	}
	std::cout << "Console Initialised" << std::endl;

	// Initialise window application
	//Window::WindowApplication windowApplication;
	//
	//if (windowApplication.LoadConfig(L"Assets/config.ini") == false)
	//{
	//	std::cout << "Using default configurations" << std::endl;
	//}
	//
	//windowApplication.RegisterWindowClass(hInstance);
	//
	//if (windowApplication.Initialise(hInstance, nCmdShow) == false)
	//{
	//	console.GenerateErrorReport("Failed to create window application!");
	//	return 0;
	//}

	//std::cout << "Windows application created successfully" << std::endl;

	 //CODE NEEDED TO WORK FOR TEXURE LOADER AS OPENGL NEED TO BE INITIALIZE
	// Part 1
	if (!Window::GLFWApplication::Initialise(800, 600, "GAM"))
	{
		std::cout << "Failed to initialize GLFW window!" << std::endl;
		return 0;
	}

	// Enable memory leak detection (DEBUG MODE only)
#ifdef _DEBUG
	Window::MemoryLeakDetector memoryLeakDetector;
	memoryLeakDetector.EnableMemoryLeakDetection();
#endif	

	// Run application
	try
	{
		// TEMPORARY Game loop for debugging purposes
		StartGameLoop();
		//while (windowApplication.Run() == true)
		while(glfwWindowShouldClose(Window::GLFWApplication::ptrWindow_) == false)
		{
			glfwPollEvents();
			Window::GLFWApplication::UpdateTime(1.0);
			UpdateGameLoop();
			glfwSwapBuffers(Window::GLFWApplication::ptrWindow_);
		}
	}
	catch (std::exception const& exception)
	{
		console.HandleException(exception);
	}

	ExitGameLoop();
	
	// Clean resources
	std::cout << "Clearing resources..." << std::endl;
	// windowApplication.Terminate();
	glfwDestroyWindow(Window::GLFWApplication::ptrWindow_);
	std::cout << "Windows application terminated" << std::endl;;

	// End of program confirmation
	std::cout << "Press enter to close window..." << std::endl;
	std::cin.get();

	// Terminate console
	console.Terminate();

	return 0;
}
