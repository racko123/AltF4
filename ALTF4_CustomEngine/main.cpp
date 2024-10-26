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

// Pre-compiled headers for the core editor
#include "Editor/core_editor.hpp"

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
		Window::LaunchMode mode = configFile.mode;

		if (configFile.success == true)
		{
			Window::Console::Log("Using window settings from Assets/config.json");
		}

		if (!Window::GLFWApplication::Initialise(configFile))
		{
			Window::Console::Log("Failed to initialize GLFW window!");
			return 0;
		}

		// Initialise ImGui interface
		Window::ImGuiHelper imguiHelper;

		// Initialise game engine
		Engine::GameEngine gameEngine(configFile.maxObjects);

		// Initialise game view buffer
		Editor::GameViewBuffer gameViewBuffer;
		gameViewBuffer.CreateGameViewBuffer();

		// Initialise game editor
		Editor::GameEditor gameEditor(gameViewBuffer, gameEngine, imguiHelper);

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
		Window::Console::Log("Loaded Level: " + configFile.scene);

		gameEngine.GetSceneManager().SetGameState(mode == Window::LaunchMode::Standalone ? 
			Engine::GameState::Ready : Engine::GameState::Stopped, false);

		// Initialise imgui interface
		imguiHelper.Initialise(Window::GLFWApplication::ptrWindow);

		// Game loop
		while (glfwWindowShouldClose(Window::GLFWApplication::ptrWindow) == false)
		{
			glfwPollEvents();

			// Start of Editor GUI
			if (mode == Window::LaunchMode::Editor)
			{
				imguiHelper.UpdateStart();
				gameEditor.DrawEditorGUI();
			}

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
				// Game View Buffer to store the frame buffer created by Graphics System when
				// gameEngine.Update() is called
				if (mode == Window::LaunchMode::Editor)
				{
					gameViewBuffer.GameViewBufferStart();
				}

				if (gameEngine.GetSceneManager().GetCurrentGameState() == Engine::GameState::Ready)
				{
					// reset glfw time
					Window::GLFWApplication::UpdateTime(1.0, true);
					gameEngine.GetSceneManager().SetGameState(Engine::GameState::Playing);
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
					gameEngine.GetSystemManager().SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::Update);
					gameEngine.DebugDraw();
				}

				// Game View Buffer will store the frame buffer instead
				// For Standalone, since the frame buffer is not stored in gameViewBuffer,
				// you can swap buffers immediately instead
				if (mode == Window::LaunchMode::Editor)
				{
					gameViewBuffer.GameViewBufferEnd();
				}
				else
				{
					glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				}

				accumulatedTime -= Window::GLFWApplication::targetFrameTime;
			}

			// End of Editor GUI
			if (mode == Window::LaunchMode::Editor)
			{
				imguiHelper.UpdateEnd();
				glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			}
		}

		// Terminate imgui interface
		imguiHelper.Terminate();

		// Terminate game engine
		// Handled by destructor for proper cleanup after an exception
		// gameEngine.Terminate();

		// Clean resources
		Window::Console::Log("Clearing resources...");
		gameViewBuffer.DeleteGameViewBuffer();
		glfwDestroyWindow(Window::GLFWApplication::ptrWindow);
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
