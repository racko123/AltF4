/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		engine.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the precompiled header for the game engine. It contains
			includes for project-specific headers and commonly used scoped enums.
\log		07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ENGINE__ 
#define __ENGINE__

//===================//
//	HEADERS
//===================//

// Window Application
#include "Window/window_application.hpp"

// Memory Leak Detector
#include "Window/memory_leak_detector.hpp"

// Debug Console
#include "Window/console.hpp"

// Marco functions for calling OpenGL API
#include <GL/glew.h>

// OpenGL window managenebt, input Handling, OpenGL context management
#include <GLFW/glfw3.h>

// OpenGL maths library for Graphics
#include <glm/glm.hpp>

// Loading Textures
#include <stb_image.h>

#endif