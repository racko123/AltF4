/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_editor.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)					| 95%
\co-author  Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)		| 5%
\brief		This file contains defintions of core editor for the custom engine.
\log		11/10/24 - Create file
			15/11/24 - Add quality of life updates
			21/11/24 - Integrate undo system
			17/01/25 - Layering system improvements
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Main Header
#include "core_editor.hpp"

//===================//
//	DEFINTIONS
//===================//

void Editor::GameEditor::DrawEditorGUI()
{
	if (ImGui::BeginMainMenuBar())
	{
		// Game State Controls
		if (ImGui::BeginMenu("Controls"))
		{
			// Depending on the current game state, Play, Resume, Pause and Stop options become available
			if (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Stopped)
			{
				if (ImGui::MenuItem("Play"))
				{
					gameEngine_.GetSceneManager().LoadScene();

					if (gameEngine_.GetScriptingManager().LoadLuaScripts() == true)
					{
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Ready);
						changeHistory_.ClearLogs();
						ImGui::SetWindowFocus("Game View");
					}
					else
					{
						Window::Console::Log("Game will not execute if Lua scripts cannot be compiled.");
					}
				}

				if (ImGui::MenuItem("Play Maximised"))
				{
					gameEngine_.GetSceneManager().LoadScene();

					if (gameEngine_.GetScriptingManager().LoadLuaScripts() == true)
					{
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Ready);
						changeHistory_.ClearLogs();
						ImGui::SetWindowFocus("Game View"); 
						Window::GLFWApplication::mode = Window::LaunchMode::Standalone;
					}
					else
					{
						Window::Console::Log("Game will not execute if Lua scripts cannot be compiled.");
					}
				}	
			}
			else
			{
				if (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Paused)
				{
					if (ImGui::MenuItem("Resume"))
					{
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Resume);
					}
				}
				else if (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Playing)
				{
					if (ImGui::MenuItem("Pause"))
					{
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Paused);
					}
				}

				if (ImGui::MenuItem("Maximise"))
				{
					Window::GLFWApplication::mode = Window::LaunchMode::Standalone;
				}

				if (ImGui::MenuItem("Stop"))
				{
					gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Stopped);
					gameEngine_.GetScriptingManager().ClearAllData();
					ImGui::SetWindowFocus("Scene View");
				}
			}

			ImGui::EndMenu();
		}

		// Debug Controls
		if (ImGui::BeginMenu("Debug"))
		{
			//if (ImGui::MenuItem("Draw Transform"))
			//{
			//	gameEngine_.SetDebugMode(Engine::DebugMode::Transform);
			//	Window::Console::Log("Debug Mode: Transform");
			//}

			if (ImGui::MenuItem("Draw Collision"))
			{
				gameEngine_.SetDebugMode(Engine::DebugMode::Collision);
				Window::Console::Log("Debug Mode: Collision");
			}

			if (ImGui::MenuItem("Draw Physics"))
			{
				gameEngine_.SetDebugMode(Engine::DebugMode::Physics);
				Window::Console::Log("Debug Mode: Physics");
			}

			//if (ImGui::MenuItem("Draw Logic"))
			//{
			//	gameEngine_.SetDebugMode(Engine::DebugMode::Logic);
			//	Window::Console::Log("Debug Mode: Logic");
			//}

			if (ImGui::MenuItem("Enable All"))
			{
				gameEngine_.SetDebugMode(Engine::DebugMode::Enabled);
				Window::Console::Log("Debug Mode: Enabled");
			}

			if (ImGui::MenuItem("Disable"))
			{
				gameEngine_.SetDebugMode(Engine::DebugMode::Disabled);
				Window::Console::Log("Debug Mode: Disabled");
			}

			ImGui::EndMenu();
		}

		// Change Gizmo for the selection
		if (ImGui::BeginMenu("Gizmo"))
		{
			if (ImGui::MenuItem("Translate"))
			{
				currentGizmoSelected_ = GizmoType::Translation;
			}

			if (ImGui::MenuItem("Rotate"))
			{
				currentGizmoSelected_ = GizmoType::Rotation;
			}

			if (ImGui::MenuItem("Scale"))
			{
				currentGizmoSelected_ = GizmoType::Scaling;
			}
			ImGui::EndMenu();
		}

		// Change Snapping for gizmos
		if (ImGui::BeginMenu("Snapping"))
		{
			if (ImGui::MenuItem("Freeform"))
			{
				currentGridSnapValue_ = 0;
			}

			int gridSnapValue = 4;
			for (int x{}; x < 6; ++x)
			{
				gridSnapValue *= 2;
				if (ImGui::MenuItem(("Pixel Size: " + std::to_string(gridSnapValue)).c_str()))
				{
					currentGridSnapValue_ = gridSnapValue;
				}
			}
			ImGui::EndMenu();
		}
	}
	ImGui::EndMainMenuBar();

	ImGui::DockSpaceOverViewport();
	DrawAssetView();
	DrawSceneHierachy();
	DrawLayerEditor();
	DrawPrefabList();
	DrawConsole();
	DrawDiagonostic();
	if ((gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Stopped))
	{
		DrawSceneView();
	}
	else
	{
		DrawGameView();
	}
	DrawInspector();

	errorPopUp_.DrawErrorPopUp();
	fileFinder_.DrawFileFinder();

	// Save button
	if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_S))
	{
		gameEngine_.GetSceneManager().SaveScene();
	}

	// Undo button
	if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_Z))
	{
		changeHistory_.UndoChange();
	}

	// Duplicate button
	if (selectedIdentifier_ > 0 && ImGui::IsKeyDown(ImGuiKey::ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_D))
	{
		size_t gameObject = gameEngine_.GetGameObjectManager().CreateClone(selectedIdentifier_);
		for (auto& layer : gameEngine_.GetGameObjectManager().GetLayersFromGameObject(selectedIdentifier_))
		{
			gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layer);
		}
		changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::CreateGameObject);
		selectedIdentifier_ = gameObject;
		ImGui::CloseCurrentPopup();
	}

	// Redo button
	//if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_Y))
	//{
	//	changeHistory_.RedoChange();
	//}
}

void Editor::GameEditor::InitialiseFileDropCallback()
{
	glfwSetWindowUserPointer(Window::GLFWApplication::ptrWindow, this);
	glfwSetDropCallback(Window::GLFWApplication::ptrWindow, FileDropCallback);
}

void Editor::GameEditor::FileDropCallback(GLFWwindow* window, int count, const char** paths)
{
	auto* editorInstance = static_cast<GameEditor*>(glfwGetWindowUserPointer(window));

	try
	{
		for (int x = 0; x < count; ++x)
		{
			std::filesystem::path filePath(paths[x]);
			Window::Console::Log("Dropped file: " + filePath.string());

			if (filePath.extension() == ".png" ||
				filePath.extension() == ".jpg")
			{
				std::filesystem::path destinationPath =
					editorInstance->gameEngine_.GetAssetManager().GetTextureFileDirectory() +
					std::filesystem::path(filePath).filename().string();

				std::filesystem::copy(filePath, destinationPath, std::filesystem::copy_options::overwrite_existing);

				// ensure texture is loaded into graphics
				std::string textureName{ filePath.stem().string() }; // TBD
				editorInstance->gameEngine_.GetAssetManager().LoadTextureFile(destinationPath.string());
				editorInstance->gameEngine_.GetGraphicsManager().InitialiseTextureModel(textureName,
					editorInstance->gameEngine_.GetAssetManager().GetTexture(textureName));
			}
			else if (filePath.extension() == ".mp3" ||
				filePath.extension() == ".wav")
			{
				std::filesystem::path destinationPath =
					editorInstance->gameEngine_.GetAssetManager().GetSoundFileDirectory() +
					std::filesystem::path(filePath).filename().string();
				std::filesystem::copy(filePath, destinationPath, std::filesystem::copy_options::overwrite_existing);

				// load audio into asset manager
				editorInstance->gameEngine_.GetAssetManager().LoadAudioFile(editorInstance->gameEngine_.GetAudioManager(),
					destinationPath.string());
			}
			else
			{
				editorInstance->errorPopUp_.ShowErrorPopUp(ErrorType::InvalidFileFormat,
					filePath.string() + " does not have a supported file extension.");
				Window::Console::Log("Invalid or unsupported file extension. Files supported are mp3, wav, png, jpg.");
			}
		}
	}
	catch (std::exception const& except)
	{
		Window::Console::Log(except.what());
	}
}

void Editor::GameEditor::DisplayDirectoryTree(std::filesystem::path const& directory, std::string const& fileExtensions, 
	std::filesystem::path& selectedFilePath, std::string& fileContent)
{
	for (auto const& entry : std::filesystem::directory_iterator(directory))
	{
		if (entry.is_directory())
		{
			// Create a collapsible tree node for directories
			if (ImGui::TreeNode(entry.path().filename().string().c_str()))
			{
				// Recursively display subdirectories
				DisplayDirectoryTree(entry.path(), fileExtensions, selectedFilePath, fileContent);
				ImGui::TreePop();
			}
		}
		else if (entry.is_regular_file() && fileExtensions.find(entry.path().extension().string()) != std::string::npos)
		{
			// Display files as selectable items
			if (ImGui::Selectable(entry.path().filename().string().c_str(), selectedFilePath == entry.path()))
			{
				selectedFilePath = entry.path();

				std::ifstream file(selectedFilePath);
				if (file.is_open())
				{
					fileContent.assign((std::istreambuf_iterator<char>(file)),
						std::istreambuf_iterator<char>());
					file.close();
				}
			}
		}
	}
}

void Editor::GameEditor::DrawAssetView()
{
	// Static variable for Asset View
	// Local to this function
	static std::filesystem::path selectedFilePath;
	static std::string fileContent;

	// Start of GUI
	ImGui::Begin("Asset View", nullptr, CustomWindowFlags_MenuBar);

	// Menu Bar
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Options"))
		{
			if (ImGui::MenuItem("Reload Lua Scripts"))
			{
				gameEngine_.GetScriptingManager().LoadLuaScripts();
			}

			if (ImGui::MenuItem("Reload Audio"))
			{
				gameEngine_.GetAssetManager().LoadAudioFiles(gameEngine_.GetAudioManager());
			}

			if (ImGui::MenuItem("Reload Textures"))
			{

				gameEngine_.GetGraphicsManager().ClearModels();
				gameEngine_.GetAnimationManager().Clear();
				gameEngine_.GetAssetManager().LoadTextureFiles();

				// Setup graphics
				for (auto const& [textureName, textureData] : gameEngine_.GetAssetManager().GetAllTextures())
				{
					gameEngine_.GetGraphicsManager().InitialiseTextureModel(textureName, textureData.index);
				}
				gameEngine_.GetGraphicsManager().InitialiseColorModel();

				//for (auto const& [textureName, textureData] : gameEngine_.GetAssetManager().GetAllTextures())
				//{
				//	auto it = gameEngine_.GetGraphicsManager().models_.find(textureName);
				//	if (it != gameEngine_.GetGraphicsManager().models_.end())
				//	{
				//		Window::Console::Log("Replaced Previous Texture: " + textureName);
				//	}
				//
				//	gameEngine_.GetGraphicsManager().InitialiseTextureModel(textureName, textureData.index);
				//}

				gameEngine_.GetAnimationManager().LoadAnimation();
			}

			if (ImGui::MenuItem("Reload Prefabs"))
			{
				gameEngine_.GetSerialiseManager().ReloadAllPrefabs();
			}

			ImGui::EndMenu();
		}
	}
	ImGui::EndMenuBar();

	// Split the window into two columns
	ImGui::Columns(2, nullptr, true);

	// Asset List
	ImGui::BeginChild("Asset List", ImVec2(0, 0), true);

	// Main Code with Tabs
	if (ImGui::BeginTabBar("Asset Categories"))
	{
		// Textures Tab
		if (ImGui::BeginTabItem("Textures"))
		{
			DisplayDirectoryTree(gameEngine_.GetAssetManager().GetTextureFileDirectory(), ".png.jpg", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		// Music Tab
		if (ImGui::BeginTabItem("Music"))
		{
			DisplayDirectoryTree(gameEngine_.GetAssetManager().GetMusicFileDirectory(), ".mp3.wav", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		// Sound Tab
		if (ImGui::BeginTabItem("Sound"))
		{
			DisplayDirectoryTree(gameEngine_.GetAssetManager().GetSoundFileDirectory(), ".mp3.wav", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		// Shaders Tab
		if (ImGui::BeginTabItem("Shaders"))
		{
			DisplayDirectoryTree(gameEngine_.GetAssetManager().GetShaderFileDirectory(), ".vert.frag", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		// Scripts Tab
		if (ImGui::BeginTabItem("Scripts"))
		{
			DisplayDirectoryTree("Assets/Scripts/", ".lua", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		// Json File Tab
		if (ImGui::BeginTabItem("Json"))
		{
			DisplayDirectoryTree("Assets/Prefabs/", ".json", selectedFilePath, fileContent);
			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
	}
	ImGui::EndChild();

	// Set next GUI to right side of the asset view
	ImGui::Columns(1);
	ImGui::SameLine();

	// Preview
	ImGui::BeginChild("Preview", ImVec2(0, 0), true);
	if (selectedFilePath.empty() == false && std::filesystem::exists(selectedFilePath))
	{
		ImGui::Text("Preview of: %s", selectedFilePath.filename().string().c_str());
		std::string fileName = selectedFilePath.stem().string();

		std::uintmax_t fileSize = std::filesystem::file_size(selectedFilePath);
		ImGui::Text("File Size: %lld bytes", static_cast<long long>(fileSize));

		// Allow editing of file content
		if (selectedFilePath.extension() == ".json" ||
			selectedFilePath.extension() == ".lua" ||
			selectedFilePath.extension() == ".txt" ||
			selectedFilePath.extension() == ".vert" ||
			selectedFilePath.extension() == ".frag")
		{
			ImGui::InputTextMultiline("##TextEditor", &fileContent,
				ImVec2(-FLT_MIN, -50), // 50 is the buffer for the button height
				ImGuiInputTextFlags_AllowTabInput);

			if (ImGui::Button("Save Changes"))
			{
				std::ofstream jsonFile(selectedFilePath);

				if (jsonFile.is_open())
				{
					jsonFile << fileContent;
					jsonFile.close();
					Window::Console::Log("Saved changes to " + selectedFilePath.string());
				}
			}

			ImGui::SameLine();
			if (ImGui::Button("Open In Visual Studio Code"))
			{
				std::ostringstream oss;
				oss << "code " << selectedFilePath.string();
				std::system(oss.str().c_str());
			}
		}
		else if (selectedFilePath.extension() == ".png" || selectedFilePath.extension() == ".jpg")
		{
			ImGui::Text("Image Preview:");

			if (gameEngine_.GetAssetManager().HasTexture(fileName))
			{
				GLuint textureHandle = gameEngine_.GetAssetManager().GetTexture(fileName);
				if (textureHandle > 0)
				{
					Vector2D imageSizeVec2 = gameEngine_.GetAssetManager().GetTextureSize(fileName);

					ImVec2 availableSpace = ImGui::GetContentRegionAvail();
					float maxWidth = availableSpace.x;
					float maxHeight = availableSpace.y - 50; // buffer

					ImVec2 imageSize = ImVec2(imageSizeVec2.x, imageSizeVec2.y);
					float aspectRatio = imageSize.y / imageSize.x;

					// Clamp the width and height based on available space
					if (imageSize.x > maxWidth)
					{
						imageSize.x = maxWidth;
						imageSize.y = maxWidth * aspectRatio;
					}

					if (imageSize.y > maxHeight)
					{
						imageSize.y = maxHeight;
						imageSize.x = maxHeight / aspectRatio;
					}

					ImVec2 uv0 = ImVec2(0.0f, 1.0f);
					ImVec2 uv1 = ImVec2(1.0f, 0.0f);
					ImGui::Image((ImTextureID)(intptr_t)textureHandle, imageSize, uv0, uv1);

					// Button to create a game object with the texture
					if (ImGui::Button("Create GameObject with this Texture"))
					{
						size_t gameObject = gameEngine_.GetGameObjectManager().CreateGameObject();
						// add transform
						Engine::TransformComponent& tfComp = gameEngine_.GetGameObjectManager().
							AddComponent<Engine::TransformComponent>(gameObject);
						// add physics
						gameEngine_.GetGameObjectManager().
							AddComponent<Engine::PhysicsComponent>(gameObject);
						// add collision
						Engine::CollisionComponent& colComp = gameEngine_.GetGameObjectManager().
							AddComponent<Engine::CollisionComponent>(gameObject);
						// add texture
						Engine::TextureComponent& textComp = gameEngine_.GetGameObjectManager().
							AddComponent<Engine::TextureComponent>(gameObject);
						// set values
						tfComp.position.Set(Window::GLFWApplication::windowDefaultWidth / 2.0f,
							Window::GLFWApplication::windowDefaultHeight / 2.0f);
						tfComp.scale = gameEngine_.GetAssetManager().GetTextureSize(fileName);
						gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, "0:DefaultLayer");
						textComp.modelRef_ = fileName;
						colComp.SetCollisionType(CollisionType::Rectangle);
						changeHistory_.RecordState(gameObject, Editor::ChangeType::CreateGameObject);
					}
				}
				else
				{
					ImGui::Text("Failed to load image. Try Options/Reload Textures.");
				}
			}
			else
			{
				ImGui::Text("Failed to load image. Try Options/Reload Textures.");
			}
		}
		else if (selectedFilePath.extension() == ".mp3" || selectedFilePath.extension() == ".wav")
		{
			ImGui::Text("Audio Preview:");

			if (gameEngine_.GetAssetManager().HasSound(fileName))
			{
				if (ImGui::Button("Play"))
				{
					gameEngine_.GetAudioManager().PlayAudioOneShot(gameEngine_.GetAssetManager().GetSound(fileName));
				}
			}
			else if (gameEngine_.GetAssetManager().HasMusic(fileName))
			{
				static Engine::FMODChannelPtr channelPtr;
				unsigned int duration = 0;
				unsigned int currentTime = 0;

				if (ImGui::Button("Play"))
				{
					if (channelPtr != nullptr) channelPtr->stop();
					channelPtr = gameEngine_.GetAudioManager().CreateAudioChannel(gameEngine_.GetAssetManager().GetMusic(fileName));
				}

				bool paused = false;
				if (channelPtr)
				{
					channelPtr->getPaused(&paused);
					ImGui::SameLine();
					if (paused == true && ImGui::Button("Resume"))
					{
						channelPtr->setPaused(false);
					}
					else if (paused == false && ImGui::Button("Pause"))
					{
						channelPtr->setPaused(true);
					}
				}

				ImGui::SameLine();
				if (ImGui::Button("Stop"))
				{
					if (channelPtr != nullptr) channelPtr->stop();
					channelPtr = nullptr;
				}

				if (channelPtr != nullptr)
				{
					FMOD::Sound* sound;
					channelPtr->getCurrentSound(&sound);
					sound->getLength(&duration, FMOD_TIMEUNIT_MS);
					channelPtr->getPosition(&currentTime, FMOD_TIMEUNIT_MS);
					float progress = (duration > 0) ? (static_cast<float>(currentTime) / duration) : 0.0f;

					ImGui::Text("Duration: %.2f s", duration / 1000.0f);
					ImGui::Text("Current Time: %.2f s", currentTime / 1000.0f);
					ImGui::ProgressBar(progress, ImVec2(0.0f, 0.0f));
				}
			}
			else
			{
				ImGui::Text("Failed to load audio. Try Options/Reload Audio.");
			}
		}
		else
		{
			ImGui::Text("No preview available for this file type.");
		}

		if (ImGui::Button("Open File Location"))
		{
			std::filesystem::path absolutePath = std::filesystem::absolute(selectedFilePath);
			std::ostringstream oss;
			oss << "explorer /select, \"" << absolutePath.string() << "\"";
			std::system(oss.str().c_str());
		}

		if (ImGui::Button("Delete Asset"))
		{
			if (std::filesystem::exists(selectedFilePath))
			{
				try
				{
					std::filesystem::remove(selectedFilePath);
					Window::Console::LogV("File deleted successfully: ", selectedFilePath);
				}
				catch (const std::filesystem::filesystem_error& e)
				{
					Window::Console::LogV("Error deleting file: ", e.what());
				}
			}
			else
			{
				Window::Console::LogV("Error: File does not exist: ", selectedFilePath);
			}
		}
	}
	else
	{
		ImGui::Text("No file selected.");
	}
	ImGui::EndChild();

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawSceneHierachy()
{
	// Start of GUI
	ImGui::Begin("Scene Hierarchy", NULL, CustomWindowFlags_MenuBar);

	// Current Level Name
	std::string stringName = gameEngine_.GetSceneManager().GetCurrentSceneName();
	ImGui::Text("Current Level: ");
	if (ImGui::InputText("##Name", &stringName, ImGuiInputTextFlags_CallbackCharFilter,
		FileNameFilter))
	{
		gameEngine_.GetSceneManager().SetCurrentSceneName(stringName);
	}

	if (ImGui::Button("Save Level"))
	{
		gameEngine_.GetSceneManager().SaveScene();
	}

	if (ImGui::Button("Load Level"))
	{
		changeHistory_.ClearLogs();

		fileFinder_.UseFileFinder("Choose Level To Load", "Assets/Levels", ".json",
			[this](std::string const& fileName)
			{
				gameEngine_.GetSceneManager().SetScene(fileName);
				gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Stopped);
				gameEngine_.GetSceneManager().LoadScene();
			});
	}

	ImGui::Separator();

	// Menu Bar
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Options"))
		{
			if (ImGui::MenuItem("Create New Game Object"))
			{
				Engine::GameObject gameObject = gameEngine_.GetGameObjectManager().CreateGameObject();
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, "0:DefaultLayer");
				changeHistory_.RecordState(gameObject, Editor::ChangeType::CreateGameObject);
			}

			if (ImGui::BeginMenu("Create Prefab Instance"))
			{
				for (auto& prefab : gameEngine_.GetGameObjectManager().GetPrefabList())
				{
					if (ImGui::MenuItem(prefab.first.c_str()))
					{
						Engine::GameObject gameObject = gameEngine_.GetGameObjectManager().CreatePrefabInstance(prefab.first);
						changeHistory_.RecordState(gameObject, Editor::ChangeType::CreateGameObject);
						gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, "0:DefaultLayer");
					}
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenu();
		}
	}
	ImGui::EndMenuBar();

	// Game Object Hierachy
	// flag to check if an item is clicked in the editor
	bool itemClicked = false;
	std::vector<size_t> gameObjectList = gameEngine_.GetGameObjectManager().GetAllGameObjectsFromActiveLayers();

	// std::sort(gameObjectList.begin(), gameObjectList.end());

	for (size_t identifier : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
	{
		std::string objectName = gameEngine_.GetGameObjectManager().GetObjectName(identifier);
		std::string displayName = objectName + "##(ID: " + std::to_string(identifier) + ")";

		bool isFaded = (std::binary_search(gameObjectList.begin(), gameObjectList.end(), identifier) == false);

		if (isFaded) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));

		if (ImGui::Selectable(displayName.c_str(), selectedIdentifier_ == identifier))
		{
			itemClicked = true;
			selectedIdentifier_ = identifier;
		}

		if (isFaded) ImGui::PopStyleColor();

		if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
		{
			selectedIdentifier_ = identifier;
			ImGui::OpenPopup("Object Item Menu");
		}
	}

	// Pop Up Menus
	// Reset if an item is not clicked
	if (ImGui::IsWindowHovered(ImGuiHoveredFlags_None) &&
		ImGui::IsMouseClicked(ImGuiMouseButton_Left) && itemClicked == false)
	{
		selectedIdentifier_ = SIZE_MAX;
	}

	if (ImGui::BeginPopup("Object Item Menu"))
	{
		if (ImGui::MenuItem("Convert to Prefab"))
		{
			std::string name = gameEngine_.GetGameObjectManager().GetObjectName(selectedIdentifier_);
			if (gameEngine_.GetGameObjectManager().IsPrefabRegistered(name))
			{
				Window::Console::Log("Failed to convert to prefab. A prefab of the same name is already registered.");
			}
			else
			{
				// register and save prefab as a file
				gameEngine_.GetGameObjectManager().RegisterPrefab(name, selectedIdentifier_);
				gameEngine_.GetSerialiseManager().SavePrefab(gameEngine_.GetGameObjectManager().GetPrefabIdentifier(name));
			}

			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Clone"))
		{
			size_t gameObject = gameEngine_.GetGameObjectManager().CreateClone(selectedIdentifier_);
			for (auto& layer : gameEngine_.GetGameObjectManager().GetLayersFromGameObject(selectedIdentifier_))
			{
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layer);
			}
			changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::CreateGameObject);
			selectedIdentifier_ = gameObject;
			ImGui::CloseCurrentPopup();
		}

		if (selectedLayer.empty() == false)
		{
			auto const& gameObjects = gameEngine_.GetGameObjectManager().GetAllGameObjectsFromLayer(selectedLayer);
			bool isInLayer = std::find(gameObjects.begin(), gameObjects.end(), selectedIdentifier_) != gameObjects.end();

			if (isInLayer == false)
			{
				if (ImGui::MenuItem("Add to Selected Layer"))
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(selectedIdentifier_, selectedLayer);
					changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::UpdateGameObject);
					ImGui::CloseCurrentPopup();
				}
			}
			else
			{
				if (ImGui::MenuItem("Remove from Selected Layer"))
				{
					gameEngine_.GetGameObjectManager().RemoveGameObjectFromLayer(selectedIdentifier_, selectedLayer);
					changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::UpdateGameObject);
					ImGui::CloseCurrentPopup();
				}
			}
		}

		if (ImGui::MenuItem("Remove from All Layers"))
		{
			gameEngine_.GetGameObjectManager().RemoveGameObjectFromAllLayers(selectedIdentifier_);
			changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::UpdateGameObject);
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Delete"))
		{
			changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::DestroyGameObject);
			gameEngine_.GetGameObjectManager().DestroyGameObject(selectedIdentifier_);
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Shift To Top"))
		{
			gameEngine_.GetGameObjectManager().SwapActivePositions(selectedIdentifier_, -999);
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Shift To Bottom"))
		{
			gameEngine_.GetGameObjectManager().SwapActivePositions(selectedIdentifier_, 999);
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Shift Up"))
		{
			gameEngine_.GetGameObjectManager().SwapActivePositions(selectedIdentifier_, -1);
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("Shift Down"))
		{
			gameEngine_.GetGameObjectManager().SwapActivePositions(selectedIdentifier_, 1);
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawLayerEditor()
{
	// Start of GUI
	ImGui::Begin("Layer Manager", NULL, CustomWindowFlags_Default);

	// UI to select a layer
	ImGui::Text("Selected Layer:");
	if (ImGui::BeginCombo("##SelectedLayer", selectedLayer.empty() ? "Choose a Layer" : selectedLayer.c_str()))
	{
		for (const auto& [layerName, layer] : gameEngine_.GetGameObjectManager().GetLayers())
		{
			bool isSelected = (selectedLayer == layerName);

			if (ImGui::Selectable(layerName.c_str(), isSelected))
			{
				selectedLayer = layerName;
			}

			if (isSelected)
			{
				ImGui::SetItemDefaultFocus();
			}
		}
		ImGui::EndCombo();
	}

	// check if layer exist and a layer is selected
	if (selectedLayer.empty() == false && gameEngine_.GetGameObjectManager().HasLayer(selectedLayer))
	{
		//ImGui::Text("Layer Priority");
		//int layerPriority = gameEngine_.GetGameObjectManager().GetLayerPriority(selectedLayer);
		//if (ImGui::InputInt("##LayerPriority", &layerPriority))
		//{
		//	gameEngine_.GetGameObjectManager().SetLayerPriority(selectedLayer, layerPriority);
		//}

		auto& objectIds = gameEngine_.GetGameObjectManager().GetLayers().at(selectedLayer);
		for (size_t objectId : objectIds.GetAllGameObjects())
		{
			std::string objectName = gameEngine_.GetGameObjectManager().GetObjectName(objectId);
			std::string displayName = " - " + objectName + " (ID: " + std::to_string(objectId) + ")";
			ImGui::Text(displayName.c_str());
		}

		// ensure selected identifier is valid
		bool validObjectFlag = false;
		for (size_t gameObject : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
		{
			if (gameObject == selectedIdentifier_)
			{
				validObjectFlag = true;
				break;
			}
		}

		ImGui::Separator();

		if (ImGui::Button("Isolate Current Layer"))
		{
			for (auto& [layerName, layer] : gameEngine_.GetGameObjectManager().GetLayers())
			{
				if (layerName == selectedLayer) gameEngine_.GetGameObjectManager().EnableLayer(layerName);
				else gameEngine_.GetGameObjectManager().EnableLayer(layerName, false);
			}
		}

		if (gameEngine_.GetGameObjectManager().IsLayerActive(selectedLayer))
		{
			if (ImGui::Button("Disable Layer"))
			{
				gameEngine_.GetGameObjectManager().EnableLayer(selectedLayer, false);
			}
		}
		else
		{
			if (ImGui::Button("Enable Layer"))
			{
				gameEngine_.GetGameObjectManager().EnableLayer(selectedLayer);
			}
		}

		if (ImGui::Button("Enable All Layers"))
		{
			for (auto& [layerName, layer] : gameEngine_.GetGameObjectManager().GetLayers())
			{
				gameEngine_.GetGameObjectManager().EnableLayer(layerName);
			}
		}

		ImGui::Separator();

		// options to add the object to the layer
		if (validObjectFlag == true)
		{
			if (ImGui::Button("Add Object to Layer"))
			{
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(selectedIdentifier_, selectedLayer);
			}

			if (ImGui::Button("Remove Object from Layer"))
			{
				gameEngine_.GetGameObjectManager().RemoveGameObjectFromLayer(selectedIdentifier_, selectedLayer);
			}
		}

		if (ImGui::Button("Add All Scene Objects to Layer"))
		{
			for (size_t gameObject : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
			{
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, selectedLayer);
			}
		}	
		
		if (ImGui::Button("Remove All Objects"))
		{
			gameEngine_.GetGameObjectManager().RemoveLayerGameObjects(selectedLayer);
		}

		// remove layer
		if (ImGui::Button("Remove Layer"))
		{
			gameEngine_.GetGameObjectManager().RemoveLayer(selectedLayer);
			selectedLayer.clear();
		}
	}
	else
	{
		selectedLayer.clear();
	}

	// Add spacing to move the rest of the button to the bottom
	ImGui::Dummy(ImVec2(0.0f, ImGui::GetContentRegionAvail().y - 70));

	ImGui::Separator();

	// Input and button to add a new layer
	static std::string newLayerName;
	ImGui::Text("New Layer Name:");
	ImGui::InputText("##NewLayerName", &newLayerName, ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter);
	if (ImGui::Button("Add Layer"))
	{
		if (!newLayerName.empty())
		{
			gameEngine_.GetGameObjectManager().AddLayer(newLayerName);
			newLayerName.clear();
		}
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawPrefabList()
{
	// Start of GUI
	ImGui::Begin("Prefab List", NULL, CustomWindowFlags_MenuBar);

	// Menu Bar
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Options"))
		{
			if (ImGui::MenuItem("Create New Prefab"))
			{
				Engine::GameObject id = gameEngine_.GetGameObjectManager().CreateGameObject();
				std::string defaultName = gameEngine_.GetGameObjectManager().GetObjectName(id);
				gameEngine_.GetGameObjectManager().RegisterPrefab(defaultName, id);
				gameEngine_.GetSerialiseManager().SavePrefab(id);
			}

			ImGui::EndMenu();
		}
	}

	ImGui::EndMenuBar();

	// Prefab Hierachy
	// flag to check if an item is clicked in the editor
	bool itemClicked = false;
	for (auto& prefab : gameEngine_.GetGameObjectManager().GetPrefabList())
	{
		std::string displayName = prefab.first + "##(ID: " + std::to_string(prefab.second) + ")";
		if (ImGui::Selectable(displayName.c_str(), selectedIdentifier_ == prefab.second))
		{
			itemClicked = true;
			selectedIdentifier_ = prefab.second;
		}
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawInspector()
{
	// Start of GUI
	ImGui::Begin("Inspector", NULL, CustomWindowFlags_MenuBar);

	// Game Object Details
	bool validObjectFlag = false;
	bool isObjectPrefab = false;

	// Reference to the game object manager
	Engine::GameObjectManager& gameObjectManager = gameEngine_.GetGameObjectManager();

	for (size_t gameObject : gameObjectManager.GetAllActiveGameObjects())
	{
		if (gameObject == selectedIdentifier_) validObjectFlag = true;
	}
	for (auto& prefab : gameObjectManager.GetPrefabList())
	{
		if (prefab.second == selectedIdentifier_) isObjectPrefab = validObjectFlag = true;
	}

	// Ensure that the object selected is a valid active object
	if (validObjectFlag == true)
	{
		// Draw menu bar only if the object is valid
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("Add Components"))
			{
				// Add Transform Component
				if (gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Transform"))
					{
						gameObjectManager.AddComponent<Engine::TransformComponent>(selectedIdentifier_);
					}
				}

				// Add Physics Component
				if (gameObjectManager.IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Physics"))
					{
						gameObjectManager.AddComponent<Engine::PhysicsComponent>(selectedIdentifier_);
					}
				}

				// Add Collision Component
				if (gameObjectManager.IsComponentActive<Engine::CollisionComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Collision"))
					{
						gameObjectManager.AddComponent<Engine::CollisionComponent>(selectedIdentifier_);
					}
				}

				// Add Texture Component 
				if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false &&
					gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Texture"))
					{
						gameObjectManager.AddComponent<Engine::TextureComponent>(selectedIdentifier_);
					}
				}

				// Add Particle Component 
				if (gameObjectManager.IsComponentActive<Engine::ParticleComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Particle"))
					{
						gameObjectManager.AddComponent<Engine::ParticleComponent>(selectedIdentifier_);
					}
				}

				// Add Light Component 
				if (gameObjectManager.IsComponentActive<Engine::LightComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Light"))
					{
						gameObjectManager.AddComponent<Engine::LightComponent>(selectedIdentifier_);
					}
				}

				// Add Color Component
				if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false &&
					gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Color"))
					{
						gameObjectManager.AddComponent<Engine::ColorComponent>(selectedIdentifier_);
					}
				}

				// Add Logic Component
				if (gameObjectManager.IsComponentActive<Engine::LogicComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Logic"))
					{
						gameObjectManager.AddComponent<Engine::LogicComponent>(selectedIdentifier_);
					}
				}

				// Add Data Component
				if (gameObjectManager.IsComponentActive<Engine::DataComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Data"))
					{
						gameObjectManager.AddComponent<Engine::DataComponent>(selectedIdentifier_);
					}
				}

				// Add Camera Component
				if (gameObjectManager.IsComponentActive<Engine::CameraComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Camera"))
					{
						gameObjectManager.AddComponent<Engine::CameraComponent>(selectedIdentifier_);
					}
				}

				// Add Animation Component
				if (gameObjectManager.IsComponentActive<Engine::AnimationComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Animation"))
					{
						gameObjectManager.AddComponent<Engine::AnimationComponent>(selectedIdentifier_);
					}
				}

				// Add Audio Component
				if (gameObjectManager.IsComponentActive<Engine::AudioComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Audio"))
					{
						gameObjectManager.AddComponent<Engine::AudioComponent>(selectedIdentifier_);
					}
				}

				// Add Timer Component
				if (gameObjectManager.IsComponentActive<Engine::TimerComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Timer"))
					{
						gameObjectManager.AddComponent<Engine::TimerComponent>(selectedIdentifier_);
					}
				}

				// Add Forces Component
				if (gameObjectManager.IsComponentActive<Engine::ForcesComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Forces"))
					{
						gameObjectManager.AddComponent<Engine::ForcesComponent>(selectedIdentifier_);
					}
				}

				// Add Text Component
				if (gameObjectManager.IsComponentActive<Engine::TextComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add Text"))
					{
						gameObjectManager.AddComponent<Engine::TextComponent>(selectedIdentifier_);
					}
				}

				// Add AI Component
				if (gameObjectManager.IsComponentActive<Engine::AIComponent>(selectedIdentifier_) == false)
				{
					if (ImGui::MenuItem("Add AI"))
					{
						gameObjectManager.AddComponent<Engine::AIComponent>(selectedIdentifier_);
					}
				}
				ImGui::EndMenu();
			}
		}
		ImGui::EndMenuBar();

		// Game Object Name
		ImGui::Text("Name:");
		std::string objectName = gameObjectManager.GetObjectName(selectedIdentifier_);
		Engine::GameObjectData& objectData = gameObjectManager.GetObjectData(selectedIdentifier_);

		if (ImGui::InputText("##Name", &objectName, ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter))
		{
			if (isObjectPrefab == true)
			{
				gameObjectManager.RenamePrefab(selectedIdentifier_, objectName);
			}
			else
			{
				gameObjectManager.RenameObject(selectedIdentifier_, objectName);
			}
		}

		if (isObjectPrefab == true)
		{
			Engine::GameObjectData& prefabData = gameEngine_.GetGameObjectManager().GetObjectData(selectedIdentifier_);

			if (prefabData.isPrefabRenamed == true)
			{
				ImGui::Text("Warning: This Prefab has been Renamed");
				ImGui::Text("Prefabs should NOT be renamed if instances of it are already made.");
				ImGui::Text("Renaming will break instances of this Prefab from other scenes.");

				if (ImGui::Button("Undo Prefab Rename"))
				{
					prefabData.isPrefabRenamed = false;
					prefabData.name = prefabData.oldName;
				}
			}

			if (ImGui::Button("Save Prefab"))
			{
				// delete the old prefab file if the new name is saved
				if (prefabData.isPrefabRenamed == true)
				{
					Window::Console::Log("Renaming Prefab: " + prefabData.oldName + " to " + prefabData.name);
					gameEngine_.GetSerialiseManager().DeletePrefabFile(prefabData.oldName);
				}

				// save the prefab
				gameEngine_.GetSerialiseManager().SavePrefab(selectedIdentifier_);

				// update all objects that uses this prefab
				for (size_t index : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
				{
					Engine::GameObjectData& data = gameEngine_.GetGameObjectManager().GetObjectData(index);

					if (prefabData.isPrefabRenamed == true)
					{
						if (data.prefabName != prefabData.oldName) continue;
						data.prefabName = prefabData.name;
					}
					else
					{
						if (data.prefabName != prefabData.name) continue;
					}

					if (data.lockTransform && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TransformComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockPhysics && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::PhysicsComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockTexture && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TextureComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TextureComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockParticle && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ParticleComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ParticleComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockLight && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::LightComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::LightComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockColor && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ColorComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ColorComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockCollision && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::CollisionComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::CollisionComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockLogic && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::LogicComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::LogicComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockData && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::DataComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::DataComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockCamera && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::CameraComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::CameraComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockForces && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ForcesComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ForcesComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockTimer && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TimerComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TimerComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockAudio && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AudioComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AudioComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockAnimation && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AnimationComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AnimationComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockText && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TextComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TextComponent>
							(index, selectedIdentifier_);
					}

					if (data.lockAI && gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AIComponent>(selectedIdentifier_))
					{
						gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AIComponent>
							(index, selectedIdentifier_);
					}
				}

				prefabData.isPrefabRenamed = false;
			}

			if (ImGui::Button("Reset Prefab"))
			{
				gameEngine_.GetSerialiseManager().RefreshPrefab(selectedIdentifier_);
			}

			if (ImGui::Button("Delete Prefab"))
			{
				gameEngine_.GetSerialiseManager().DeletePrefab(selectedIdentifier_);
				gameObjectManager.DeletePrefab(selectedIdentifier_);
				selectedIdentifier_ = SIZE_MAX;
				validObjectFlag = false;
			}
		}
		else
		{
			if (objectData.isPrefabInstance == true)
			{
				std::string prefabText = "Prefab: " + objectData.prefabName;
				ImGui::Text(prefabText.c_str());

				if (ImGui::Button("Convert to Independant Object"))
				{
					objectData.isPrefabInstance = false;
					objectData.prefabName = "";
				}

				if (gameEngine_.GetGameObjectManager().IsPrefabRegistered(objectData.prefabName) == true)
				{
					if (ImGui::Button("Revert to Prefab Defaults"))
					{
						Engine::GameObject id = gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName);
						gameEngine_.GetComponentManager().CopyAllComponentsAtIndex(selectedIdentifier_, id);
					}
				}
				else
				{
					ImGui::Text("Warning: Associated Prefab has been Deleted or Renamed");
					ImGui::Text("Saving without resolving warnings will discard Prefab properties");
				}
			}

			if (ImGui::Button("Delete"))
			{
				changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::DestroyGameObject);
				gameObjectManager.DestroyGameObject(selectedIdentifier_);
			}
		}
	}

	if (validObjectFlag == true)
	{
		ImGui::Separator();

		// Game Object Components
		ImGui::Text("Components");

		Engine::GameObjectData& objectData = gameEngine_.GetGameObjectManager().GetObjectData(selectedIdentifier_);

		std::vector<std::string> const& components = gameEngine_.GetComponentManager().GetComponentTypeNames();
		for (std::string const& component : components)
		{
			if (component == "TransformComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockTransform ? "Locked##Transform" : "Unlocked##Transform"))
					{
						objectData.lockTransform = !objectData.lockTransform;
						if (objectData.lockTransform == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TransformComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TransformComponent& transform =
						gameObjectManager.GetComponent<Engine::TransformComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockTransform);

					// Position
					ImGui::Text("Position:");
					ImGui::DragFloat("##PositionX", &transform.position.x, 0.1f);
					ImGui::DragFloat("##PositionY", &transform.position.y, 0.1f);

					// Rotation
					ImGui::Text("Rotation:");
					ImGui::DragFloat("##Rotation", &transform.rotation, 0.1f);

					// Scale
					ImGui::Text("Scale:");
					ImGui::DragFloat("##ScaleX", &transform.scale.x, 0.1f);
					ImGui::DragFloat("##ScaleY", &transform.scale.y, 0.1f);

					// Tag
					ImGui::Text("Tag:");
					int tagInt = static_cast<int>(transform.tag);
					if (ImGui::InputInt("##Tag", &tagInt)) transform.tag = static_cast<size_t>(tagInt);

					// Remove Component
					if (ImGui::Button("Remove Transform"))
					{
						gameObjectManager.RemoveComponent<Engine::TransformComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "PhysicsComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockPhysics ? "Locked##Physics" : "Unlocked##Physics"))
					{
						objectData.lockPhysics = !objectData.lockPhysics;
						if (objectData.lockPhysics == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::PhysicsComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::PhysicsComponent& physics =
						gameObjectManager.GetComponent<Engine::PhysicsComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockPhysics);

					// Friction Factor
					ImGui::Text("Note: These parameters are unused if you are using ForcesComponent");
					ImGui::Text("Friction Factor:");
					ImGui::SliderFloat("##FrictionFactor", &physics.frictionFactor, 0.0f, 1.0f);

					// Is Using External Forces
					ImGui::Text("Is Using External Forces:");
					ImGui::Checkbox("##IsUsingExternalForces", &physics.isUsingExternalForces);

					// Mass
					ImGui::Text("Mass:");
					ImGui::DragFloat("##Mass", &physics.mass, 0.1f);

					// Remove Component
					if (ImGui::Button("Remove Physics"))
					{
						gameObjectManager.RemoveComponent<Engine::PhysicsComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "CollisionComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::CollisionComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockCollision ? "Locked##Collision" : "Unlocked##Collision"))
					{
						objectData.lockCollision = !objectData.lockCollision;
						if (objectData.lockCollision == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::CollisionComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::CollisionComponent& collision =
						gameObjectManager.GetComponent<Engine::CollisionComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockCollision);

					// Collision Type
					// Based on Enum CollisionType
					char const* collisionTypeOptions[] = { "None", "Rectangle", "Circle" };

					ImGui::Text("Collision Type:");
					int collisionTypeIndex = static_cast<int>(collision.GetCollisionType());
					if (ImGui::Combo("##CollisionType", &collisionTypeIndex, collisionTypeOptions,
						IM_ARRAYSIZE(collisionTypeOptions)))
					{
						collision.SetCollisionType(static_cast<CollisionType>(collisionTypeIndex));
					}

					// Collision Scale
					ImGui::Text("Collision Scale:");
					float scaleX = collision.scale.x;
					float scaleY = collision.scale.y;
					if (ImGui::DragFloat("##CollisionScaleX", &scaleX, 0.1f))
					{
						collision.scale = (Vector2D(scaleX, scaleY));
					}

					if (ImGui::DragFloat("##CollisionScaleY", &scaleY, 0.1f))
					{
						collision.scale = (Vector2D(scaleX, scaleY));
					}

					// Collision Is Static
					ImGui::Text("Is Static:");
					ImGui::Checkbox("##IsStatic", &collision.isStatic);

					// Collision Enable Reflection
					ImGui::Text("Enable Reflection:");
					ImGui::Checkbox("##EnableReflection", &collision.enableReflection);

					// Remove Component
					if (ImGui::Button("Remove Collision"))
					{
						gameObjectManager.RemoveComponent<Engine::CollisionComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "TextureComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockTexture ? "Locked##Texture" : "Unlocked##Texture"))
					{
						objectData.lockTexture = !objectData.lockTexture;
						if (objectData.lockTexture == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TextureComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TextureComponent& texture =
						gameObjectManager.GetComponent<Engine::TextureComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockTexture);

					// Texture Reference
					// Dropdown
					ImGui::Text("Texture:");

					int currentTextureIndex = -1;

					// Get texture names from asset manager
					static std::vector<char const*> textureList;
					static size_t textureCount = 0;
					static char const* firstTexture{};

					if (textureList.empty() ||
						firstTexture != textureList[0] ||
						textureCount != gameEngine_.GetAssetManager().GetAllTextures().size())
					{
						textureCount = 0;
						textureList.clear();
						for (auto& pair : gameEngine_.GetAssetManager().GetAllTextures())
						{
							textureList.push_back(pair.first.c_str());
							++textureCount;
						}
					}

					for (int x = 0; x < textureList.size(); ++x)
					{
						if (textureList[x] == texture.modelRef_)
						{
							currentTextureIndex = x;
							break;
						}
					}

					if (ImGui::Combo("##Texture", &currentTextureIndex,
						textureList.data(), static_cast<int>(textureList.size())))
					{
						texture.modelRef_ = textureList[currentTextureIndex];
					}

					ImGui::Text("Enable Post Processing:");
					ImGui::Checkbox("##PostProcessing", &texture.enablePostProcessing);

					ImGui::Text("Enable Lighting:");
					ImGui::Checkbox("##Lighting", &texture.enableLighting);

					// Layer
					//ImGui::Text("Render Layer:");
					//ImGui::Combo("##TextureRenderLayer", &texture.layer, gameEngine_.GetGraphicsManager().renderOrderNames.data(),
					//	static_cast<int>(gameEngine_.GetGraphicsManager().renderOrderNames.size()));

					if (gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier_) &&
						currentTextureIndex != -1)
					{
						if (ImGui::Button("Revert to Image Defaults"))
						{
							gameObjectManager.GetComponent<Engine::TransformComponent>(selectedIdentifier_).scale
								= gameEngine_.GetAssetManager().GetTextureSize(texture.modelRef_);
						}
					}

					// Remove Component
					if (ImGui::Button("Remove Texture"))
					{
						gameObjectManager.RemoveComponent<Engine::TextureComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "ParticleComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::ParticleComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockParticle ? "Locked##Particle" : "Unlocked##Particle"))
					{
						objectData.lockParticle = !objectData.lockParticle;
						if (objectData.lockParticle == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ParticleComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::ParticleComponent& particle =
						gameObjectManager.GetComponent<Engine::ParticleComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockParticle);

					// Particle Settings
					ImGui::Text("Particle Settings:");

					ImGui::InputInt("Emission Type", &particle.emissionType);
					ImGui::InputInt("Particle Count", &particle.particleCount);
					ImGui::InputInt("Particle Directions", &particle.directions);
					ImGui::InputFloat("Particle Size", &particle.particleSize);
					ImGui::InputFloat("Particle Threshold", &particle.threshold);
					ImGui::InputFloat("Particle Speed", &particle.speed);
					ImGui::Text("Particle Color:");
					ImGui::InputFloat4("##ParticleColor", &particle.particleColor[0]);

					// Remove Component
					if (ImGui::Button("Remove Particle"))
					{
						gameObjectManager.RemoveComponent<Engine::ParticleComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "LightComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::LightComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockLight ? "Locked##Light" : "Unlocked##Light"))
					{
						objectData.lockLight = !objectData.lockLight;
						if (objectData.lockLight == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::LightComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::LightComponent& light =
						gameObjectManager.GetComponent<Engine::LightComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockLight);

					// Light Settings
					ImGui::Text("Light Settings:");
					
					ImGui::Text("Range");
					ImGui::InputFloat("##LightRange", &light.range);

					ImGui::Text("Brightness");
					ImGui::InputFloat("##LightBrightness", &light.brightness);

					ImGui::Text("Color:");
					ImGui::InputFloat4("##LightColor", light.color);

					// Remove Component
					if (ImGui::Button("Remove Light"))
					{
						gameObjectManager.RemoveComponent<Engine::LightComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "ColorComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockColor ? "Locked##Color" : "Unlocked##Color"))
					{
						objectData.lockColor = !objectData.lockColor;
						if (objectData.lockColor == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ColorComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::ColorComponent& color =
						gameObjectManager.GetComponent<Engine::ColorComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockColor);

					// Model Reference
					ImGui::Text("Model:");

					int currentModelIndex = -1;

					// Get model names from graphics manager
					// static std::vector<char const*> modelList;
					// static size_t modelCount = 0;
					// if (modelCount != Engine::GraphicsManager::models_.size())
					// {
					// 	modelCount = 0;
					// 	modelList.clear();
					// 	for (auto& pair : Engine::GraphicsManager::models_)
					// 	{
					// 		modelList.push_back(pair.first.c_str());
					// 		++modelCount;
					// 	}
					// }

					static std::vector<char const*> modelList = { "line", "dot", "circle", "square" };

					for (int x = 0; x < modelList.size(); ++x)
					{
						if (modelList[x] == color.modelRef_)
						{
							currentModelIndex = x;
							break;
						}
					}
					if (ImGui::Combo("##Model", &currentModelIndex,
						modelList.data(), static_cast<int>(modelList.size())))
					{
						color.modelRef_ = modelList[currentModelIndex];
					}

					// Color
					ImGui::Text("Color:");
					ImGui::InputFloat4("##Color", color.color_);

					// Layer
					//ImGui::Text("Render Layer:");
					//ImGui::Combo("##ColorRenderLayer", &color.layer, gameEngine_.GetGraphicsManager().renderOrderNames.data(),
					//	static_cast<int>(gameEngine_.GetGraphicsManager().renderOrderNames.size()));

					// Remove Component
					if (ImGui::Button("Remove Color"))
					{
						gameObjectManager.RemoveComponent<Engine::ColorComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "LogicComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::LogicComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockLogic ? "Locked##Logic" : "Unlocked##Logic"))
					{
						objectData.lockLogic = !objectData.lockLogic;
						if (objectData.lockLogic == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::LogicComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::LogicComponent& logic =
						gameObjectManager.GetComponent<Engine::LogicComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockLogic);

					// Logic
					ImGui::Text("Logic:");

					int currentLogicIndex = -1;

					// Get script names from scripting manager
					static std::vector<char const*> scriptNames;
					static size_t scriptNameCount = 0;
					static char const* firstScript{};

					if (scriptNames.empty() ||
						firstScript != scriptNames[0] ||
						scriptNameCount != gameEngine_.GetAssetManager().GetAllTextures().size())
					{
						scriptNameCount = 0;
						scriptNames.clear();
						for (auto& name : gameEngine_.GetScriptingManager().GetScriptNames())
						{
							scriptNames.push_back(name.c_str());
							++scriptNameCount;
						}
					}

					for (int x = 0; x < scriptNames.size(); ++x)
					{
						if (scriptNames[x] == logic.behaviour)
						{
							currentLogicIndex = x;
							break;
						}
					}

					if (ImGui::Combo("##Logic", &currentLogicIndex,
						scriptNames.data(), static_cast<int>(scriptNames.size())))
					{
						logic.behaviour = scriptNames[currentLogicIndex];
					}

					// Remove Component
					if (ImGui::Button("Remove Logic"))
					{
						gameObjectManager.RemoveComponent<Engine::LogicComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "DataComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::DataComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockData ? "Locked##Data" : "Unlocked##Data"))
					{
						objectData.lockData = !objectData.lockData;
						if (objectData.lockData == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::DataComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::DataComponent& data =
						gameObjectManager.GetComponent<Engine::DataComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockData);

					// Data
					ImGui::Text("Data:");
					ImGui::InputTextMultiline("##Data", &data.value, ImVec2(-FLT_MIN, 100), ImGuiInputTextFlags_AllowTabInput);

					// Remove Component
					if (ImGui::Button("Remove Data"))
					{
						gameObjectManager.RemoveComponent<Engine::DataComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "CameraComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::CameraComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockCamera ? "Locked##Camera" : "Unlocked##Camera"))
					{
						objectData.lockCamera = !objectData.lockCamera;
						if (objectData.lockCamera == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::CameraComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::CameraComponent& camera =
						gameObjectManager.GetComponent<Engine::CameraComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockCamera);

					// Camera
					ImGui::Text("Camera:");

					// Height
					ImGui::Text("Camera Height:");
					ImGui::DragInt("##CameraHeight", &camera.cameraHeight, 1);

					// Rotation
					ImGui::Text("Camera Rotation:");
					ImGui::DragFloat("##CameraRotation", &camera.rotationInDegree, 0.1f);

					// Set current camera
					if (gameEngine_.GetCameraManager().GetActiveCamera() == selectedIdentifier_)
					{
						ImGui::Text("Currently Set as Active Camera");
					}
					else
					{
						if (ImGui::Button("Set as Active Camera"))
						{
							gameEngine_.GetCameraManager().SetActiveCamera(selectedIdentifier_);
						}
					}

					// Use default camera
					if (ImGui::Button("Use Default Camera"))
					{
						gameEngine_.GetCameraManager().SetDefaultCamera();
					}

					// Remove Component
					if (ImGui::Button("Remove Camera"))
					{
						gameObjectManager.RemoveComponent<Engine::CameraComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "AudioComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::AudioComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockAudio ? "Locked##Audio" : "Unlocked##Audio"))
					{
						objectData.lockAudio = !objectData.lockAudio;
						if (objectData.lockAudio == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AudioComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::AudioComponent& audio =
						gameObjectManager.GetComponent<Engine::AudioComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockAudio);

					// Audio
					ImGui::Text("Audio:");
					ImGui::Text("Audio File:");

					int currentAudioIndex = -1;

					// Get script names from scripting manager
					static std::vector<char const*> audioFileNames;
					static size_t audioFileCount = 0;
					static char const* firstAudio{};

					if (audioFileNames.empty() ||
						firstAudio != audioFileNames[0] ||
						audioFileCount != gameEngine_.GetAssetManager().GetAllMusic().size() +
						gameEngine_.GetAssetManager().GetAllSounds().size())
					{
						audioFileCount = 0;
						audioFileNames.clear();
						for (auto& [name, _discard_] : gameEngine_.GetAssetManager().GetAllMusic())
						{
							audioFileNames.push_back(name.c_str());
							++audioFileCount;
						}

						for (auto& [name, _discard_] : gameEngine_.GetAssetManager().GetAllSounds())
						{
							audioFileNames.push_back(name.c_str());
							++audioFileCount;
						}
					}

					for (int x = 0; x < audioFileNames.size(); ++x)
					{
						if (audioFileNames[x] == audio.audioFile)
						{
							currentAudioIndex = x;
							break;
						}
					}
					if (ImGui::Combo("##AudioFile", &currentAudioIndex,
						audioFileNames.data(), static_cast<int>(audioFileNames.size())))
					{
						audio.audioFile = audioFileNames[currentAudioIndex];
					}

					ImGui::Text("Is Looping:");
					ImGui::Checkbox("##IsLooping", &audio.isLooping);

					ImGui::Text("Is Playing:");
					ImGui::Checkbox("##IsPlaying", &audio.isPlaying);

					ImGui::Text("Audio Volume:");
					float currentVolume = audio.volume;
					if (ImGui::SliderFloat("##AudioVolume", &currentVolume, 0.0f, 1.0f, "%.2f"))
					{
						audio.SetVolume(currentVolume);
					}

					ImGui::Text("Master Volume (Affects All Audio Channels):");
					float masterVolume = gameEngine_.GetAudioManager().GetMasterVolume();
					if (ImGui::SliderFloat("##MasterVolume", &masterVolume, 0.0f, 1.0f, "%.2f"))
					{
						gameEngine_.GetAudioManager().SetMasterVolume(masterVolume);
					}

					// Remove Component
					if (ImGui::Button("Remove Audio"))
					{
						gameObjectManager.RemoveComponent<Engine::AudioComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "AnimationComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::AnimationComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockAnimation ? "Locked##Animation" : "Unlocked##Animation"))
					{
						objectData.lockAnimation = !objectData.lockAnimation;
						if (objectData.lockAnimation == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AnimationComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::AnimationComponent& animation =
						gameObjectManager.GetComponent<Engine::AnimationComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockAnimation);

					// Animation
					ImGui::Text("Current Animation:");
					ImGui::InputText("##AnimationName", &animation.currentAnimation,
						ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter);

					ImGui::Text("Enable Post Processing:");
					ImGui::Checkbox("##PostProcessing", &animation.enablePostProcessing);

					ImGui::Text("Enable Lighting:");
					ImGui::Checkbox("##Lighting", &animation.enableLighting);

					//ImGui::Text("Animation Data:");
					//int x = 0;
					//for (auto& [name, data] : animation.animations_)
					//{
					//	if (ImGui::CollapsingHeader(("Animation: " + name).c_str()))
					//	{
					//		ImGui::Text("Name of Animation:");
					//		ImGui::InputText(("##AnimationName" + std::to_string(x)).c_str(), &data.name,
					//			ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter);
					//		ImGui::Separator();
					//		for (int y{}; y < data.frames.size(); ++y)
					//		{
					//			ImGui::InputText(("##AnimationDataFrameName" + std::to_string(x) + std::to_string(y)).c_str(),
					//				&data.frames[y].textureName, ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter);
					//			ImGui::SameLine();
					//			if (ImGui::Button(("[TBD] Remove##AnimationDataFrame" + std::to_string(x) + std::to_string(y)).c_str()))
					//			{
					//
					//			}
					//		}
					//
					//		if (ImGui::Button(("Add Animation Frame##" + std::to_string(x)).c_str()))
					//		{
					//			data.frames.push_back(Engine::Frame());
					//		}
					//
					//		ImGui::Text("Duration:");
					//		ImGui::InputFloat(("##AnimationDuration" + std::to_string(x)).c_str(), &data.totalDuration);
					//
					//		ImGui::Text("Is Looping:");
					//		ImGui::Checkbox(("##AnimationIsLooping" + std::to_string(x)).c_str(), &data.isLooping);
					//
					//		if (ImGui::Button("[TBD] Remove Animation Clip"))
					//		{
					//			animation.animations_.erase(data.name);
					//		}
					//	}
					//	++x;
					//
					//}
					//
					//if (ImGui::Button("[TBD] Add Animation Clip"))
					//{
					//	animation.AddAnimation("NewAnimation", { "Frame0" }, 0, true);
					//}

					// Remove Component
					if (ImGui::Button("Remove Animation"))
					{
						gameObjectManager.RemoveComponent<Engine::AnimationComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "TimerComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TimerComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockTimer ? "Locked##Timer" : "Unlocked##Timer"))
					{
						objectData.lockTimer = !objectData.lockTimer;
						if (objectData.lockTimer == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TimerComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					//Engine::TimerComponent& timer =
					//	gameObjectManager.GetComponent<Engine::TimerComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockTimer);

					// Timer
					ImGui::Text("Timer:");
					ImGui::Text("Timer has to be set through code due to callbacks.");

					// Remove Component
					if (ImGui::Button("Remove Timer"))
					{
						gameObjectManager.RemoveComponent<Engine::TimerComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "ForcesComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::ForcesComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockForces ? "Locked##Forces" : "Unlocked##Forces"))
					{
						objectData.lockForces = !objectData.lockForces;
						if (objectData.lockForces == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::ForcesComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::ForcesComponent& forces =
						gameObjectManager.GetComponent<Engine::ForcesComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockForces);

					// Forces
					ImGui::Text("Forces:");

					for (size_t x = 0; x < forces.forcesVector.size(); ++x)
					{
						Engine::Force& force = forces.forcesVector[x];
						ImGui::Text("- Direction: (%.2f, %.2f)", force.direction.x, force.direction.y);
						ImGui::Text("- Magnitude: %.2f", force.magnitude);
						ImGui::Text("- Lifetime: %.2f", force.lifetime);
						ImGui::Text("- Age: %.2f", force.age);
						ImGui::Text("- Is Force Active");
						ImGui::SameLine();
						ImGui::Checkbox(("##ForceActive" + std::to_string(x)).c_str(), &force.isActive);

						if (ImGui::Button(("Delete##" + std::to_string(x)).c_str()))
						{
							forces.forcesVector.erase(forces.forcesVector.begin() + x);
							break;
						}

						ImGui::Separator();
					}

					ImGui::Text("Add Force Settings:");
					static float directionX = 0.0f;
					ImGui::InputFloat("Direction X", &directionX);
					static float directionY = 0.0f;
					ImGui::InputFloat("Direction Y", &directionY);
					static float magnitude = 0.0f;
					ImGui::InputFloat("Magnitude", &magnitude);
					static float lifetime = 0.0f;
					ImGui::InputFloat("Lifetime", &lifetime);
					if (ImGui::Button("Add Force"))
					{
						Vector2D direction(directionX, directionY);
						NormalizeVector(direction, direction);
						forces.AddForce(direction, magnitude, lifetime);
					}

					// Remove Component
					if (ImGui::Button("Remove Forces"))
					{
						gameObjectManager.RemoveComponent<Engine::ForcesComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "TextComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TextComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockText ? "Locked##Text" : "Unlocked##Text"))
					{
						objectData.lockText = !objectData.lockText;
						if (objectData.lockText == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::TextComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TextComponent& text =
						gameObjectManager.GetComponent<Engine::TextComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockText);

					// Text
					ImGui::Text("Text:");
					ImGui::Text("Current Font:");
					// Current Font
					int currentFontIndex = -1;
					// Get font names from asset manager
					static std::vector<char const*> fontNames;
					static size_t fontNameCount = 0;
					if (fontNameCount != gameEngine_.GetAssetManager().GetAllFonts().size())
					{
						fontNameCount = 0;
						fontNames.clear();
						for (auto& [name, loader] : gameEngine_.GetAssetManager().GetAllFonts())
						{
							fontNames.push_back(name.c_str());
							++fontNameCount;
						}
					}

					for (int x = 0; x < fontNames.size(); ++x)
					{
						if (fontNames[x] == text.fontName)
						{
							currentFontIndex = x;
							break;
						}
					}
					if (ImGui::Combo("##TextFont", &currentFontIndex,
						fontNames.data(), static_cast<int>(fontNames.size())))
					{
						text.fontName = fontNames[currentFontIndex];
					}

					ImGui::Text("Font Size:");
					ImGui::InputFloat("##FontSize", &text.fontSize);

					// Text Content
					ImGui::Text("Text Content:");
					ImGui::InputText("##TextContent", &text.textContent);

					// Text Color
					ImGui::Text("Text Color:");
					ImGui::InputFloat4("##TextColor", text.textColor);

					// Text Alignment
					ImGui::Text("Text Alignment:");
					int currentTextAlignment = static_cast<int>(text.textAlignment);
					static std::vector<char const*> textAlignmentList = {
						"TopLeft",
						"TopRight",
						"Center",
						"BottomLeft",
						"BottomRight",
						"MiddleLeft",
						"MiddleRight" };

					if (ImGui::Combo("##TextAlignment", &currentTextAlignment,
						textAlignmentList.data(), static_cast<int>(textAlignmentList.size())))
					{
						text.textAlignment = static_cast<Engine::TextAlignment>(currentTextAlignment);
					}

					// Remove Component
					if (ImGui::Button("Remove Text"))
					{
						gameObjectManager.RemoveComponent<Engine::TextComponent>(selectedIdentifier_);
					}

					ImGui::EndDisabled();
				}
			}
			else if (component == "AIComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::AIComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (objectData.isPrefabInstance == true)
				{
					if (ImGui::Button(objectData.lockAI ? "Locked##AI" : "Unlocked##AI"))
					{
						objectData.lockAI = !objectData.lockAI;
						if (objectData.lockAI == true)
						{
							gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::AIComponent>(
								selectedIdentifier_,
								gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
						}
					}
					ImGui::SameLine();
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::AIComponent& ai =
						gameObjectManager.GetComponent<Engine::AIComponent>(selectedIdentifier_);

					ImGui::BeginDisabled(objectData.lockAI);

					// AI
					ImGui::Text("AI:");
					int currentStateIndex = static_cast<int>(ai.currentState);
					static std::vector<char const*> stateList = { "Roam", "Attack" };
					if (ImGui::Combo("##State", &currentStateIndex,
						stateList.data(), static_cast<int>(stateList.size())))
					{
						ai.currentState = static_cast<Engine::AIState>(currentStateIndex);
					}

					// Remove Component
					if (ImGui::Button("Remove AI"))
					{
						gameObjectManager.RemoveComponent<Engine::AIComponent>(selectedIdentifier_);
					}


					ImGui::EndDisabled();
				}
			}
			//else if (component == "CameraComponent")
			//{
			//	if (gameObjectManager.IsComponentActive<Engine::CameraComponent>(selectedIdentifier_) == false)
			//	{
			//		continue;
			//	}
			//
			//	if (objectData.isPrefabInstance == true)
			//	{
			//		if (ImGui::Button(objectData.lockCamera ? "Locked##Camera" : "Unlocked##Camera"))
			//		{
			//			objectData.lockCamera = !objectData.lockCamera;
			//			if (objectData.lockCamera == true)
			//			{
			//				gameEngine_.GetComponentManager().CopySpecificComponentAtIndex<Engine::CameraComponent>(
			//					selectedIdentifier_,
			//					gameEngine_.GetGameObjectManager().GetPrefabIdentifier(objectData.prefabName));
			//			}
			//		}
			//		ImGui::SameLine();
			//	}
			//
			//	if (ImGui::CollapsingHeader(component.c_str()))
			//	{
			//		Engine::CameraComponent& camera =
			//			gameObjectManager.GetComponent<Engine::CameraComponent>(selectedIdentifier_);
			//
			//		ImGui::BeginDisabled(objectData.lockCamera);
			//
			//		// Camera
			//		ImGui::Text("Camera:");
			//
			//		// Remove Component
			//		if (ImGui::Button("Remove Camera"))
			//		{
			//			gameObjectManager.RemoveComponent<Engine::CameraComponent>(selectedIdentifier_);
			//		}
			//
			//		ImGui::EndDisabled();
			//	}
			//}
		}

		if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) &&
			ImGui::IsWindowHovered(ImGuiBackendFlags_None))
		{
			ImGui::OpenPopup("Component Menu");
		}

		if (ImGui::BeginPopup("Component Menu"))
		{
			// Header
			ImGui::Text("Component Menu");

			ImGui::Separator();

			// Add Transform Component
			if (gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Transform"))
				{
					gameObjectManager.AddComponent<Engine::TransformComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup(); // Close the popup after action
				}
			}

			// Add Physics Component
			if (gameObjectManager.IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Physics"))
				{
					gameObjectManager.AddComponent<Engine::PhysicsComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Collision Component
			if (gameObjectManager.IsComponentActive<Engine::CollisionComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Collision"))
				{
					gameObjectManager.AddComponent<Engine::CollisionComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Texture Component 
			if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false &&
				gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Texture"))
				{
					gameObjectManager.AddComponent<Engine::TextureComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Color Component
			if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false &&
				gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Color"))
				{
					gameObjectManager.AddComponent<Engine::ColorComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Particle Component
			if (gameObjectManager.IsComponentActive<Engine::ParticleComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Particle"))
				{
					gameObjectManager.AddComponent<Engine::ParticleComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Light Component
			if (gameObjectManager.IsComponentActive<Engine::LightComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Light"))
				{
					gameObjectManager.AddComponent<Engine::LightComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Logic Component
			if (gameObjectManager.IsComponentActive<Engine::LogicComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Logic"))
				{
					gameObjectManager.AddComponent<Engine::LogicComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Data Component
			if (gameObjectManager.IsComponentActive<Engine::DataComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Data"))
				{
					gameObjectManager.AddComponent<Engine::DataComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Camera Component
			if (gameObjectManager.IsComponentActive<Engine::CameraComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Camera"))
				{
					gameObjectManager.AddComponent<Engine::CameraComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Animation Component
			if (gameObjectManager.IsComponentActive<Engine::AnimationComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Animation"))
				{
					gameObjectManager.AddComponent<Engine::AnimationComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Audio Component
			if (gameObjectManager.IsComponentActive<Engine::AudioComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Audio"))
				{
					gameObjectManager.AddComponent<Engine::AudioComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Timer Component
			if (gameObjectManager.IsComponentActive<Engine::TimerComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Timer"))
				{
					gameObjectManager.AddComponent<Engine::TimerComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Forces Component
			if (gameObjectManager.IsComponentActive<Engine::ForcesComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Forces"))
				{
					gameObjectManager.AddComponent<Engine::ForcesComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add Text Component
			if (gameObjectManager.IsComponentActive<Engine::TextComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Text"))
				{
					gameObjectManager.AddComponent<Engine::TextComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			// Add AI Component
			if (gameObjectManager.IsComponentActive<Engine::AIComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add AI"))
				{
					gameObjectManager.AddComponent<Engine::AIComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			ImGui::EndPopup();
		}

		// These inputs are required to make a change to any data
		// Used to record any possible change if any
		if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) ||
			ImGui::IsMouseReleased(ImGuiMouseButton_Left) ||
			ImGui::IsKeyPressed(ImGuiKey_Enter))
		{
			changeHistory_.RecordState(selectedIdentifier_);
		}
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawSceneView()
{
	// Start of GUI
	ImGui::Begin("Scene View", nullptr, CustomWindowFlags_Default |
		ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

	// Zoom in and out editor camera
	if (ImGui::IsWindowFocused())
	{
		static float defaultScrollSpeed = 200.0f;
		static float defaultMoveSpeed = 100.0f;
		float scrollSpeed = defaultScrollSpeed * ImGui::GetIO().DeltaTime;
		float moveSpeed = defaultMoveSpeed * ImGui::GetIO().DeltaTime;

		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_1)) currentGizmoSelected_ = GizmoType::Translation;
		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_2)) currentGizmoSelected_ = GizmoType::Rotation;
		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_3)) currentGizmoSelected_ = GizmoType::Scaling;
		if (ImGui::GetIO().MouseWheel != 0.0f) gameEngine_.GetCameraManager().editorCamera.height += ImGui::GetIO().MouseWheel * scrollSpeed * 50.0f;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_W)) gameEngine_.GetCameraManager().editorCamera.position.y -= moveSpeed;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_A)) gameEngine_.GetCameraManager().editorCamera.position.x -= moveSpeed;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_S)) gameEngine_.GetCameraManager().editorCamera.position.y += moveSpeed;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_D)) gameEngine_.GetCameraManager().editorCamera.position.x += moveSpeed;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_Q)) gameEngine_.GetCameraManager().editorCamera.height -= scrollSpeed;
		if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_E)) gameEngine_.GetCameraManager().editorCamera.height += scrollSpeed;

		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_UpArrow))
		{
			defaultMoveSpeed += 50.0f;
			defaultMoveSpeed = std::clamp(defaultMoveSpeed, 50.0f, 1000.0f);
			Window::Console::Log("Camera Move Speed: " + std::to_string(defaultMoveSpeed));
		}

		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_DownArrow))
		{
			defaultMoveSpeed -= 50.0f;
			defaultMoveSpeed = std::clamp(defaultMoveSpeed, 50.0f, 1000.0f);
			Window::Console::Log("Camera Move Speed: " + std::to_string(defaultMoveSpeed));
		}

		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_LeftArrow))
		{
			defaultScrollSpeed -= 50.0f;
			defaultScrollSpeed = std::clamp(defaultScrollSpeed, 50.0f, 1000.0f);
			Window::Console::Log("Camera Scroll Speed: " + std::to_string(defaultScrollSpeed));
		}

		if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_RightArrow))
		{
			defaultScrollSpeed += 50.0f;
			defaultScrollSpeed = std::clamp(defaultScrollSpeed, 50.0f, 1000.0f);
			Window::Console::Log("Camera Scroll Speed: " + std::to_string(defaultScrollSpeed));
		}
	}

	// Window Size for Scene View Render
	ImVec2 availableSize = ImGui::GetContentRegionAvail();

	auto& editorCamera = gameEngine_.GetCameraManager().editorCamera;
	gameEngine_.GetCameraManager().CalculateEditorCameraWorldToNDCTransform();

	float newWidth = availableSize.x;
	float newHeight = availableSize.x / static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	if (newHeight > availableSize.y)
	{
		newHeight = availableSize.y;
		newWidth = availableSize.y * static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	}
	ImVec2 windowSize(newWidth, newHeight);

	// Get camera offsets if any
	// calculates camera offset to center
	float cameraScale = static_cast<float>(editorCamera.height) / Window::GLFWApplication::windowDefaultHeight;
	ImVec2 cameraOffset{};
	cameraOffset.x = editorCamera.position.x - Window::GLFWApplication::windowWidth / 2.0f / cameraScale;
	cameraOffset.y = editorCamera.position.y - Window::GLFWApplication::windowHeight / 2.0f / cameraScale;

	// Position of image from the top left
	ImVec2 imagePosition = ImGui::GetCursorScreenPos();

	// Render Scene View
	ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(gameViewBuffer_.GetTexture())),
		ImVec2(windowSize.x, windowSize.y), ImVec2(0, 1), ImVec2(1, 0));

	// Position Gizmo
	bool validObjectFlag = false;

	// Check if object selected is active and valid
	for (size_t gameObject : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
	{
		if (gameObject == selectedIdentifier_)
		{
			if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_Delete))
			{
				changeHistory_.RecordState(selectedIdentifier_, Editor::ChangeType::DestroyGameObject);

				// special key to delete the game object
				gameEngine_.GetGameObjectManager().DestroyGameObject(selectedIdentifier_);
				selectedIdentifier_ = SIZE_MAX;
				break;
			}
			
			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(gameObject))
			{
				std::vector<size_t> gameObjectList = gameEngine_.GetGameObjectManager().GetAllGameObjectsFromActiveLayers();
				validObjectFlag = std::binary_search(gameObjectList.begin(), gameObjectList.end(), gameObject);
				break;
			}
		}
	}

	if (validObjectFlag == true)
	{
		// Using draw list to draw gizmo
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		// Calculate position of object in the scene view
		// Game Coords -> Normalised Coords -> Scene View Coords
		Engine::TransformComponent& transformComponent =
			gameEngine_.GetGameObjectManager().GetComponent<Engine::TransformComponent>(selectedIdentifier_);

		ImVec2 normalisedPosition = ImVec2(
			(transformComponent.position.x - cameraOffset.x) / Window::GLFWApplication::windowWidth * cameraScale,
			(transformComponent.position.y - cameraOffset.y) / Window::GLFWApplication::windowHeight * cameraScale);
		ImVec2 scenePosition = ImVec2(
			normalisedPosition.x * windowSize.x + imagePosition.x,
			normalisedPosition.y * windowSize.y + imagePosition.y);

		ImVec2 normalisedScale = ImVec2
		(transformComponent.scale.x * cameraScale / (Window::GLFWApplication::windowHeight *
			static_cast<float>(Window::GLFWApplication::windowAspectRatio)),
			transformComponent.scale.y * cameraScale / Window::GLFWApplication::windowHeight);

		ImVec2 sceneScale = ImVec2(
			normalisedScale.x * windowSize.x,
			normalisedScale.y * windowSize.y);

		static bool isDraggingXAxis = false;
		static bool isDraggingYAxis = false;

		// Arrow params
		float arrowLength = 50.0f;
		float arrowThickness = 3.0f;
		float arrowDragBuffer = 30.0f;
		float outlineThickness = 2.0f;

		ImU32 outlineColor = IM_COL32(255, 255, 255, 255); // white
		ImU32 colorXAxis = IM_COL32(255, 0, 0, 255); // red
		ImU32 colorYAxis = IM_COL32(0, 255, 0, 255); // green

		// Object outline
		ImVec2 topLeft(scenePosition.x - (sceneScale.x / 2), scenePosition.y - (sceneScale.y / 2));
		ImVec2 topRight(scenePosition.x + (sceneScale.x / 2), scenePosition.y - (sceneScale.y / 2));
		ImVec2 bottomLeft(scenePosition.x - (sceneScale.x / 2), scenePosition.y + (sceneScale.y / 2));
		ImVec2 bottomRight(scenePosition.x + (sceneScale.x / 2), scenePosition.y + (sceneScale.y / 2));
		float rotationAngle = -transformComponent.rotation * (PI / 180.0f);

		// lambda to apply rotation
		// this will only affect the box drawn by the gui
		// note that the invisible button cannot be rotated so hitbox may be weird at times
		auto rotatePoint = [rotationAngle, scenePosition](ImVec2 point) -> ImVec2
			{
				float dx = point.x - scenePosition.x;
				float dy = point.y - scenePosition.y;
				float newX = dx * cos(rotationAngle) - dy * sin(rotationAngle) + scenePosition.x;
				float newY = dx * sin(rotationAngle) + dy * cos(rotationAngle) + scenePosition.y;
				return ImVec2(newX, newY);
			};

		// apply rotation to points
		topLeft = rotatePoint(topLeft);
		topRight = rotatePoint(topRight);
		bottomLeft = rotatePoint(bottomLeft);
		bottomRight = rotatePoint(bottomRight);

		drawList->AddLine(topLeft, topRight, outlineColor, outlineThickness);
		drawList->AddLine(topRight, bottomRight, outlineColor, outlineThickness);
		drawList->AddLine(bottomRight, bottomLeft, outlineColor, outlineThickness);
		drawList->AddLine(bottomLeft, topLeft, outlineColor, outlineThickness);

		// check if position is modifable
		if (gameEngine_.GetGameObjectManager().GetObjectData(selectedIdentifier_).lockTransform == false)
		{
			switch (currentGizmoSelected_)
			{
			case GizmoType::Translation:
			{
				// Middle
				float circleRadius = 10.0f;
				ImVec2 circleCenter = scenePosition;

				drawList->AddCircleFilled(circleCenter, circleRadius, IM_COL32(200, 200, 200, 255));

				ImGui::SetCursorScreenPos(ImVec2(circleCenter.x - circleRadius, circleCenter.y - circleRadius));
				ImGui::InvisibleButton("CenterPosition", ImVec2(circleRadius * 2.0f, circleRadius * 2.0f));

				if (ImGui::IsItemHovered() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
				{
					isDraggingXAxis = isDraggingYAxis = true;
				}

				// X Axis		
				ImVec2 arrowEndXAxis = ImVec2(scenePosition.x + arrowLength, scenePosition.y);

				ImGui::SetCursorScreenPos(ImVec2(scenePosition.x - (arrowDragBuffer / 2.0f),
					scenePosition.y - (arrowDragBuffer / 2.0f)));
				ImGui::InvisibleButton("XAxisPosition", ImVec2(arrowLength + arrowDragBuffer, arrowDragBuffer));
				if (ImGui::IsItemHovered())
				{
					if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
					{
						isDraggingXAxis = true;
					}
				}

				drawList->AddLine(scenePosition, arrowEndXAxis, colorXAxis, arrowThickness);
				drawList->AddTriangleFilled(
					ImVec2(arrowEndXAxis.x, arrowEndXAxis.y - 5),
					ImVec2(arrowEndXAxis.x, arrowEndXAxis.y + 5),
					ImVec2(arrowEndXAxis.x + 10, arrowEndXAxis.y),
					colorXAxis
				);

				// Draw Y-axis arrow
				ImVec2 arrowEndYAxis = ImVec2(scenePosition.x, scenePosition.y - arrowLength);

				ImGui::SetCursorScreenPos(ImVec2(scenePosition.x - (arrowDragBuffer / 2.0f),
					scenePosition.y - arrowLength - (arrowDragBuffer / 2.0f)));
				ImGui::InvisibleButton("YAxisPosition", ImVec2(arrowDragBuffer, arrowDragBuffer + arrowLength));
				if (ImGui::IsItemHovered())
				{
					if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
					{
						isDraggingYAxis = true;
					}
				}

				drawList->AddLine(scenePosition, arrowEndYAxis, colorYAxis, arrowThickness);
				drawList->AddTriangleFilled(
					ImVec2(arrowEndYAxis.x - 5, arrowEndYAxis.y),
					ImVec2(arrowEndYAxis.x + 5, arrowEndYAxis.y),
					ImVec2(arrowEndYAxis.x, arrowEndYAxis.y - 10),
					colorYAxis
				);

				if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
				{
					isDraggingXAxis = isDraggingYAxis = false;
					currentGridChange_.SetZero();
				}

				if (isDraggingXAxis || isDraggingYAxis)
				{
					ImVec2 mouseDelta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);
					Vector2D scaledDelta = Vector2D(
						mouseDelta.x * (Window::GLFWApplication::windowWidth / windowSize.x / cameraScale),
						mouseDelta.y * (Window::GLFWApplication::windowHeight / windowSize.y / cameraScale)
					);

					// If snapping is enabled
					if (currentGridSnapValue_ > 0)
					{
						// Snap for X-axis
						if (isDraggingXAxis)
						{
							currentGridChange_.x += scaledDelta.x;
							if (fabs(currentGridChange_.x) >= currentGridSnapValue_)
							{
								int snapStepsX = static_cast<int>(currentGridChange_.x / currentGridSnapValue_);
								transformComponent.position.x += snapStepsX * currentGridSnapValue_;
								currentGridChange_.x -= snapStepsX * currentGridSnapValue_;
							}
						}

						// Snap for Y-axis
						if (isDraggingYAxis)
						{
							currentGridChange_.y += scaledDelta.y;
							if (fabs(currentGridChange_.y) >= currentGridSnapValue_)
							{
								int snapStepsY = static_cast<int>(currentGridChange_.y / currentGridSnapValue_);
								transformComponent.position.y += snapStepsY * currentGridSnapValue_;
								currentGridChange_.y -= snapStepsY * currentGridSnapValue_;
							}
						}
					}
					else
					{
						if (isDraggingXAxis)
						{
							transformComponent.position.x += scaledDelta.x;
						}

						if (isDraggingYAxis)
						{
							transformComponent.position.y += scaledDelta.y;
						}
					}

					ImGui::ResetMouseDragDelta(ImGuiMouseButton_Left);
				}
				break;
			}
			case GizmoType::Rotation:
			{
				float innerCircleRadius = 10.0f;
				ImVec2 circleCenter = scenePosition;

				// circle to represent hitbox
				drawList->AddCircleFilled(circleCenter, innerCircleRadius, IM_COL32(200, 200, 200, 255));
				drawList->AddCircle(circleCenter, arrowLength, IM_COL32(200, 200, 200, 255));

				ImGui::SetCursorScreenPos(ImVec2(circleCenter.x - arrowLength,
					circleCenter.y - arrowLength));
				ImGui::InvisibleButton("CenterPosition", ImVec2(arrowLength * 2.0f, arrowLength * 2.0f));

				// indicator for the rotation
				float angleRad = -transformComponent.rotation * (PI / 180.0f);
				ImVec2 arrowEnd = ImVec2(
					circleCenter.x + arrowLength * cos(angleRad),
					circleCenter.y + arrowLength * sin(angleRad)
				);
				drawList->AddLine(circleCenter, arrowEnd, IM_COL32(255, 0, 0, 255), arrowThickness);

				ImVec2 arrowLeft = ImVec2(
					arrowEnd.x - 10 * cos(angleRad + PI / 6),
					arrowEnd.y - 10 * sin(angleRad + PI / 6)
				);
				ImVec2 arrowRight = ImVec2(
					arrowEnd.x - 10 * cos(angleRad - PI / 6),
					arrowEnd.y - 10 * sin(angleRad - PI / 6)
				);
				drawList->AddTriangleFilled(arrowEnd, arrowLeft, arrowRight, IM_COL32(255, 0, 0, 255));


				if (ImGui::IsItemHovered())
				{
					if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
					{
						ImVec2 mousePos = ImGui::GetMousePos();
						ImVec2 delta = ImVec2(mousePos.x - circleCenter.x,
							mousePos.y - circleCenter.y);
						float angle = atan2(delta.y, delta.x);
						transformComponent.rotation = -angle * (180.0f / PI);
					}
				}
				break;
			}
			case GizmoType::Scaling:
			{
				// Middle
				float circleRadius = 10.0f;
				ImVec2 circleCenter = scenePosition;

				drawList->AddCircleFilled(circleCenter, circleRadius, IM_COL32(200, 200, 200, 255));

				ImGui::SetCursorScreenPos(ImVec2(circleCenter.x - circleRadius, circleCenter.y - circleRadius));
				ImGui::InvisibleButton("CenterPosition", ImVec2(circleRadius * 2.0f, circleRadius * 2.0f));

				if (ImGui::IsItemHovered() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
				{
					isDraggingXAxis = isDraggingYAxis = true;
				}

				// X Axis		
				ImVec2 arrowEndXAxis = ImVec2(scenePosition.x + arrowLength, scenePosition.y);
				float quadSize = 10.0f;

				ImGui::SetCursorScreenPos(ImVec2(scenePosition.x - (arrowDragBuffer / 2.0f),
					scenePosition.y - (arrowDragBuffer / 2.0f)));
				ImGui::InvisibleButton("XAxisScale", ImVec2(arrowLength + arrowDragBuffer, arrowDragBuffer));
				if (ImGui::IsItemHovered())
				{
					if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
					{
						isDraggingXAxis = true;
					}
				}

				drawList->AddLine(scenePosition, arrowEndXAxis, colorXAxis, arrowThickness);
				drawList->AddQuadFilled(
					ImVec2(arrowEndXAxis.x, arrowEndXAxis.y - (quadSize / 2)),
					ImVec2(arrowEndXAxis.x + quadSize, arrowEndXAxis.y - (quadSize / 2)),
					ImVec2(arrowEndXAxis.x + quadSize, arrowEndXAxis.y + (quadSize / 2)),
					ImVec2(arrowEndXAxis.x, arrowEndXAxis.y + (quadSize / 2)),
					colorXAxis);

				// Draw Y-axis arrow
				ImVec2 arrowEndYAxis = ImVec2(scenePosition.x, scenePosition.y - arrowLength);

				ImGui::SetCursorScreenPos(ImVec2(scenePosition.x - (arrowDragBuffer / 2.0f),
					scenePosition.y - arrowLength - (arrowDragBuffer / 2.0f)));
				ImGui::InvisibleButton("YAxisScale", ImVec2(arrowDragBuffer, arrowDragBuffer + arrowLength));
				if (ImGui::IsItemHovered())
				{
					if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
					{
						isDraggingYAxis = true;
					}
				}

				drawList->AddLine(scenePosition, arrowEndYAxis, colorYAxis, arrowThickness);
				drawList->AddQuadFilled(
					ImVec2(arrowEndYAxis.x - (quadSize / 2), arrowEndYAxis.y),
					ImVec2(arrowEndYAxis.x + (quadSize / 2), arrowEndYAxis.y),
					ImVec2(arrowEndYAxis.x + (quadSize / 2), arrowEndYAxis.y - quadSize),
					ImVec2(arrowEndYAxis.x - (quadSize / 2), arrowEndYAxis.y - quadSize),
					colorYAxis);

				if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
				{
					isDraggingXAxis = isDraggingYAxis = false;
					currentGridChange_.SetZero();
				}

				if (isDraggingXAxis || isDraggingYAxis)
				{
					ImVec2 mouseDelta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);

					// If snapping is enabled
					if (currentGridSnapValue_ > 0)
					{
						// Snap for X-axis
						if (isDraggingXAxis)
						{
							currentGridChange_.x += mouseDelta.x;
							if (fabs(currentGridChange_.x) >= currentGridSnapValue_)
							{
								float initialAspectRatio = transformComponent.scale.x / transformComponent.scale.y;
								int snapStepsX = static_cast<int>(currentGridChange_.x / currentGridSnapValue_);
								transformComponent.scale.x += snapStepsX * currentGridSnapValue_;
								currentGridChange_.x -= snapStepsX * currentGridSnapValue_;

								if (isDraggingYAxis)
								{
									// follows aspect ratio for uniform scaling
									transformComponent.scale.y = transformComponent.scale.x
										/ initialAspectRatio;
								}
							}
						}
						// Snap for Y-axis
						else if (isDraggingYAxis)
						{
							currentGridChange_.y += mouseDelta.y;
							if (fabs(currentGridChange_.y) >= currentGridSnapValue_)
							{
								int snapStepsY = static_cast<int>(currentGridChange_.y / currentGridSnapValue_);
								transformComponent.scale.y += snapStepsY * currentGridSnapValue_;
								currentGridChange_.y -= snapStepsY * currentGridSnapValue_;
							}
						}
					}
					else
					{
						if (isDraggingXAxis)
						{
							float initialAspectRatio = transformComponent.scale.x / transformComponent.scale.y;
							transformComponent.scale.x += mouseDelta.x;

							if (isDraggingYAxis)
							{
								// follows aspect ratio for uniform scaling
								transformComponent.scale.y = transformComponent.scale.x
									/ initialAspectRatio;
							}
						}
						else if (isDraggingYAxis)
						{
							transformComponent.scale.y -= mouseDelta.y;
						}
					}

					ImGui::ResetMouseDragDelta(ImGuiMouseButton_Left);
				}
				break;
			}
			}
		}
	}

	// Clickable object to change selected identifier
	// Doing it in reverse to ensure the buttons are stacked from the front to the back
	auto const& activeGameObjects = gameEngine_.GetGameObjectManager().GetAllGameObjectsFromActiveLayers();
	for (size_t x = activeGameObjects.size(); x > 0; --x)
	{
		size_t gameObject = activeGameObjects[x - 1];
		if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(gameObject) == false)
			continue;

		Engine::TransformComponent& transformComponent =
			gameEngine_.GetGameObjectManager().GetComponent<Engine::TransformComponent>(gameObject);

		// scale cannot be 0
		if (transformComponent.scale.x == 0 || transformComponent.scale.y == 0 || cameraScale == 0) continue;

		ImVec2 normalisedScale = ImVec2(transformComponent.scale.x * cameraScale / (Window::GLFWApplication::windowHeight *
			static_cast<float>(Window::GLFWApplication::windowAspectRatio)),
			transformComponent.scale.y * cameraScale / Window::GLFWApplication::windowHeight);
		ImVec2 sceneScale = ImVec2(
			normalisedScale.x * windowSize.x,
			normalisedScale.y * windowSize.y);

		ImVec2 normalisedPosition = ImVec2(
			(transformComponent.position.x - cameraOffset.x) / Window::GLFWApplication::windowWidth * cameraScale,
			(transformComponent.position.y - cameraOffset.y) / Window::GLFWApplication::windowHeight * cameraScale);
		ImVec2 scenePosition = ImVec2(
			normalisedPosition.x * windowSize.x + imagePosition.x - (sceneScale.x / 2.0f),
			normalisedPosition.y * windowSize.y + imagePosition.y - (sceneScale.y / 2.0f));

		ImGui::SetCursorScreenPos(scenePosition);
		std::string buttonName = "ObjectButton##" + std::to_string(gameObject);
		if (ImGui::InvisibleButton(buttonName.c_str(), sceneScale))
		{
			if (selectedIdentifier_ == gameObject)
			{
				selectedIdentifier_ = SIZE_MAX;
			}
			else
			{
				selectedIdentifier_ = gameObject;
			}
		}
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawGameView()
{
	// Start of GUI
	ImGui::Begin("Game View", nullptr, CustomWindowFlags_MenuBar);

	// Window Size for Game Render
	ImVec2 availableSize = ImGui::GetContentRegionAvail();
	float newWidth = availableSize.x;
	float newHeight = availableSize.x / static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	if (newHeight > availableSize.y)
	{
		newHeight = availableSize.y;
		newWidth = availableSize.y * static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	}
	ImVec2 windowSize(newWidth, newHeight);

	// Render Game View
	ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(gameViewBuffer_.GetTexture())),
		ImVec2(windowSize.x, windowSize.y), ImVec2(0, 1), ImVec2(1, 0));

	// Faded Overlay when the game view is paused or stopped
	if (gameEngine_.GetSceneManager().GetCurrentGameState() != Engine::GameState::Playing)
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		ImVec2 overlayPosition = ImGui::GetWindowPos();
		ImVec2 overlaySize = ImGui::GetWindowSize();

		drawList->AddRectFilled(overlayPosition,
			ImVec2(overlayPosition.x + overlaySize.x, overlayPosition.y + overlaySize.y),
			IM_COL32(0, 0, 0, 200));

		std::string textOverlay = (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Paused)
			? "Game Paused" : "Game Stopped";

		ImGui::SetCursorPos(ImVec2(overlaySize.x * 0.5f - ImGui::CalcTextSize(textOverlay.c_str()).x * 0.5f,
			overlaySize.y * 0.5f - ImGui::CalcTextSize(textOverlay.c_str()).y * 0.5f));
		ImGui::Text(textOverlay.c_str());
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawConsole()
{
	// Start of GUI
	ImGui::Begin("Console", NULL, CustomWindowFlags_Default);

	// Menu Option to Clear Logs
	if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) &&
		ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows))
	{
		ImGui::OpenPopup("Clear Logs Menu");
	}

	if (ImGui::BeginPopup("Clear Logs Menu"))
	{
		if (ImGui::MenuItem("Clear Logs"))
		{
			Window::Console::ClearLogs();
		}
		ImGui::EndPopup();
	}

	// Console Output
	ImGui::BeginChild("Console Output", ImVec2(0, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
	for (std::string const& message : Window::Console::GetLogs())
	{
		ImGui::Text("%s", message.c_str());
	}

	float scrollY = ImGui::GetScrollY();
	float scrollMaxY = ImGui::GetScrollMaxY();
	if (scrollY >= scrollMaxY - 10.0f)
	{
		ImGui::SetScrollHereY(1.0f);
	}

	ImGui::EndChild();

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawDiagonostic()
{
	static bool kb{ false };
	char format[50];
	std::string str{};

	ImGui::Begin("Diagnostics", NULL, CustomWindowFlags_Default);
	ImGui::BeginTabBar("Diagnostics");

	ImGuiIO& io = ImGui::GetIO();
	static float timer{};
	static float framerate{};
	static float frametime{};
	timer += io.DeltaTime;

	if (timer > 1.0f)
	{
		framerate = io.Framerate;
		frametime = 1000.0f / framerate;
		timer = 0.0f;
	}

	if (ImGui::BeginTabItem("FPS"))
	{

		ImGui::Text("Editor FPS: %.1f", framerate);
		ImGui::Spacing();

		ImGui::Text("Editor Frame Time: %.3f ms", frametime);
		ImGui::Spacing();

		if (Window::GLFWApplication::fps != .0f)
		{
			ImGui::Text("Simulation FPS: %.1f", Window::GLFWApplication::fps);
			ImGui::Spacing();

			ImGui::Text("Simulation Frame Time: %.3f ms", 1000.0f / Window::GLFWApplication::fps);
			ImGui::Spacing();
		}
		else
		{
			ImGui::Text("Simulation FPS: Not Started");
			ImGui::Spacing();

			ImGui::Text("Simulation Frame Time: Not Started");
			ImGui::Spacing();
		}

		ImGui::EndTabItem();
	}

	if (ImGui::BeginTabItem("Memory"))
	{

		if (ImGui::Button("Display In Bytes"))
		{
			kb = false;
		}

		ImGui::SameLine();

		if (ImGui::Button("Display In KBytes"))
		{
			kb = true;
		}

		ImGui::Text("Object Count: %d", gameEngine_.GetGameObjectManager().GetAllActiveGameObjects().size());
		ImGui::Spacing();
		size_t totalMemory = gameEngine_.GetComponentManager().GetTotalAllocation();

		if (kb)
		{
			ImGui::Text("Memory Allocated for Components: %zu KBytes", totalMemory / 1024);
			ImGui::Spacing();
		}
		else
		{
			ImGui::Text("Memory Allocated for Components: %zu Bytes", totalMemory);
			ImGui::Spacing();
		}

		for (size_t identifier : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
		{
			size_t memory{};

			;
			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(identifier))
			{
				memory += sizeof(Engine::TransformComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::PhysicsComponent>(identifier))
			{
				memory += sizeof(Engine::PhysicsComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::CollisionComponent>(identifier))
			{
				memory += sizeof(Engine::CollisionComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::LogicComponent>(identifier))
			{
				memory += sizeof(Engine::LogicComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::DataComponent>(identifier))
			{
				memory += sizeof(Engine::DataComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TimerComponent>(identifier))
			{
				memory += sizeof(Engine::TimerComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AnimationComponent>(identifier))
			{
				memory += sizeof(Engine::AnimationComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::CameraComponent>(identifier))
			{
				memory += sizeof(Engine::CameraComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AudioComponent>(identifier))
			{
				memory += sizeof(Engine::AudioComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TextureComponent>(identifier))
			{
				memory += sizeof(Engine::TextureComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ParticleComponent>(identifier))
			{
				memory += sizeof(Engine::ParticleComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::LightComponent>(identifier))
			{
				memory += sizeof(Engine::LightComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ColorComponent>(identifier))
			{
				memory += sizeof(Engine::ColorComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::ForcesComponent>(identifier))
			{
				memory += sizeof(Engine::ForcesComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TextComponent>(identifier))
			{
				memory += sizeof(Engine::TextComponent);
			}

			if (gameEngine_.GetGameObjectManager().IsComponentActive<Engine::AIComponent>(identifier))
			{
				memory += sizeof(Engine::AIComponent);
			}

			std::string objectName = gameEngine_.GetGameObjectManager().GetObjectName(identifier);

			if (kb)
			{
				std::snprintf(format, sizeof(format), "%s (ID: %zu): %.3f KBytes", objectName.c_str(), identifier, (memory / 1024.0));
				str = std::string(format);
				ImGui::TextUnformatted(str.c_str());
				ImGui::Spacing();
			}
			else
			{
				std::snprintf(format, sizeof(format), "%s (ID: %zu): %zu Bytes", objectName.c_str(), identifier, memory);
				str = std::string(format);
				ImGui::TextUnformatted(str.c_str());
				ImGui::Spacing();
			}

		}

		ImGui::EndTabItem();
	}

	if (ImGui::BeginTabItem("Draw Calls"))
	{
		ImGui::Text("Total Draw Calls: %d Calls", gameEngine_.GetGraphicsManager().drawCallCount);
		ImGui::Spacing();

		ImGui::Text("Texture Draw Calls: %d Calls", gameEngine_.GetGraphicsManager().drawCallTextureCount);
		ImGui::Spacing();

		ImGui::Text("Color Draw Calls: %d Calls", gameEngine_.GetGraphicsManager().drawCallColorCount);
		ImGui::Spacing();

		ImGui::Text("Text Draw Calls: %d Calls", gameEngine_.GetGraphicsManager().drawCallTextCount);
		ImGui::Spacing();

		ImGui::EndTabItem();
	}

	ImGui::EndTabBar();

	if (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Playing)
	{
		gameEngine_.GetPerformanceViewer().resetCalled = false;
	}

	if ((gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Stopped ||
		gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Paused) &&
		!gameEngine_.GetPerformanceViewer().resetCalled)
	{
		gameEngine_.GetPerformanceViewer().ResetContainers();
		gameEngine_.GetPerformanceViewer().resetCalled = true;
	}

	gameEngine_.GetPerformanceViewer().DrawPerformanceViewer();

	ImGui::End();
}

int Editor::GameEditor::FileNameFilter(ImGuiInputTextCallbackData* data)
{
	// Valid characters
	if (std::isalnum(data->EventChar) ||
		data->EventChar == '_' ||
		data->EventChar == '-' ||
		data->EventChar == '.')
	{
		return 0;
	}
	return 1;
}