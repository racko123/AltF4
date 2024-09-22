/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		glfw_application.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains the definitions for the GLFWApplication class for
			creating and managing a Windows application using GLFW.
\log		22/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "glfw_application.hpp"

//===================//
//  DEFINITIONS
//===================//

bool Window::GLFWApplication::Initialise(GLint width, GLint height, std::string windowTitle)
{
	width_ = width;
	height_ = height;
	windowTitle_ = windowTitle;

	if (!glfwInit()) {
		std::cout << "GLFW init has failed - abort program!!!" << std::endl;
		return false;
	}

	// In the case when a GLFW function fails, error callback is triggered
	glfwSetErrorCallback(ErrorCallback);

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
	ptrWindow_ = glfwCreateWindow(800, 600, "GAM", NULL, NULL);
	if (!ptrWindow_) {
		std::cerr << "GLFW unable to create OpenGL context - abort program\n";
		glfwTerminate();
		return false;
	}

	std::cout << "GLFW window created" << std::endl;

	// Make the target window the current context
	glfwMakeContextCurrent(ptrWindow_);

	// this is the default setting ...
	glfwSetInputMode(ptrWindow_, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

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

	return true;
}

void Window::GLFWApplication::ErrorCallback(int error, char const* desctiption)
{
	UNREFERENCED_PARAMETER(error);
	UNREFERENCED_PARAMETER(desctiption);
#ifdef _DEBUG
	std::cerr << "GLFW error: " << desctiption << std::endl;
#endif	
}

void Window::GLFWApplication::FrameBufferSizeCallback(GLFWwindow* window, int width, int height)
{
	UNREFERENCED_PARAMETER(window);
#ifdef _DEBUG
	std::cerr << "Window Resized" << std::endl;
#endif
	width_ = width;
	height_ = height;
}

void Window::GLFWApplication::UpdateTime(double fpsInterval)
{
	// Calculate delta time (time between previous frame and current frame)
	static double previousTime = glfwGetTime();
	double currentTime = glfwGetTime();
	deltaTime_ = currentTime - previousTime;
	previousTime = currentTime;

	// Gets the time at first frame
	static double lastFrameTime = glfwGetTime();

	// Counts number of frames / number of times game loops
	static int frameCount{ 0 };
	
	// Gets the time difference between the current frame and the first frame
	double elapsedTime = currentTime - lastFrameTime;
	
	++frameCount;

	// Update the application's FPS at least every 5 seconds.
	fpsInterval = (fpsInterval < 0.0) ? 0.0 : fpsInterval;
	fpsInterval = (fpsInterval > 5.0) ? 5.0 : fpsInterval;
	if (elapsedTime > fpsInterval)
	{
		fps_ = frameCount / elapsedTime;
		lastFrameTime = currentTime;
		frameCount = 0;
		std::cout << "FPS: " << fps_ << std::endl;
	}
}

const GLdouble Window::GLFWApplication::GetDeltaTime()
{
	return deltaTime_;
}
