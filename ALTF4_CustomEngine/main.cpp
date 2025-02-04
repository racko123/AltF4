/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		main.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains the entry point of the application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

#if _DEBUG
	// Pre-compiled headers for the core editor
	#include "Editor/core_editor.hpp"
#else
	// Pre-compiled headers for the core engine
	#include "Engine/core_engine.hpp"
#endif

//===================//
//  DEFINITIONS
//===================//

int main()
{
	// Enable memory leak detection
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	try
	{
		// Initialise console
		if (Window::Console::Initialise() == false)
		{
			Window::Console::GenerateErrorReport("Failed to initialise console!");
			return 0;
		}

		Window::Console::Log("Console Initialised");

		Window::Config configFile = Window::LoadConfig("Assets/config.json");
		// Window::GLFWApplication::mode = configFile.mode;

		if (configFile.success == true)
		{
			Window::Console::Log("Using window settings from Assets/config.json");
		}

		if (!Window::GLFWApplication::Initialise(configFile))
		{
			Window::Console::Log("Failed to initialize GLFW window!");
			return 0;
		}

		// Initialise game engine
		Engine::GameEngine gameEngine(configFile.maxObjects);

#if _DEBUG
		// Launch Editor
		Window::GLFWApplication::mode = Window::LaunchMode::Editor;

		// Initialise ImGui interface
		Window::ImGuiHelper imguiHelper;
		
		// Initialise game view buffer
		Editor::GameViewBuffer gameViewBuffer;
		gameViewBuffer.CreateGameViewBuffer();

		// Initialise game editor
		Editor::GameEditor gameEditor(gameViewBuffer, gameEngine, imguiHelper);
		gameEditor.InitialiseFileDropCallback();

		// Initialise imgui interface
		imguiHelper.Initialise(Window::GLFWApplication::ptrWindow);
#else
		// Launch Game
		Window::GLFWApplication::mode = Window::LaunchMode::Standalone;
#endif

		// Set FPS
		Window::GLFWApplication::SetFpsLimit(configFile.fps);
		Window::GLFWApplication::SetFixedDeltaTime(configFile.fixedDeltaTime);

		double previousTime = glfwGetTime();
		double accumulatedTime = 0.0;
		double accumulatedFixedTime = 0.0;

		// Initialise game engine
		gameEngine.Initialise();

		// Set and load scene
		gameEngine.GetSceneManager().SetScene(configFile.scene);
		gameEngine.GetSerialiseManager().LoadAllPrefabs();
		gameEngine.GetSceneManager().LoadScene();

#if _DEBUG
		gameEngine.GetSceneManager().SetGameState(Window::GLFWApplication::mode == 
			Window::LaunchMode::Standalone ?
			Engine::GameState::Ready : Engine::GameState::Stopped, false);
#else
		gameEngine.GetSceneManager().SetGameState(Engine::GameState::Ready);
		Window::GLFWApplication::SetFullscreen();
#endif

		// Game loop
		while (glfwWindowShouldClose(Window::GLFWApplication::ptrWindow) == false)
		{
			glfwPollEvents();

#if _DEBUG
			// Start of Editor GUI
			if (Window::GLFWApplication::mode == Window::LaunchMode::Editor)
			{
				imguiHelper.UpdateStart();
				gameEditor.DrawEditorGUI();
			}
#endif

			double currentTime = glfwGetTime();
			double elapsedTime = currentTime - previousTime;
			previousTime = currentTime;
			accumulatedTime += elapsedTime;

			if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Playing)
			{
				accumulatedFixedTime += elapsedTime;
			}

			if (accumulatedTime >= Window::GLFWApplication::targetFrameTime)
			{
#if _DEBUG
				// Game View Buffer to store the frame buffer created by Graphics System when
				// gameEngine.Update() is called
				if (Window::GLFWApplication::mode == Window::LaunchMode::Editor)
				{
					gameViewBuffer.GameViewBufferStart();
				}
#endif
				// Check if there is game state is transitioning to a stop due to QuitApplication called in game
				if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Stopping)
				{
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Stopped);
					gameEngine.GetScriptingManager().ClearAllData();

#if _DEBUG == false
					Window::GLFWApplication::Quit();
					continue;
#else
					// editor mode should be re-enabled by default
					Window::GLFWApplication::mode = Window::LaunchMode::Editor;
#endif
				}
				else if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Loading)
				{
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Stopped);
					gameEngine.GetSceneManager().LoadScene();
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Playing);
				}
				else if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Ready)
				{
					// reset glfw time
					Window::GLFWApplication::UpdateTime(1.0, true);
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Playing);
				}
				else if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Resume)
				{
					// set to play without triggering events
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Playing, false);
				}
				else if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Playing)
				{
					Window::GLFWApplication::fixedTimeSteps = 0;

					while (accumulatedFixedTime >= Window::GLFWApplication::fixedDeltaTime)
					{
						accumulatedFixedTime -= Window::GLFWApplication::fixedDeltaTime;
						++Window::GLFWApplication::fixedTimeSteps;
					}

					Window::GLFWApplication::UpdateTime();
					gameEngine.Update();
					gameEngine.DebugDraw();				
				}
				else
				{
					// For Scene View
					gameEngine.GetSystemManager().SendSystemMessage<Engine::CameraSystem>(Engine::SystemMessageIdentifier::Update);
					gameEngine.GetSystemManager().SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::Update);
					gameEngine.DebugDraw();
				}

#if _DEBUG
				// Game View Buffer will store the frame buffer instead
				// For Standalone, since the frame buffer is not stored in gameViewBuffer,
				// you can swap buffers immediately instead
				if (Window::GLFWApplication::mode == Window::LaunchMode::Editor)
				{
					gameViewBuffer.GameViewBufferEnd();
				}
				else
#endif
				{
					glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				}

				accumulatedTime -= Window::GLFWApplication::targetFrameTime;
			}
#if _DEBUG
			// End of Editor GUI
			if (Window::GLFWApplication::mode == Window::LaunchMode::Editor)
			{
				imguiHelper.UpdateEnd();
				glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			}
#else
			// polling to recognise if window is focused or not
			static bool focusedCache = Window::GLFWApplication::windowFocused;
			if (focusedCache != Window::GLFWApplication::windowFocused)
			{
				gameEngine.GetSceneManager().SetGameState(focusedCache ? Engine::GameState::Paused :
					Engine::GameState::Resume);
				focusedCache = Window::GLFWApplication::windowFocused;
			}
#endif
		}

#if _DEBUG
		// Terminate imgui interface
		imguiHelper.Terminate();
		gameViewBuffer.DeleteGameViewBuffer();
#endif
		// Terminate game engine
		gameEngine.Terminate();

		// Clean resources
		Window::Console::Log("Clearing resources...");
		glfwDestroyWindow(Window::GLFWApplication::ptrWindow);
		Window::GLFWApplication::ptrWindow = nullptr;
		glfwTerminate();
		Window::Console::Log("Windows application terminated");

		// Terminate console
		Window::Console::Terminate();
	}
	catch (std::exception const& exception)
	{
		Window::Console::HandleException(exception);
	}

	return 0;
}
