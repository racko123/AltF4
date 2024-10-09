#include "core_editor.hpp"

void Editor::GameEditor::DrawInspector()
{
	ImGui::Begin("Scene Hierarchy", nullptr, ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoCollapse);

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

	ImGui::Begin("Object Properties", NULL, ImGuiWindowFlags_NoCollapse);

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
		if (ImGui::InputText("##Name", &objectName))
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
}