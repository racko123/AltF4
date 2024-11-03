//////////////////////////////////////////////////
// EXAMPLE OF NATIVE PLAYER BEHAVIOUR C++ SCRIPT
//////////////////////////////////////////////////

#pragma once

#include "cpp_behaviour.hpp"
using namespace Engine;
using namespace Window;

class PlayerBehaviour : public CppBehaviour
{
	using CppBehaviour::CppBehaviour;

	void Start(size_t identifier) override
	{
		Console::Log("Player Behaviour Start for ID " + std::to_string(identifier));
	}

	void Update(size_t identifier) override
	{
		if (GAME_OBJECT_MANAGER.IsComponentActive<TransformComponent>(identifier) == false ||
			GAME_OBJECT_MANAGER.IsComponentActive<PhysicsComponent>(identifier) == false ||
			GAME_OBJECT_MANAGER.IsComponentActive<ForcesComponent>(identifier) == false) return;

		TransformComponent& playerTransform = GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(identifier);
		//PhysicsComponent& playerPhysics = GAME_OBJECT_MANAGER.GetComponent<PhysicsComponent>(identifier);
		ForcesComponent& playerForces = GAME_OBJECT_MANAGER.GetComponent<ForcesComponent>(identifier);

		playerForces.summedForces = { 0,0 };
		float transformSpeed = 50.f;

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_W))
		{ playerForces.summedForces.y -= 100; }

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_S))
		{ playerForces.summedForces.y += 100; }

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_A))
		{ playerForces.summedForces.x -= 100; }

		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_D))
		{ playerForces.summedForces.x += 100; }
		

		// scale Y value up
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_UP))
		{
			playerTransform.scale.y += transformSpeed * FIXED_DELTA_TIME;
		}

		// scale Y value down
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_DOWN))
		{
			playerTransform.scale.y -= transformSpeed * FIXED_DELTA_TIME;
		}

		// scale Y value up
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_RIGHT))
		{
			playerTransform.scale.x += transformSpeed * FIXED_DELTA_TIME;
		}

		// scale Y value down
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_LEFT))
		{
			playerTransform.scale.x -= transformSpeed * FIXED_DELTA_TIME;
		}

		// updates the object's rotation (rotates clockwise)
		if (INPUT_MANAGER.CheckKeyHeld(GLFW_KEY_R))
		{
			playerTransform.rotation -= transformSpeed * FIXED_DELTA_TIME;
		}
	}

	void Exit(size_t identifier) override
	{
		Console::Log("Player Behaviour Exit for ID " + std::to_string(identifier));
	}
};