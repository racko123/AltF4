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

Window::Config Window::LoadConfig(std::string const& configFilePath)
{
	// Configs
	std::string fileName = configFilePath;
	std::ifstream file(fileName);

	if (!file.is_open())
	{
		THROW_ERROR("Unable to open Input File: " + configFilePath);
	}

	nlohmann::ordered_json jsonArray;

	file >> jsonArray;
	file.close();

	Config configFile;

	/*==================*/
	// WINDOWS SETTINGS //
	/*==================*/

	if (jsonArray.contains("WindowSettings"))
	{
		nlohmann::ordered_json& jsonWindowSettings = jsonArray["WindowSettings"];

		// Load window name
		configFile.title = jsonWindowSettings.contains("name") ? jsonWindowSettings["name"].get<std::string>() : "default";
		configFile.width = jsonWindowSettings.contains("width") ? jsonWindowSettings["width"].get<int>() : Window::GLFWApplication::windowDefaultWidth;
		configFile.height = jsonWindowSettings.contains("height") ? jsonWindowSettings["height"].get<int>() : Window::GLFWApplication::windowDefaultHeight;
	}

	/*=================*/
	// ENGINE SETTINGS //
	/*=================*/

	if (jsonArray.contains("EngineSettings"))
	{
		nlohmann::ordered_json& jsonEngineSettings = jsonArray["EngineSettings"];

		// Load launch mode
		//bool launchAsEditor = jsonEngineSettings.contains("launch_as_editor") ? jsonEngineSettings["launch_as_editor"].get<bool>() : true;
		//configFile.mode = (launchAsEditor) ? LaunchMode::Editor : LaunchMode::Standalone;
		
		// Load engine fps
		configFile.fps = jsonEngineSettings.contains("fps") ? jsonEngineSettings["fps"].get<int>() : 60;

		// Load max objects memory allocation for engine
		configFile.maxObjects = jsonEngineSettings.contains("maxObjects") ? jsonEngineSettings["maxObjects"].get<int>() : 3000;

		// Load scene name
		configFile.scene = jsonEngineSettings.contains("scene") ? jsonEngineSettings["scene"].get<std::string>() : "DefaultLevel";

		// Load fixed delta time
		configFile.fixedDeltaTime = jsonEngineSettings.contains("fixedDeltaTime") ? jsonEngineSettings["fixedDeltaTime"].get<float>() : 0.02f;
	}

	// Check if configuration successfully loaded
	// True if values from file is loaded into config, False if default values are set instead.
	configFile.success = (configFile.title != "default");

	return configFile;
}

bool Window::GLFWApplication::Initialise(Config windowsConfig)
{
	windowWidth = windowsConfig.width;
	windowHeight = windowsConfig.height;

	// for windowed mode resizing
	windowedModeWindowWidth = windowsConfig.width;
	windowedModeWindowHeight = windowsConfig.height;

	windowAspectRatio = static_cast<GLdouble>(windowWidth) / windowHeight;
	windowScale = windowWidth / windowDefaultWidth;
	windowTitle = windowsConfig.title;

	// remove any null character from windowTitle
	if (!windowTitle.empty() && windowTitle.back() == '\0') {
		windowTitle.pop_back();
	}

	if (!glfwInit()) 
	{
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
	
#if _DEBUG // editor is resizable for ease of use
	// Set GLFW window as resizable
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
#else // game is not resizable and fixed based on config
	// Set GLFW window as unresizable
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
#endif

	// Getting a pointer to the window created
	ptrWindow = glfwCreateWindow(windowWidth, windowHeight, windowTitle.c_str(), NULL, NULL);
	if (!ptrWindow) {
		std::cerr << "GLFW unable to create OpenGL context - abort program\n";
		glfwTerminate();
		return false;
	}
	
	// Fixed aspect ratio
	//glfwSetWindowAspectRatio(ptrWindow, 16, 9);

	// Sets window's aspect ratio (currently not in use)
	//glfwSetWindowAspectRatio(ptrWindow, windowWidth, windowHeight);
	
	std::cout << "GLFW window created" << std::endl;
	
	// Make the target window the current context
	glfwMakeContextCurrent(ptrWindow);
	
	// Move to GameEditor
	// Drop callback for when a file is dragged into the window
	// glfwSetDropCallback(ptrWindow, DropCallback);

	// Set Callback for focused
	glfwSetWindowFocusCallback(ptrWindow, FocusCallback);

	// Default params
	GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
	GLFWvidmode const* vidMode = glfwGetVideoMode(primaryMonitor);
	monitorWidth = vidMode->width;
	monitorHeight = vidMode->height;

	windowFocused = true;
	isFullscreen = false;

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

void Window::GLFWApplication::UpdateTime(double fpsInterval, bool reset)
{
	// Calculate delta time (time between previous frame and current frame)
	static double previousTime = glfwGetTime();
	// to prevent a huge time step due to paused game state
	if (reset) previousTime = glfwGetTime(); 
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

void Window::GLFWApplication::DropCallback(GLFWwindow* window, int count, const char** paths)
{
	UNREFERENCED_PARAMETER(window);

	for (int x = 0; x < count; ++x) 
	{
		std::string filePath(paths[x]);
		std::cout << "Dropped file: " << filePath << std::endl;
	}
}

void Window::GLFWApplication::ErrorCallback(int error, char const* desctiption)
{
	(void)(error);
	(void)(desctiption);

#ifdef _DEBUG
	std::cerr << "GLFW error: " << desctiption << std::endl;
#endif	
}

void Window::GLFWApplication::FrameBufferSizeCallback(GLFWwindow* window, int width, int height)
{
	// Unreferenced Parameter
	(void)(window);

#ifdef _DEBUG
	std::cerr << "Window Resized" << std::endl;
#endif

	Window::GLFWApplication::windowWidth = width;
	Window::GLFWApplication::windowHeight = height;
	windowAspectRatio = static_cast<GLdouble>(windowWidth) / windowHeight;
	glViewport(0, 0, Window::GLFWApplication::windowWidth, Window::GLFWApplication::windowHeight);
}

void Window::GLFWApplication::ForceMinimise()
{
	glfwIconifyWindow(ptrWindow);
	windowFocused = false;
}

void Window::GLFWApplication::FocusCallback(GLFWwindow* window, int focused)
{
	UNREFERENCED_PARAMETER(window);

	windowFocused = static_cast<bool>(focused);

#ifdef _DEBUG
	if (focused) 
	{
		// Window gained focus
		std::cerr << "Window is Focused" << std::endl;
	}
	else 
	{
		// Window lost focus
		std::cerr << "Window is Unfocused" << std::endl;
	}
#endif
}

void Window::GLFWApplication::SetFpsLimit(double fpsLimit)
{
	Window::GLFWApplication::targetFps = fpsLimit;
	Window::GLFWApplication::targetFrameTime = 1.0 / fpsLimit;
}

void Window::GLFWApplication::SetFixedDeltaTime(double fixedDt)
{
	Window::GLFWApplication::fixedDeltaTime = fixedDt;
	Window::GLFWApplication::fixedTimeSteps = 0;
}

void Window::GLFWApplication::SetWindowSize(int width, int height)
{
	glfwSetWindowSize(Window::GLFWApplication::ptrWindow, width, height);
	windowWidth = width;
	windowHeight = height;
	windowAspectRatio = static_cast<GLdouble>(windowWidth) / windowHeight;
	windowScale = static_cast<GLdouble>(windowWidth) / windowDefaultWidth;
}

void Window::GLFWApplication::SetFullscreen()
{
	isFullscreen = true;
	GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
	GLFWvidmode const* vidMode = glfwGetVideoMode(primaryMonitor);
	
	//glfwSetWindowMonitor(Window::GLFWApplication::ptrWindow, primaryMonitor, 0, 0,
	//	vidMode->width, vidMode->width / static_cast<float>(windowDefaultAspectRatio), vidMode->refreshRate);

	glfwSetWindowMonitor(Window::GLFWApplication::ptrWindow, primaryMonitor, 0, 0,
		windowDefaultWidth, windowDefaultHeight, vidMode->refreshRate);
}

void Window::GLFWApplication::SetWindowed()
{
	isFullscreen = false;
	//GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
	//GLFWvidmode const* vidMode = glfwGetVideoMode(primaryMonitor);

	int left, top, right, bottom;
	glfwGetWindowFrameSize(Window::GLFWApplication::ptrWindow, &left, &top, &right, &bottom);

	int centeredX = (monitorWidth - Window::GLFWApplication::windowedModeWindowWidth) / 2 - left;
	int centeredY = (monitorHeight - Window::GLFWApplication::windowedModeWindowHeight) / 2 - top;

	// set window to the center of the monitor
	glfwSetWindowMonitor(Window::GLFWApplication::ptrWindow, nullptr,
		centeredX, centeredY,
		Window::GLFWApplication::windowedModeWindowWidth,
		Window::GLFWApplication::windowedModeWindowHeight,
		GLFW_DONT_CARE);
}

void Window::GLFWApplication::SetCursorVisible(bool active)
{
	if (active == true)
	{ 
		glfwSetInputMode(Window::GLFWApplication::ptrWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	}
	else
	{
		glfwSetInputMode(Window::GLFWApplication::ptrWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
	}
}

void Window::GLFWApplication::Quit()
{
	glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow, true);
}