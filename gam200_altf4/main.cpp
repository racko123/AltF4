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
	if (!glfwInit()) {
		std::cout << "GLFW init has failed - abort program!!!" << std::endl;
		return false;
	}
	// Before asking GLFW to create an OpenGL context, we specify the minimum constraints
	// in that context:
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);
	glfwWindowHint(GLFW_RED_BITS, 8); glfwWindowHint(GLFW_GREEN_BITS, 8);
	glfwWindowHint(GLFW_BLUE_BITS, 8); glfwWindowHint(GLFW_ALPHA_BITS, 8);

	// Getting a pointer to the window created
	GLFWwindow* ptr_window = glfwCreateWindow(800, 600, "GAM", NULL, NULL);
	if (!ptr_window) {
		std::cerr << "GLFW unable to create OpenGL context - abort program\n";
		glfwTerminate();
		return false;
	}

	// Make the target window the current context
	glfwMakeContextCurrent(ptr_window);

	// this is the default setting ...
	glfwSetInputMode(ptr_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	// Part 2: Initialize entry points to OpenGL functions and extensions
	GLenum err = glewInit();
	if (GLEW_OK != err) {
		std::cerr << "Unable to initialize GLEW - error: "
			<< glewGetErrorString(err) << " abort program" << std::endl;
		return false;
	}
	// Check if this is the correct version used
	if (GLEW_VERSION_4_5) {
		std::cout << "Using glew version: " << glewGetString(GLEW_VERSION) << std::endl;
		std::cout << "Driver supports OpenGL 4.5\n" << std::endl;
	}
	else {
		std::cerr << "Warning: The driver may lack full compatibility with OpenGL 4.5, potentially limiting access to advanced features." << std::endl;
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
		while(glfwWindowShouldClose(ptr_window) == false)
		{
			glfwPollEvents();
			UpdateGameLoop();
			glfwSwapBuffers(ptr_window);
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
	glfwDestroyWindow(ptr_window);
	std::cout << "Windows application terminated" << std::endl;;

	// End of program confirmation
	std::cout << "Press enter to close window..." << std::endl;
	std::cin.get();

	// Terminate console
	console.Terminate();

	return 0;
}