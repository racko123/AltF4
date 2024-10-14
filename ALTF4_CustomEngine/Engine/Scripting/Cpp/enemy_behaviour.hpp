//////////////////////////////////////////////////
// EXAMPLE OF NATIVE ENEMY BEHAVIOUR C++ SCRIPT
//////////////////////////////////////////////////

#pragma once

#include "cpp_behaviour.hpp"
using namespace Engine;
using namespace Window;

class EnemyBehaviour : public CppBehaviour
{
	using CppBehaviour::CppBehaviour;
	
	GameObject target;

	float const bufferDistance = 50.0f;
	float const speed = 100.0f;

	public:
		void Start(Engine::GameObject identifier) override
		{
			Console::Log("Enemy Behaviour Start for ID " + std::to_string(identifier));
			target = GAME_OBJECT_MANAGER.FindGameObjectByName("Player");
		}

		void Update(Engine::GameObject identifier) override
		{
			if (GAME_OBJECT_MANAGER.IsGameObjectActive(target) == false) return;

			if (GAME_OBJECT_MANAGER.IsComponentActive<TransformComponent>(target) == false ||
				GAME_OBJECT_MANAGER.IsComponentActive<TransformComponent>(identifier) == false)
				return;

			auto& targetTf = GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(target);
			auto& tf = GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(identifier);

			Vector2D direction = targetTf.position - tf.position;
			float distance = ComputeLength(direction);

			if (distance > bufferDistance) 
			{
				NormalizeVector(direction, direction);
				tf.position += direction * speed * DELTA_TIME_EXPLICIT;
			}
		}

		void Exit(Engine::GameObject identifier) override
		{
			Console::Log("Enemy Behaviour Exit for ID " + std::to_string(identifier));
		}
};