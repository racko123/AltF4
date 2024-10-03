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

std::string Window::Config::GetTitle() const
{
	if (title.empty()) 
	{
		return std::string();
	}

	int size = WideCharToMultiByte(CP_UTF8, 0, title.c_str(), -1, nullptr, 0, nullptr, nullptr);
	std::string str(size, 0);
	
	// Convert to std::string
	WideCharToMultiByte(CP_UTF8, 0, title.c_str(), -1, &str[0], size, nullptr, nullptr);

	return str;
}

Window::Config Window::LoadConfig(std::wstring const& configFilePath)
{
	// Configs / buffers
	Config configFile;
	WCHAR buffer[256];
	DWORD bufferSize = sizeof(buffer) / sizeof(WCHAR);

	/*==================*/
	// WINDOWS SETTINGS //
	/*==================*/

	// Header name
	WCHAR windowSettingsHeader[]{ L"WindowSettings" };
	
	// Load window name
	GetPrivateProfileString(windowSettingsHeader, L"name", L"default", buffer,
		bufferSize, configFilePath.c_str());
	configFile.title = buffer;

	// Load window dimensions
	configFile.width = GetPrivateProfileInt(windowSettingsHeader, L"width", 800, configFilePath.c_str());
	configFile.height = GetPrivateProfileInt(windowSettingsHeader, L"height", 600, configFilePath.c_str());

	/*=================*/
	// ENGINE SETTINGS //
	/*=================*/

	// Header name
	WCHAR engineSettingsHeader[]{ L"EngineSettings" };

	// Load engine fps
	configFile.fps = GetPrivateProfileInt(engineSettingsHeader, L"fps", 60, configFilePath.c_str());

	// Load max objects memory allocation for engine
	configFile.maxObjects = GetPrivateProfileInt(engineSettingsHeader, L"maxObjects", 3000, configFilePath.c_str());


	// Check if configuration successfully loaded
	// True if values from file is loaded into config, False if default values are set instead.
	configFile.success = (configFile.title != L"default");

	return configFile;
}

bool Window::GLFWApplication::Initialise(Config windowsConfig)
{
	windowWidth = windowsConfig.width;
	windowHeight = windowsConfig.height;
	windowTitle = windowsConfig.GetTitle();

	// remove any null character from windowTitle
	if (!windowTitle.empty() && windowTitle.back() == '\0') {
		windowTitle.pop_back();
	}

	if (!glfwInit()) {
		std::cout << "GLFW init has failed" << std::endl;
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

	// Set GLFW window as not resizeable for now
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

	// Getting a pointer to the window created
	ptrWindow = glfwCreateWindow(windowWidth, windowHeight, windowTitle.c_str(), NULL, NULL);
	if (!ptrWindow) {
		std::cerr << "GLFW unable to create OpenGL context - abort program\n";
		glfwTerminate();
		return false;
	}

	// Sets window's aspect ratio (currently not in use)
	//glfwSetWindowAspectRatio(ptrWindow, windowWidth, windowHeight);

	std::cout << "GLFW window created" << std::endl;

	// Make the target window the current context
	glfwMakeContextCurrent(ptrWindow);

	// Updates width and height of window when resized
	glfwSetFramebufferSizeCallback(ptrWindow, FrameBufferSizeCallback);

	// this is the default setting ...
	glfwSetInputMode(ptrWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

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
		std::cout << "Driver supports OpenGL 4.5" << std::endl;
	}
	else {
		std::cerr << "Warning: The driver may lack full compatibility with OpenGL 4.5, potentially limiting access to advanced features." << std::endl;
	}

	return true;
}

void Window::GLFWApplication::UpdateTime(double fpsInterval)
{
	// Calculate delta time (time between previous frame and current frame)
	static double previousTime = glfwGetTime();
	double currentTime = glfwGetTime();
	deltaTime = currentTime - previousTime;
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
		fps = frameCount / elapsedTime;
		lastFrameTime = currentTime;
		frameCount = 0;
		//std::cout << "FPS: " << fps << std::endl;
	}
}

void Window::GLFWApplication::SetWindowTitle()
{
	std::stringstream ss;
	ss << windowTitle << " | FPS: " << std::fixed << std::setprecision(2) << fps;
	glfwSetWindowTitle(ptrWindow, ss.str().c_str());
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

	windowWidth = width;
	windowHeight = height;
}

void Window::GLFWApplication::SetFpsLimit(double fpsLimit)
{
	Window::GLFWApplication::targetFps = fpsLimit;
	Window::GLFWApplication::targetFrameTime = 1.0 / fpsLimit;
}