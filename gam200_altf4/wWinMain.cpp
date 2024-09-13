/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		wWinMain.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the entry point of the application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Pre-compiled headers for engine
#include "GameEngine/Engine/engine.hpp"

//===================//
//  DEFINITIONS
//===================//

int WINAPI wWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR lpCmdLine,
	_In_ int nShowCmd)
{
//	// Initialise console
//	Engine::Console::getInstance().init();
//
//	// Setup config file
//	Engine::WindowApplication::Config config;
//	if (!config.load(L"Assets/config.ini")) 
//	{
//		LOG("Using default configurations");
//	}
//
//	// Create window application
//	Engine::WindowApplication app;
//	if (app.init(hInstance, hPrevInstance, lpCmdLine, nShowCmd, config) == false)
//	{
//		return 0;
//	}
//	LOG("Windows application created successfully");
//
//	// Enable memory leak detection (DEBUG MODE only)
//#ifdef _DEBUG
//	Engine::MemoryLeakDetector memoryLeakDetector;
//	memoryLeakDetector.enableMemoryLeakDetection();
//#endif	

	// Initialize GLFW
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return -1;
	}

	// Create a windowed mode window and its OpenGL context
	GLFWwindow* ptr_window = glfwCreateWindow(800, 600, "GAM", NULL, NULL);
	if (!ptr_window) {
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	// Make the window's context current
	glfwMakeContextCurrent(ptr_window);

	// Set input mode
	glfwSetInputMode(ptr_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	// Part 2: Initialize entry points to OpenGL functions and extensions
	GLenum err = glewInit();
	if (GLEW_OK != err) {
		std::cerr << "Unable to initialize GLEW - error: "
			<< glewGetErrorString(err) << " abort program" << std::endl;
		return false;
	}
	if (GLEW_VERSION_4_5) {
		std::cout << "Using glew version: " << glewGetString(GLEW_VERSION) << std::endl;
		std::cout << "Driver supports OpenGL 4.5\n" << std::endl;
	}
	else {
		std::cerr << "Warning: The driver may lack full compatibility with OpenGL 4.5, potentially limiting access to advanced features." << std::endl;
	}

	while (!glfwWindowShouldClose(ptr_window)) {
		// Render here

		// Swap front and back buffers
		glfwSwapBuffers(ptr_window);

		// Poll for and process events
		glfwPollEvents();
	}

	glfwDestroyWindow(ptr_window);
	glfwTerminate();

	// Run application
	//try
	//{
	//	app.run();
	//}
	//catch (std::exception const& exception)
	//{
	//	HANDLE_EXCEPTION(exception);	
	//}

//	// Clean resources
//	LOG("Clearing resources");
//	app.terminate();
//	LOG("Windows application terminated");
//
//	// Dump memory leaks (DEBUG MODE only)
//#ifdef _DEBUG
//	memoryLeakDetector.dumpMemoryLeaks();
//#endif
//
//	// End of program confirmation
//	std::cout << "Press enter to close window" << std::endl;
//	std::cin.get();
//
//	// Terminate console
//	Engine::Console::getInstance().terminate();

	return 0;
}