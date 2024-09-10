/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		memory_leak_detector.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the memory leak detection system
			for the application. It is designed to track and report memory allocations
			that are not properly freed, helping to ensure that the application does not
			leak memory during execution.
\log		07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __MEMORY_LEAK_DETECTOR__ 
#define __MEMORY_LEAK_DETECTOR__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	/**********************************************************************************/
	/*!
	\brief
		The MemoryLeakDetector encapsulates the logic for detecting and dumping memory
		leaks by tracking memory allocations using the CRT memory functions.
	*/
	/**********************************************************************************/
	class MemoryLeakDetector
	{
		public:
			/**********************************************************************************/
			/*!
			\brief
				Enables memory allocation tracking and sets up the program to automatically
				check for memory leaks at termination.
			*/
			/**********************************************************************************/
			void enableMemoryLeakDetection();

			/**********************************************************************************/
			/*!
			\brief
				Compares the current memory state to the initial state to determine if any
				memory leaks have occurred, and reports them to the console.
			*/
			/**********************************************************************************/
			void dumpMemoryLeaks();

		private:
			// Stores the memory state at the initial checkpoint to compare with later
			_CrtMemState initialMemoryState;
	};
}

#endif __MEMORY_LEAK_DETECTOR__