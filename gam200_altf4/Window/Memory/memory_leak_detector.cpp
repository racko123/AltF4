/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		memory_leak_detector.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the memory leak detector to track and 
			report memory allocations that are not properly freed.
\log		11/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "memory_leak_detector.hpp"

//===================//
//  DEFINITIONS
//===================//

void Window::MemoryLeakDetector::enableMemoryLeakDetection(bool enableReportHook)
{
	if (enableReportHook == true)
	{
		_CrtSetReportHook([](int reportType, char* message, int* returnValue) -> int
			{
				UNREFERENCED_PARAMETER(returnValue);
				if (reportType == _CRT_WARN) std::cout << message;
				return 1;
			});
	}

	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	std::cout << "Memory leak detection enabled" << std::endl;	
}

void Window::MemoryLeakDetector::captureInitialMemoryState()
{
	_CrtMemCheckpoint(&initialMemoryState_);
	std::cout << "Initial memory state captured" << std::endl;
}

void Window::MemoryLeakDetector::captureCurrentMemoryState()
{
	_CrtMemCheckpoint(&currentMemoryState_);
	std::cout << "Final memory state captured" << std::endl;
}

void Window::MemoryLeakDetector::dumpMemoryLeaks()
{
	_CrtMemState memoryStateDifference{};
	
	if (_CrtMemDifference(&memoryStateDifference, &initialMemoryState_, &currentMemoryState_))
	{
		std::cerr << "Memory leaks detected!" << std::endl;
		std::cerr << "====================================" << std::endl;
		_CrtMemDumpStatistics(&memoryStateDifference);
		_CrtMemDumpAllObjectsSince(&memoryStateDifference);
		std::cerr << "====================================" << std::endl;
	}
	else
	{
		std::cout << "No memory leaks detected" << std::endl;
	}
}