/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		memory_leak_detector.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the memory leak detector to track and 
			report memory allocations that are not properly freed.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __MEMORY_LEAK_DETECTOR__ 
#define __MEMORY_LEAK_DETECTOR__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Window
{
	// The MemoryLeakDetector encapsulates the logic for detecting and dumping memory
	// leaks by tracking memory allocations using the CRT memory functions.
	class MemoryLeakDetector
	{
		public:
			// Enables memory allocation tracking and sets up the program to automatically
			// check for memory leaks at termination. Set report hook to true to redirect memory leak
			// dumps to console, default is false.
			void EnableMemoryLeakDetection(bool enableReportHook = false);

			// Captures the initial memory state as the point for comparison.
			void CaptureInitialMemoryState();

			// Captures the current memory state.
			void CaptureCurrentMemoryState();

			// Compares the current memory state to the initial state to determine if any
			// memory leaks have occurred, and reports them to the console.
			void DumpMemoryLeaks();

		private:
			// Stores the initial memory state as the point for comparison.
			_CrtMemState initialMemoryState_;

			// Stores the current memory state.
			_CrtMemState currentMemoryState_;
	};
}

#endif __MEMORY_LEAK_DETECTOR__