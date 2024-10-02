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

	// Enable memory leak detection (DEBUG MODE only)
#ifdef _DEBUG
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif	

	// Initialise console
	Window::Console console;

	if (console.Initialise() == false)
	{
		console.GenerateErrorReport("Failed to initialise console!");
		return 0;
	}

	std::cout << "Console Initialised" << std::endl;

	Window::Config configFile = Window::LoadConfig(L"Assets/config.ini");

	if (configFile.success == true)
	{
		std::cout << "Using window settings from Assets/config.ini" << std::endl;
	}

	if (!Window::GLFWApplication::Initialise(configFile.width, configFile.height, configFile.GetTitle()))
	{
		std::cout << "Failed to initialize GLFW window!" << std::endl;
		return 0;
	}
	
	// Start game engine
	Engine::GameEngine gameEngine(2600);

	// Run application
	try
	{
		// Initialise game engine
		gameEngine.Initialise();

		// Game loop
		while(glfwWindowShouldClose(Window::GLFWApplication::ptrWindow) == false)
		{
			glfwPollEvents();
			Window::GLFWApplication::UpdateTime(1.0);
			Window::GLFWApplication::SetWindowTitle();
			gameEngine.Update();
			glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
		}

		// Terminate game engine
		gameEngine.Terminate();
	}
	catch (std::exception const& exception)
	{
		console.HandleException(exception);

		// Terminate game engine
		gameEngine.Terminate();
	}

	// Clean resources
	std::cout << "Clearing resources..." << std::endl;
	glfwDestroyWindow(Window::GLFWApplication::ptrWindow);
	glfwTerminate();
	std::cout << "Windows application terminated" << std::endl;;

	// End of program confirmation
	std::cout << "Press enter to close window..." << std::endl;
	std::cin.get();

	// Terminate console
	console.Terminate();

	return 0;
}
