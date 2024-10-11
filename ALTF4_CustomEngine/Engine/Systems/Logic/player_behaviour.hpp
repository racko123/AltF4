#pragma once

#include "behaviour.hpp"

class PlayerBehaviour : public Engine::Behaviour
{
	using Behaviour::Behaviour;

	void Start(Engine::GameObject) override 
	{
		Window::Console::Log("Player Behaviour Start");
	}

	void Update(Engine::GameObject identifier) override
	{
		if (GAME_OBJECT_MANAGER.IsComponentActive<Engine::TransformComponent>(identifier) == false ||
			GAME_OBJECT_MANAGER.IsComponentActive<Engine::PhysicsComponent>(identifier) == false) return;

		Engine::TransformComponent& playerTransform = GAME_OBJECT_MANAGER.GetComponent<Engine::TransformComponent>(identifier);
		Engine::PhysicsComponent& playerPhysics = GAME_OBJECT_MANAGER.GetComponent<Engine::PhysicsComponent>(identifier);
		
		playerPhysics.velocity.SetZero();
		float transformSpeed = 50.f;

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_W))
		{
			playerPhysics.velocity.y -= 100;
		}

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_S))
		{
			playerPhysics.velocity.y += 100;
		}

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_A))
		{
			playerPhysics.velocity.x -= 100;
		}

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_D))
		{
			playerPhysics.velocity.x += 100;
		}

		// scale Y value up
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_UP))
		{
			playerTransform.scale.y += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_DOWN))
		{
			playerTransform.scale.y -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value up
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_RIGHT))
		{
			playerTransform.scale.x += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_LEFT))
		{
			playerTransform.scale.x -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// updates the object's rotation (rotates clockwise)
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_R))
		{
			playerTransform.rotation -= transformSpeed * DELTA_TIME_EXPLICIT;
		}
	}

	void Exit(Engine::GameObject) override 
	{
		Window::Console::Log("Player Behaviour Exit");
	}
};