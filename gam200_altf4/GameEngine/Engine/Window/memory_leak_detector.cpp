/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		memory_leak_detector.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the memory leak detection system
			for the application. It is designed to track and report memory allocations
			that are not properly freed, helping to ensure that the application does not 
			leak memory during execution.
\log		07/09/24 - Created file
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

void Engine::MemoryLeakDetector::enableMemoryLeakDetection()
{
	_CrtSetReportHook([](int reportType, char* message, int* returnValue) -> int
		{
			UNREFERENCED_PARAMETER(returnValue);
			if (reportType == _CRT_WARN) std::cout << message;
			return 1;
		});
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	std::cout << "Memory leak detection enabled" << std::endl;
	_CrtMemCheckpoint(&initialMemoryState);
	std::cout << "Initial memory state captured" << std::endl;
}

void Engine::MemoryLeakDetector::dumpMemoryLeaks()
{
	_CrtMemState memoryStateDifference{}, finalMemoryState{};
	_CrtMemCheckpoint(&finalMemoryState);
	std::cout << "Final memory state captured" << std::endl;
	
	if (_CrtMemDifference(&memoryStateDifference, &initialMemoryState, &finalMemoryState))
	{
		std::cout << "Memory leaks detected!" << std::endl;
		std::cout << "====================================" << std::endl;
		_CrtMemDumpStatistics(&memoryStateDifference);
		_CrtMemDumpAllObjectsSince(&memoryStateDifference);
		std::cout << "====================================" << std::endl;
	}
	else
	{
		std::cout << "No memory leaks detected" << std::endl;
	}
}