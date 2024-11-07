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

	float const bufferDistance = 100.0f;
	float const speed = 100.0f;

	public:
		void Start(Engine::GameObject identifier) override
		{
			Console::Log("Enemy Behaviour Start for ID " + std::to_string(identifier));
			GAME_OBJECT_MANAGER.AddComponent<AudioComponent>(identifier);
			GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).SetUpAudio("BGM1_WIP", 0.4f, true, true);
			//GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).audioFile = "BGM1_WIP";
			//GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).isLooping = true;
			//GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).volume = 0.4f;
			//GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).SetPlay();
		}

		void Update(Engine::GameObject identifier) override
		{
			GameObject target;
			try
			{
				target = GAME_OBJECT_MANAGER.FindGameObjectByName("Player");
			}
			catch (std::exception const& exception)
			{
				Window::Console::Log(exception.what());
				return;
			}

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
				GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).SetPause();
			}
			else
			{
				GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).SetResume();
			}
		}

		void Exit(Engine::GameObject identifier) override
		{
			//GAME_OBJECT_MANAGER.GetComponent<AudioComponent>(identifier).SetStop();
			//GAME_OBJECT_MANAGER.RemoveComponent<AudioComponent>(identifier);
			Console::Log("Enemy Behaviour Exit for ID " + std::to_string(identifier));
		}
};