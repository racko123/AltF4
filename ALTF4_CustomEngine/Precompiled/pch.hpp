/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		pch.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the precompiled header for the project. It contains commonly 
			used standard libraries and design patterns.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PCH__ 
#define __PCH__

//===================//
//  WINDOWS
//===================//

// Provides debug macros and functions for runtime check.
#include <crtdbg.h>

//===================//
//  GRAPHICS / OPENGL
//===================//

// Marco functions for calling OpenGL API
#include <GL/glew.h>

// OpenGL window managenebt, input Handling, OpenGL context management
#include <GLFW/glfw3.h>

// OpenGL maths library for Graphics
#include <glm/glm.hpp>

// OpenGL maths library helper functions for transformations
#include <glm/gtc/type_ptr.hpp>

// OpenGL maths library helper functions for matrices
#include <glm/gtc/matrix_transform.hpp>

//===================//
//  ImGui
//===================//

// Provides the ImGui library
#include <imgui.h>

// GLFW comptibility
#include <backends/imgui_impl_glfw.h>

// OpenGL compatibility
#include <backends/imgui_impl_opengl3.h>

// c++ library compatibility
#include <misc/cpp/imgui_stdlib.h>

//===================//
//  SCRIPTING
//===================//

// Provides the sol library for lua scripts
#include <sol/sol.hpp>

//===================//
//  ASSETS
//===================//

// Loading Textures
#include <stb_image.h>

//===================//
//  I/O STREAMS
//===================//

// Provides file stream classes for reading from and writing to files.
#include <fstream>

// Provides stream objects for standard input and output operations.
#include <iostream>

// Provides string stream classes input and output operations on strings.
#include <sstream>

// Provides utilites for performing operations on file systems.
#include <filesystem>

//===================//
//  I/O CONSOLE
//===================//

// Provides the class to create a console for debug logging
#include "../Window/Console/console.hpp"

//===================//
//  DATA STRUCTURES
//===================//

// Provides the array class for manipulating a fixed array.
#include <array>

// Provides the string class for manipulating an array of chars.
#include <string>

// Provides the vector class for dynamic array.
#include <vector>

// Provides the unordered map class for look ups, insertions and deletions for key value pairs.
#include <unordered_map>

// Provides map and multimap for look ups, insertions and deletions for key value pairs.
#include <map>

// Provides the stack class for last in first out container
#include <stack>

// Provides the queue class for first in first out container
#include <queue>

//===================//
//	ALGORITHMS
//===================//

// Provides a collection of functions for sorting, searching and manipulating ranges
#include <algorithm>

// Provides utilities to wrap functions
#include <functional>

// Provides utilities for random number generation
#include <random>

//===================//
//	UTILITIES
//===================//

// Provides assert macro for debugging
#include <cassert>

// Provides common mathematical functions
#include <cmath>

// Provides the type_index class for type identification and comparison
#include <typeindex>

// Provides utilities for formatting output
#include <iomanip>

// Provide time based utilities
#include <chrono>

// Provides json serialisation
#include "nlohmann/json.hpp"

//===================//
//	EXTENSIONS
//===================//

// Provides a class that extends std::exception to include additional error context.
#include "Extensions/error_info.hpp"

//===================//
//	DESIGN PATTERNS
//===================//

// Provides a template class to provide a defined number of elements that can be recycled 
// without constantly allocating memory.
#include "Patterns/pool.hpp"

//===================//
//	FMOD
//===================//

// Provides the FMOD Library.
#include <fmod.hpp>

//===================//
//  Freetype
//===================//

// Provides the Freetype Library
#include <ft2build.h>
#include FT_FREETYPE_H 

//===================//
//	MATH
//===================//

// Provides the vector 2d class.
#include "Math/vector2d.hpp"

// Provides a 3 by 3 matrix class
#include "Math/matrix3x3.hpp"

// Provides the color 4d class
#include "Math/color4d.hpp"

//===================//
//	OTHER DEFINES
//===================//

#define PI 3.141592653589f
#define UNREFERENCED_PARAMETER(x) (void)x

// Also represents the render order of the graphics manager
std::vector<std::string> const DEFAULT_RENDER_LAYERS
{
	"0:DefaultLayer",
	"1:Background",
	"2:Middleground",
	"3:Foreground",
	"4:BackInterface",
	"5:UserInterface",
	"6:FrontInterface",
	"7:Overlay",
	"8:Cursor"
};

#endif// __PCH__