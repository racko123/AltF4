/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       player_system.cpp
\author     Ang Jing Ting (a.jingting@digipen.edu)
\brief      This file includes function definitions for the player system class.
\log        1/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "player_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void PlayerSystem::Initialise()
	{
		COMPONENT_MANAGER.RegisterComponent<PlayerComponent>("PlayerComponent");
		PlayerMovementEvent();
	}

	void PlayerSystem::Update()
	{
		ObjectPool<TransformComponent>& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
		ObjectPool<PlayerComponent>& playerPool = COMPONENT_MANAGER.GetComponentPool<PlayerComponent>();

		for (size_t index : playerPool.GetAllActiveObjectIndexes())
		{
			if (transformPool.IsObjectActive(index))	//if the corresponding transform pool is also active,
			{
				TransformComponent& transformComponent = transformPool.GetObjectReference(index);
				PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);
				PlayerComponent& playerComponent = playerPool.GetObjectReference(index);

				//update player based on the current state
				UpdatePlayerComponent(playerComponent, physicsComponent, transformComponent);

				// reset player velocity
				physicsComponent.velocity.Set(0, 0);
			}
		}
	}


	void PlayerSystem::Terminate() {}

	void UpdatePlayerComponent(PlayerComponent& player, PhysicsComponent& physics, TransformComponent& transform)
	{
		UNREFERENCED_PARAMETER(player);
		UpdatePlayerPosition(physics, transform);
	}

	void UpdatePlayerPosition(PhysicsComponent& physics, TransformComponent& transform)
	{
		Vector2D playerTravelled = physics.velocity * DELTA_TIME_EXPLICIT;	//distance travelled = velocity * time
		Vector2D newPosition = playerTravelled + transform.position;
		transform.position = newPosition;
	}

	void PlayerSystem::PlayerMovementEvent()
	{
		Engine::EventCallbackIdentifier id = services_.GetEventManager().RegisterCallback([this](Engine::EventContext const& context)
			{
				ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
				ObjectPool<PlayerComponent>& playerPool = COMPONENT_MANAGER.GetComponentPool<PlayerComponent>();

				for (size_t index : playerPool.GetAllActiveObjectIndexes())
				{
					PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);

					switch (context.GetEventType())
					{
					case Engine::EventType::PlayerUp:
						physicsComponent.velocity.y -= 100;
						break;

					case Engine::EventType::PlayerDown:
						physicsComponent.velocity.y += 100;
						break;

					case Engine::EventType::PlayerLeft:
						physicsComponent.velocity.x -= 100;
						break;

					case Engine::EventType::PlayerRight:
						physicsComponent.velocity.x += 100;
						break;
					}

					if (ComputeSquareLength(physicsComponent.velocity) > 0)
					{
						NormalizeVector(physicsComponent.velocity, physicsComponent.velocity);
						physicsComponent.velocity *= 100; // Keep speed consistent
					}
				}
			});

		services_.GetEventManager().Subscribe<Engine::EventType::PlayerUp>(id);
		services_.GetEventManager().Subscribe<Engine::EventType::PlayerDown>(id);
		services_.GetEventManager().Subscribe<Engine::EventType::PlayerLeft>(id);
		services_.GetEventManager().Subscribe<Engine::EventType::PlayerRight>(id);
	}
}

//end of namespace Engine