/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		pch.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the precompiled header for the project. It typically 
			contains includes for standard libraries. This file should be included in any
			file that may use any standard library such as <iostream> or other libraries
			listed below. This file also serves as a general overview and accounts for
			every standard library we will / may use. Do document accordingly.
			Note: Check /GameEngine/Core/Engine/engine.hpp for precompiled header for the 
			game engine which include game engine functionalities.
\log		07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PCH__ 
#define __PCH__

//===================//
//  WINDOWS
//===================//

// Provides Windows API definitions and functions
#include <windows.h>

// Provides debug macros and functions for runtime checks (e.g., _ASSERT, _CrtDumpMemoryLeaks)
#include <crtdbg.h>

//===================//
//  I/O STREAMS
//===================//

// Provides file stream classes (ifstream, ofstream, fstream) for reading from and writing 
// to files
#include <fstream>

// Provides input/output stream objects (cin, cout, cerr) for standard input and output 
// operations
#include <iostream>

// Provides string stream classes (istringstream, ostringstream, stringstream) for 
// input/output operations on strings
#include <sstream>

//===================//
//  DATA STRUCTURES
//===================//

// Provides the string class for manipulating sequences of characters 
#include <string>

// Provides the vector class for dynamic array operations, allowing for resizing and 
// element access
#include <vector>

// Provides the unordered_map class for storing key-value pairs for lookups
#include <unordered_map>

// Provides the bitset class for managing a fixed-size sequence of bits, useful for 
// bit manipulation and storage
#include <bitset>

//===================//
//	ALGORITHMS
//===================//

// Provides a collection of functions to perform various algorithms, such as sorting, 
// searching, and manipulating ranges
#include <algorithm>

// Provides function objects, adapters, and binders for creating functional 
// programming constructs
#include <functional>

// Provides facilities for random number generation, including engines, distributions, 
// and random number utilities.
#include <random>

//===================//
//	UTILITIES
//===================//

// Provides common mathematical functions and constants (e.g., sin, cos, sqrt)
#include <cmath>

// Provides the assert macro for runtime assertion checking, used for debugging purposes
#include <cassert>

// Provides the type_index class for type identification and comparison
#include <typeindex>

// Provides facilities for input/output manipulation, such as formatting output and 
// controlling stream states
#include <iomanip>

// Provides time-related utilities, including clocks, durations, and time points for 
// measuring time intervals
#include <chrono>

// Provides time-related utilties, including system time
#include <ctime>

//===================//
//	EXTENSIONS
//===================//

// Provides singleton template for ensuring that only one instance of a class exists 
// throughout the application lifetime
#include "Extensions/singleton.hpp"

// Provides a simple error handling utility to manage and convey error information 
// within the application
#include "Extensions/error_info.hpp"

// Provides a container that manages a fixed-size bitset, allowing for activation and 
// deactivation of elements based on their index.
#include "Extensions/pool.hpp"

#endif __PCH__