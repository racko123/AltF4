/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_editor.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains defintions of core editor for the custom engine.
\log		11/10/24 - Create file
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
		if (ImGui::BeginMenu("Style"))
		{
			if (ImGui::MenuItem("Classic"))
			{
				ImGui::StyleColorsClassic();
			}

			if (ImGui::MenuItem("Light"))
			{
				ImGui::StyleColorsLight();
			}

			if (ImGui::MenuItem("Dark"))
			{
				ImGui::StyleColorsDark();
			}

			if (ImGui::MenuItem("Soft Light"))
			{
				ImGui::StyleColorsLight();
				ImGuiStyle& style = ImGui::GetStyle();
				ImVec4* colors = style.Colors;
				colors[ImGuiCol_WindowBg] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
				colors[ImGuiCol_TitleBg] = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
				colors[ImGuiCol_TitleBgActive] = ImVec4(0.8f, 0.8f, 0.8f, 1.0f);
				colors[ImGuiCol_Button] = ImVec4(0.6f, 0.8f, 0.6f, 1.0f);
				colors[ImGuiCol_ButtonHovered] = ImVec4(0.7f, 0.9f, 0.7f, 1.0f);
				colors[ImGuiCol_ButtonActive] = ImVec4(0.5f, 0.7f, 0.5f, 1.0f);
				colors[ImGuiCol_FrameBg] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
				colors[ImGuiCol_FrameBgHovered] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
				colors[ImGuiCol_FrameBgActive] = ImVec4(0.8f, 0.8f, 0.8f, 1.0f);
			}

			if (ImGui::MenuItem("Soft Dark"))
			{
				ImGui::StyleColorsDark();
				ImGuiStyle& style = ImGui::GetStyle();
				ImVec4* colors = style.Colors;
				colors[ImGuiCol_WindowBg] = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);
				colors[ImGuiCol_TitleBg] = ImVec4(0.2f, 0.2f, 0.2f, 1.0f);
				colors[ImGuiCol_TitleBgActive] = ImVec4(0.3f, 0.3f, 0.3f, 1.0f);
				colors[ImGuiCol_Button] = ImVec4(0.3f, 0.5f, 0.8f, 1.0f);
				colors[ImGuiCol_ButtonHovered] = ImVec4(0.4f, 0.6f, 1.0f, 1.0f);
				colors[ImGuiCol_ButtonActive] = ImVec4(0.2f, 0.4f, 0.7f, 1.0f);
				colors[ImGuiCol_FrameBg] = ImVec4(0.2f, 0.2f, 0.2f, 1.0f);
				colors[ImGuiCol_FrameBgHovered] = ImVec4(0.3f, 0.3f, 0.3f, 1.0f);
				colors[ImGuiCol_FrameBgActive] = ImVec4(0.4f, 0.4f, 0.4f, 1.0f);
				colors[ImGuiCol_SliderGrab] = ImVec4(0.3f, 0.5f, 0.8f, 1.0f);
				colors[ImGuiCol_SliderGrabActive] = ImVec4(0.2f, 0.4f, 0.7f, 1.0f);
			}

			if (ImGui::MenuItem("Minimalist"))
			{
				ImGui::StyleColorsLight();
				ImGuiStyle& style = ImGui::GetStyle();
				ImVec4* colors = style.Colors;
				colors[ImGuiCol_WindowBg] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
				colors[ImGuiCol_TitleBg] = ImVec4(0.95f, 0.95f, 0.95f, 1.0f);
				colors[ImGuiCol_TitleBgActive] = ImVec4(0.85f, 0.85f, 0.85f, 1.0f);
				colors[ImGuiCol_Button] = ImVec4(0.8f, 0.8f, 0.8f, 1.0f);
				colors[ImGuiCol_ButtonHovered] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
				colors[ImGuiCol_ButtonActive] = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
				colors[ImGuiCol_FrameBg] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
				colors[ImGuiCol_FrameBgHovered] = ImVec4(0.95f, 0.95f, 0.95f, 1.0f);
				colors[ImGuiCol_FrameBgActive] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
			}
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Resolution"))
		{
			std::vector<std::pair<int, int>> const resolutionsValue =
			{
				{3840, 2160},
				{2560, 1440},
				{1920, 1080},
				{1600, 900},
				{1366, 768},
				{1280, 720},
				{1024, 576},
				{854, 480}
			};

			const char* resolutionsText[] =
			{
				"3840x2160",
				"2560x1440",
				"1920x1080",
				"1600x900",
				"1366x768",
				"1280x720",
				"1024x576",
				"854x480"
			};

			for (size_t x{}; x < resolutionsValue.size(); ++x)
			{
				if (ImGui::MenuItem(resolutionsText[x]))
				{
					Window::GLFWApplication::SetWindowSize(resolutionsValue[x].first,
						resolutionsValue[x].second);
				}
			}

			ImGui::EndMenu();
		}
	}
	ImGui::EndMainMenuBar();

	ImGui::DockSpaceOverViewport();
	DrawAssetView();
	DrawSceneHierachy();
	DrawPrefabList();
	DrawConsole();
	DrawDiagonostic();
	DrawSceneView();
	DrawGameView();
	DrawInspector();

	fileFinder_.DrawFileFinder();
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
			ImGui::EndMenu();
		}
	}
	ImGui::EndMenuBar();

	// Asset List
	ImGui::BeginChild("Asset List", ImVec2(250, 0), true);
	for (std::filesystem::directory_entry const& entry :
		std::filesystem::recursive_directory_iterator("Assets"))
	{
		if (entry.is_regular_file())
		{
			if (ImGui::Selectable(entry.path().filename().string().c_str(), selectedFilePath == entry.path()))
			{
				selectedFilePath = entry.path();

				std::ifstream file(selectedFilePath);

				if (file.is_open() == true)
				{
					fileContent.assign((std::istreambuf_iterator<char>(file)),
						std::istreambuf_iterator<char>());
					file.close();
				}
			}
		}
	}

	ImGui::EndChild();

	// Set next GUI to right side of the asset view
	ImGui::SameLine();

	// Preview
	ImGui::BeginChild("Preview", ImVec2(0, 0), true);
	if (selectedFilePath.empty() == false)
	{
		ImGui::Text("Preview of: %s", selectedFilePath.filename().string().c_str());

		std::uintmax_t fileSize = std::filesystem::file_size(selectedFilePath);
		ImGui::Text("File Size: %lld bytes", static_cast<long long>(fileSize));

		// Allow editing of file content
		if (selectedFilePath.extension() == ".json" ||
			selectedFilePath.extension() == ".lua" ||
			selectedFilePath.extension() == ".txt")
		{
			ImGui::InputTextMultiline("##TextEditor", &fileContent,
				ImVec2(-FLT_MIN, -20), // 20 is the buffer for the button height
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
		}
		else
		{
			ImGui::Text("No preview available for this file type.");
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
		fileFinder_.UseFileFinder("Choose Level To Load", "Assets/Levels", ".json",
			[this](std::string const& fileName)
			{
				gameEngine_.GetSceneManager().SetScene(fileName);
				gameEngine_.GetSceneManager().LoadScene();
				Window::Console::Log("Loaded Level: " + fileName);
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
				gameEngine_.GetGameObjectManager().CreateGameObject();
			}

			if (ImGui::BeginMenu("Create Prefab Instance"))
			{
				for (auto& prefab : gameEngine_.GetGameObjectManager().GetPrefabList())
				{
					if (ImGui::MenuItem(prefab.first.c_str()))
					{
						gameEngine_.GetGameObjectManager().CreateInstance(prefab.second);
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
	for (size_t identifier : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
	{
		std::string objectName = gameEngine_.GetGameObjectManager().GetObjectName(identifier);
		std::string displayName = objectName + " (ID: " + std::to_string(identifier) + ")";

		if (ImGui::Selectable(displayName.c_str(), selectedIdentifier_ == identifier))
		{
			itemClicked = true;
			selectedIdentifier_ = identifier;
		}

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
		if (ImGui::MenuItem("Delete"))
		{
			gameEngine_.GetGameObjectManager().DestroyGameObject(selectedIdentifier_);
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawPrefabList()
{
	// Start of GUI
	ImGui::Begin("Prefab List", NULL, ImGuiWindowFlags_MenuBar);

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

			if (ImGui::MenuItem("Refresh Prefabs"))
			{
				gameEngine_.GetSerialiseManager().RefreshAllPrefabs();
			}

			ImGui::EndMenu();
		}
	}

	ImGui::EndMenuBar();

	// Game Object Hierachy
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
	ImGui::Begin("Inspector", NULL, CustomWindowFlags_Default);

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
		// Game Object Name
		ImGui::Text("Name:");
		std::string objectName = gameObjectManager.GetObjectName(selectedIdentifier_);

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
			if (ImGui::Button("Save Prefab"))
			{
				gameEngine_.GetSerialiseManager().SavePrefab(selectedIdentifier_);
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
			if (ImGui::Button("Delete"))
			{
				gameObjectManager.DestroyGameObject(selectedIdentifier_);
			}
		}
	}

	ImGui::Separator();

	if (validObjectFlag == true)
	{
		// Game Object Components
		ImGui::Text("Components");
		std::vector<std::string> const& components = gameEngine_.GetComponentManager().GetComponentTypeNames();
		for (std::string const& component : components)
		{
			if (component == "DebugDrawComponent") continue;

			if (component == "TransformComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TransformComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TransformComponent& transform =
						gameObjectManager.GetComponent<Engine::TransformComponent>(selectedIdentifier_);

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
						gameObjectManager.RemoveComponent<Engine::TransformComponent>(selectedIdentifier_);
					}
				}
			}
			else if (component == "PhysicsComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::PhysicsComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::PhysicsComponent& physics =
						gameObjectManager.GetComponent<Engine::PhysicsComponent>(selectedIdentifier_);

					// Friction Factor
					ImGui::Text("Friction Factor:");
					ImGui::InputFloat("##FrictionFactor", &physics.frictionFactor);

					// Is Using External Forces
					ImGui::Text("Is Using External Forces:");
					ImGui::Checkbox("##IsUsingExternalForces", &physics.isUsingExternalForces);

					// Mass
					ImGui::Text("Mass:");
					ImGui::InputFloat("##Mass", &physics.mass);

					// Remove Component
					if (ImGui::Button("Remove Physics"))
					{
						gameObjectManager.RemoveComponent<Engine::PhysicsComponent>(selectedIdentifier_);
					}
				}
			}
			else if (component == "CollisionComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::CollisionComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::CollisionComponent& collision =
						gameObjectManager.GetComponent<Engine::CollisionComponent>(selectedIdentifier_);

					// Collision Type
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
					float scaleX = collision.GetScale().x;
					float scaleY = collision.GetScale().y;
					if (ImGui::InputFloat("##CollisionScaleX", &scaleX))
					{
						collision.SetScale(Vector2D(scaleX, scaleY));
					}

					if (ImGui::InputFloat("##CollisionScaleY", &scaleY))
					{
						collision.SetScale(Vector2D(scaleX, scaleY));
					}

					// Remove Component
					if (ImGui::Button("Remove Collision"))
					{
						gameObjectManager.RemoveComponent<Engine::CollisionComponent>(selectedIdentifier_);
					}
				}
			}
			else if (component == "TextureComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::TextureComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::TextureComponent& texture =
						gameObjectManager.GetComponent<Engine::TextureComponent>(selectedIdentifier_);

					// Texture Reference
					// Dropdown
					ImGui::Text("Texture (By Dropdown):");
					char const* textureReferences[] = { "Player", "Slime", "Wraith", "Background" };
					int currentTextureIndex = -1;
					for (int x = 0; x < IM_ARRAYSIZE(textureReferences); ++x)
					{
						if (textureReferences[x] == texture.modelRef_)
						{
							currentTextureIndex = x;
							break;
						}
					}
					if (ImGui::Combo("##Texture (By Dropdown)", &currentTextureIndex,
						textureReferences, IM_ARRAYSIZE(textureReferences)))
					{
						texture.modelRef_ = textureReferences[currentTextureIndex];
					}
					// Text Input
					ImGui::Text("Texture (By Text Input):");
					ImGui::InputText("##Texture (By Text Input)", &texture.modelRef_,
						ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter);

					// Remove Component
					if (ImGui::Button("Remove Texture"))
					{
						gameObjectManager.RemoveComponent<Engine::TextureComponent>(selectedIdentifier_);
					}
				}
			}
			else if (component == "ColorComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::ColorComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::ColorComponent& color =
						gameObjectManager.GetComponent<Engine::ColorComponent>(selectedIdentifier_);

					// Model Reference
					ImGui::Text("Model:");
					char const* modelReferences[] = { "line", "dot", "circle", "square" };
					int currentModelIndex = -1;
					for (int x = 0; x < IM_ARRAYSIZE(modelReferences); ++x)
					{
						if (modelReferences[x] == color.modelRef_)
						{
							currentModelIndex = x;
							break;
						}
					}
					if (ImGui::Combo("##Model", &currentModelIndex,
						modelReferences, IM_ARRAYSIZE(modelReferences)))
					{
						color.modelRef_ = modelReferences[currentModelIndex];
					}

					// Color
					ImGui::Text("Color:");
					ImGui::InputFloat4("##Color", glm::value_ptr(color.color_));

					// Remove Component
					if (ImGui::Button("Remove Color"))
					{
						gameObjectManager.RemoveComponent<Engine::ColorComponent>(selectedIdentifier_);
					}
				}
			}
			else if (component == "LogicComponent")
			{
				if (gameObjectManager.IsComponentActive<Engine::LogicComponent>(selectedIdentifier_) == false)
				{
					continue;
				}

				if (ImGui::CollapsingHeader(component.c_str()))
				{
					Engine::LogicComponent& logic =
						gameObjectManager.GetComponent<Engine::LogicComponent>(selectedIdentifier_);

					// Logic
					ImGui::Text("Logic:");

					int currentLogicIndex = -1;

					// Get script names from scripting manager
					static std::vector<char const*> scriptNames;
					static size_t scriptNameCount = 0;
					if (scriptNameCount != gameEngine_.GetScriptingManager().GetScriptNames().size())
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
				}
			}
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

			// Add Logic Component
			if (gameObjectManager.IsComponentActive<Engine::LogicComponent>(selectedIdentifier_) == false)
			{
				if (ImGui::MenuItem("Add Logic"))
				{
					gameObjectManager.AddComponent<Engine::LogicComponent>(selectedIdentifier_);
					ImGui::CloseCurrentPopup();
				}
			}

			ImGui::EndPopup();
		}
	}

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawSceneView()
{
	// Start of GUI
	ImGui::Begin("Scene View", nullptr, CustomWindowFlags_MenuBar);

	// Menu Bar Controls for Game View
	if (ImGui::BeginMenuBar())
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
						ImGui::SetWindowFocus("Game View");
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
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Playing);
					}
				}
				else if (gameEngine_.GetSceneManager().GetCurrentGameState() == Engine::GameState::Playing)
				{
					if (ImGui::MenuItem("Pause"))
					{
						gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Paused);
					}
				}

				if (ImGui::MenuItem("Stop"))
				{
					gameEngine_.GetSceneManager().SetGameState(Engine::GameState::Stopped);
				}
			}

			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}

	// Window Size for Scene View Render
	ImVec2 availableSize = ImGui::GetContentRegionAvail();
	float newWidth = availableSize.x;
	float newHeight = availableSize.x / static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	if (newHeight > availableSize.y)
	{
		newHeight = availableSize.y;
		newWidth = availableSize.y * static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	}
	ImVec2 windowSize(newWidth, newHeight);

	// Render Scene View
	ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(gameViewBuffer_.GetTexture())),
		ImVec2(windowSize.x, windowSize.y), ImVec2(0, 1), ImVec2(1, 0));

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawGameView()
{
	// Start of GUI
	ImGui::Begin("Game View", nullptr, CustomWindowFlags_MenuBar);

	// Debug Draw
	if (ImGui::BeginMenuBar())
	{
		// Debug Controls
		if (ImGui::BeginMenu("Debug"))
		{
			if (ImGui::MenuItem("Draw Collider"))
			{
				gameEngine_.GetEventManager().Trigger<Engine::EventType::SetDebugDraw>
					(static_cast<char>(Engine::DebugDrawType::DebugDrawCollider));
			}

			if (ImGui::MenuItem("Draw Velocity"))
			{
				gameEngine_.GetEventManager().Trigger<Engine::EventType::SetDebugDraw>
					(static_cast<char>(Engine::DebugDrawType::DebugDrawVelocity));
			}

			if (ImGui::MenuItem("Disable"))
			{
				gameEngine_.GetEventManager().Trigger<Engine::EventType::SetDebugDraw>
					(static_cast<char>(Engine::DebugDrawType::DebugDrawNone));
			}

			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}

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
	ImGui::BeginChild("Console Output", ImVec2(0, 0), true);
	for (std::string const& message : Window::Console::GetLogs()) ImGui::Text("%s", message.c_str());
	ImGui::SetScrollHereY(1.0f);
	ImGui::EndChild();

	// End of GUI
	ImGui::End();
}

void Editor::GameEditor::DrawDiagonostic()
{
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
		ImGui::Text("Editor Frame Time: %.3f ms", frametime);

		if (Window::GLFWApplication::fps != .0f)
		{
			ImGui::Text("Simulation FPS: %.1f", Window::GLFWApplication::fps);
			ImGui::Text("Simulation Frame Time: %.3f ms", 1000.0f / Window::GLFWApplication::fps);
		}
		else
		{
			ImGui::Text("Simulation FPS: Not Started");
			ImGui::Text("Simulation Frame Time: Not Started");
		}


		ImGui::EndTabItem();
	}

	if (ImGui::BeginTabItem("Memory"))
	{
		ImGui::Text("Object Count: %d", gameEngine_.GetGameObjectManager().GetAllActiveGameObjects().size());
		ImGui::Spacing();

		size_t totalMemory = gameEngine_.GetComponentManager().GetTotalAllocation() / 1024;
		ImGui::Text("Memory Usage for Components: %zu KB", totalMemory);
		ImGui::Spacing();

		for (size_t identifier : gameEngine_.GetGameObjectManager().GetAllActiveGameObjects())
		{
			std::string objectName = gameEngine_.GetGameObjectManager().GetObjectName(identifier);
			std::string displayName = objectName + " (ID: " + std::to_string(identifier) + "): 0KB";
			ImGui::TextUnformatted(displayName.c_str());
			ImGui::ProgressBar(static_cast<float>(0 / totalMemory));
			ImGui::Spacing();
		}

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