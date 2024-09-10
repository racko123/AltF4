/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		wWinMain.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the entry point of the application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Pre-compiled headers for engine
#include "GameEngine/Engine/engine.hpp"

// Default game state
#include "GameState/default_game_state.hpp"

//===================//
//  DEFINITIONS
//===================//

int WINAPI wWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR lpCmdLine,
	_In_ int nShowCmd)
{
	// Initialise console
	Engine::Console::getInstance().init();

	// Setup config file
	Engine::WindowApplication::Config config;
	if (!config.load(L"Assets/config.ini")) 
	{
		LOG("Using default configurations");
	}

	// Create window application
	Engine::WindowApplication app;
	if (app.init(hInstance, hPrevInstance, lpCmdLine, nShowCmd, config) == false)
	{
		return 0;
	}
	LOG("Windows application created successfully");

	// Enable memory leak detection (DEBUG MODE only)
#ifdef _DEBUG
	Engine::MemoryLeakDetector memoryLeakDetector;
	memoryLeakDetector.enableMemoryLeakDetection();
#endif	

	// Run application
	try
	{
		DefaultGameState::load();
		DefaultGameState::initialise();

		// Windows Loop
		// Unlimited frame rate
		while (app.run() == true)
		{
			app.frameStart();
			DefaultGameState::update();
			DefaultGameState::draw();
			app.frameEnd();
		}

		DefaultGameState::free();
		DefaultGameState::unload();
	}
	catch (std::exception const& exception)
	{
		HANDLE_EXCEPTION(exception);
	}

	// Clean resources
	LOG("Clearing resources");
	app.terminate();
	LOG("Windows application terminated");

	// Dump memory leaks (DEBUG MODE only)
#ifdef _DEBUG
	memoryLeakDetector.dumpMemoryLeaks();
#endif

	// End of program confirmation
	std::cout << "Press enter to close window" << std::endl;
	std::cin.get();

	// Terminate console
	Engine::Console::getInstance().terminate();

	return 0;
}