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

void Editor::GameEditor::EditorGUI()
{
	editorHelper.ShowAll();

	ImGui::Begin("Scene Hierarchy", nullptr, ImGuiWindowFlags_MenuBar);

	static size_t selectedIdentifier = SIZE_MAX;

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Options"))
		{
			if (ImGui::MenuItem("Create New Game Object"))
			{
				gameEngine->gameObjectManager.CreateGameObject();
			}

			ImGui::EndMenu();
		}
	}

	ImGui::EndMenuBar();

	for (size_t identifier : gameEngine->gameObjectManager.GetAllActiveGameObjects())
	{
		std::string objectName = gameEngine->gameObjectManager.GetObjectName(identifier);
		std::string displayName = objectName + "##" + std::to_string(identifier);

		if (ImGui::Selectable(displayName.c_str()))
		{
			selectedIdentifier = identifier;
		}

		if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
		{
			ImGui::OpenPopup("Object Item Menu");
		}
	}

	if (ImGui::BeginPopup("Object Item Menu"))
	{
		if (ImGui::MenuItem("Delete"))
		{
			gameEngine->gameObjectManager.DestroyGameObject(selectedIdentifier);
		}

		ImGui::EndPopup();
	}

	ImGui::End();

	ImGui::Begin("Object Properties");

	bool validObjectFlag = false;

	for (size_t gameObject : gameEngine->gameObjectManager.GetAllActiveGameObjects())
	{
		if (gameObject == selectedIdentifier) validObjectFlag = true;
	}

	if (validObjectFlag == true)
	{
		// Position
		ImGui::Text("Name:");
		std::string objectName = gameEngine->gameObjectManager.GetObjectName(selectedIdentifier);
		if (ImGui::InputText("Name", &objectName))
		{
			gameEngine->gameObjectManager.RenameObject(selectedIdentifier, objectName);
		}

		ImGui::Separator();

		ImGui::Text("Components");

		std::vector<std::string> const& components = gameEngine->componentManager.GetComponentTypeNames();
		for (std::string const& component : components)
		{
			if (component == "DebugDrawComponent") continue;
			
			if (component == "TransformComponent")
			{
				if (gameEngine->gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier) == false)
				{
					if (ImGui::Button("Add Transform"))
					{
						gameEngine->gameObjectManager.AddComponent<Engine::TransformComponent>(selectedIdentifier);
					}

					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TransformComponent& transform = gameEngine->gameObjectManager.GetComponent<Engine::TransformComponent>(selectedIdentifier);

					// Position
					ImGui::Text("Position:");
					ImGui::InputFloat("##PositionX", &transform.position.x);
					ImGui::InputFloat("##PositionY", &transform.position.y);

					// Rotation
					ImGui::Text("Rotation:");
					ImGui::InputFloat("##Rotation", &transform.rotation);

					// Scale
					ImGui::Text("Scale:");
					ImGui::InputFloat("##ScaleX", &transform.scale.x);
					ImGui::InputFloat("##ScaleY", &transform.scale.y);

					// Tag
					ImGui::Text("Tag:");
					int tagInt = static_cast<int>(transform.tag);
					if (ImGui::InputInt("##Tag", &tagInt)) transform.tag = static_cast<size_t>(tagInt);

					// Remove Component
					if (ImGui::Button("Remove Transform"))
					{
						gameEngine->gameObjectManager.RemoveComponent<Engine::TransformComponent>(selectedIdentifier);
					}
				}
			}
			else if (component == "PhysicsComponent")
			{
				if (gameEngine->gameObjectManager.IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier) == false)
				{
					if (ImGui::Button("Add Physics"))
					{
						gameEngine->gameObjectManager.AddComponent<Engine::PhysicsComponent>(selectedIdentifier);
					}

					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::PhysicsComponent& physics = gameEngine->gameObjectManager.GetComponent<Engine::PhysicsComponent>(selectedIdentifier);

					// Position
					ImGui::Text("Friction Factor:");
					ImGui::InputFloat("##Friction Factor", &physics.frictionFactor);

					// Is Using External Forces
					ImGui::Text("Is Using External Forces:");
					ImGui::Checkbox("##Is Using External Forces", &physics.isUsingExternalForces);

					// Mass
					ImGui::Text("Mass:");
					ImGui::InputFloat("##Mass", &physics.mass);

					// Remove Component
					if (ImGui::Button("Remove Physics"))
					{
						gameEngine->gameObjectManager.RemoveComponent<Engine::PhysicsComponent>(selectedIdentifier);
					}
				}
			}
		}
	}

	ImGui::End();

	ImGui::SetWindowSize(ImVec2(static_cast<float>(Window::GLFWApplication::windowHeight),
		static_cast<float>(Window::GLFWApplication::windowWidth)), ImGuiCond_FirstUseEver);

	ImGui::Begin("Game View", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_MenuBar);

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Controls")) 
		{
			if (currentGameState == GameState::Stopped)
			{
				if (ImGui::MenuItem("Play"))
				{
					gameEngine->LoadLevel(currentScene);
					currentGameState = GameState::Playing;
				}
			}
			else
			{
				if (currentGameState == GameState::Paused)
				{
					if (ImGui::MenuItem("Resume"))
					{
						currentGameState = GameState::Playing;
					}
				}
				else if (currentGameState == GameState::Playing)
				{
					if (ImGui::MenuItem("Pause"))
					{
						currentGameState = GameState::Paused;
					}	
				}

				if (ImGui::MenuItem("Stop"))
				{
					currentGameState = GameState::Stopped;
				}
			}

			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Level"))
		{
			if (ImGui::MenuItem("Save Level"))
			{
				Engine::GameEngine* enginePtr = gameEngine.get();
				editorHelper.UseTextInput("Save As",
					[enginePtr](std::string const& fileName)
					{
						enginePtr->SaveLevel(fileName);
					});
			}

			if (ImGui::MenuItem("Load Level"))
			{
				Engine::GameEngine* enginePtr = gameEngine.get();
				editorHelper.UseFileFinder("Level", "Assets/Levels", ".json",
					[enginePtr](std::string const& fileName)
					{
						enginePtr->LoadLevel(fileName);
					});
			}

			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}


	ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(texture)), 
		ImVec2(800, 450), ImVec2(0, 1), ImVec2(1, 0));

	// Choose text based on the game state
	if (currentGameState == GameState::Paused)
	{
		ImGui::Text("Game Paused");
	}
	else if (currentGameState == GameState::Stopped)
	{
		ImGui::Text("Game Stopped");
	}

	ImGui::End();
}

int Editor::GameEditor::Run()
{
	// Initialise console
	console = std::make_unique<Window::Console>();

	if (console->Initialise() == false)
	{
		console->GenerateErrorReport("Failed to initialise console!");
		return 0;
	}

	std::cout << "Console Initialised" << std::endl;

	Window::Config configFile = Window::LoadConfig("Assets/config.json");
	SetScene(configFile.scene);

	if (configFile.success == true)
	{
		std::cout << "Using window settings from Assets/config.json" << std::endl;
	}

	if (!Window::GLFWApplication::Initialise(configFile))
	{
		std::cout << "Failed to initialize GLFW window!" << std::endl;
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

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) 
	{
		std::cout << "Framebuffer not complete!" << std::endl;
		return false;
	}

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
				EditorGUI();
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
		console->HandleException(exception);

		// Terminate game engine
		gameEngine->Terminate();
	}

	// Clean resources
	std::cout << "Clearing resources..." << std::endl;
	glfwDestroyWindow(Window::GLFWApplication::ptrWindow);
	glfwTerminate();
	std::cout << "Windows application terminated" << std::endl;

	// Terminate console
	console->Terminate();

	// Reset pointers
	gameEngine.reset();
	imguiHelper.reset();
	console.reset();
	return 0;
}