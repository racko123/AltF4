#include "core_editor.hpp"

void Editor::GameEditor::SetScene(std::string scene)
{
	currentScene = scene;
}

void Editor::GameEditor::SetGameMode(GameMode targetMode)
{
	mode = targetMode;

	if (mode == GameMode::Standalone)
	{
		currentGameState = GameState::Playing;
	}
	else
	{
		currentGameState = GameState::Stopped;
	}
}

void Editor::GameEditor::DrawEditorGUI()
{
	ImGui::DockSpaceOverViewport();
	editorHelper.ShowAll();
	DrawGameView();
	DrawInspector();
	DrawAssetView();
	DrawConsole();
}

int Editor::GameEditor::Run()
{
	// Initialise console
	if (Window::Console::Initialise() == false)
	{
		Window::Console::GenerateErrorReport("Failed to initialise console!");
		return 0;
	}

	Window::Console::Log("Console Initialised");

	Window::Config configFile = Window::LoadConfig("Assets/config.json");
	SetScene(configFile.scene);

	if (configFile.success == true)
	{
		Window::Console::Log("Using window settings from Assets/config.json");
	}

	if (!Window::GLFWApplication::Initialise(configFile))
	{
		Window::Console::Log("Failed to initialize GLFW window!");
		return 0;
	}

	// Initialise ImGui
	imguiHelper = std::make_unique<Window::ImGuiHelper>();

	// Initialise game engine
	gameEngine = std::make_unique<Engine::GameEngine>();

	// Set FPS
	Window::GLFWApplication::SetFpsLimit(configFile.fps);
	double previousTime = glfwGetTime();
	double accumulatedTime = 0.0;

	// Setup viewport and framebuffer for game rendering
	glGenFramebuffers(1, &framebuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, Window::GLFWApplication::windowWidth, 
		Window::GLFWApplication::windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// Run application
	try
	{
		// Initialise game engine
		gameEngine->Initialise();
		gameEngine->LoadLevel(currentScene);

		// Initialise game editor
		imguiHelper->Initialise(Window::GLFWApplication::ptrWindow);

		// Game loop
		while (glfwWindowShouldClose(Window::GLFWApplication::ptrWindow) == false)
		{
			glfwPollEvents();

			if (mode == GameMode::Editor)
			{
				imguiHelper->UpdateStart();
				DrawEditorGUI();
			}

			double currentTime = glfwGetTime();
			double elapsedTime = currentTime - previousTime;
			previousTime = currentTime;
			accumulatedTime += elapsedTime;

			if (accumulatedTime >= Window::GLFWApplication::targetFrameTime)
			{
				if (mode == GameMode::Editor)
				{
					glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
				}

				if (currentGameState == GameState::Playing)
				{
					Window::GLFWApplication::UpdateTime();
					gameEngine->Update();
				}
				else if (currentGameState == GameState::Stopped)
				{
					glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
				}

				if (mode == GameMode::Editor)
				{
					glBindFramebuffer(GL_FRAMEBUFFER, 0);
				}
				else
				{
					glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				}
				
				accumulatedTime -= Window::GLFWApplication::targetFrameTime;
			}

			if (mode == GameMode::Editor)
			{
				imguiHelper->UpdateEnd();
				glfwSwapBuffers(Window::GLFWApplication::ptrWindow);
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			}
		}

		// Terminate game engine
		imguiHelper->Terminate();

		// Terminate game engine
		gameEngine->Terminate();
	}
	catch (std::exception const& exception)
	{
		Window::Console::HandleException(exception);

		// Terminate game engine
		gameEngine->Terminate();
	}

	// Clean resources
	Window::Console::Log("Clearing resources...");
	glfwDestroyWindow(Window::GLFWApplication::ptrWindow);
	glfwTerminate();
	Window::Console::Log("Windows application terminated");

	// Terminate console
	Window::Console::Terminate();

	// Reset pointers
	gameEngine.reset();
	imguiHelper.reset();

	return 0;
}