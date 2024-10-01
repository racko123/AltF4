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
		Vector2D playerTravelled = physics.velocity * DELTA_TIME_EXPLICIT;//distance travelled = velocity * time
		Vector2D newPosition = playerTravelled + transform.position;	//new position = distrance travelled + old position
		transform.position = newPosition;
	}

	void PlayerSystem::PlayerMovementEvent()
	{
		Engine::EventCallbackIdentifier id = services_.GetEventManager().RegisterCallback([this](Engine::EventContext const& context)
			{
				switch (context.GetEventType())
				{
					case Engine::EventType::UserDefined:
					{
						auto& val = context.GetContext<Engine::EventType::UserDefined>();

						// get components related to player system
						ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
						ObjectPool<PlayerComponent>& playerPool = COMPONENT_MANAGER.GetComponentPool<PlayerComponent>();

						for (size_t index : playerPool.GetAllActiveObjectIndexes())
						{
							PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);

							// check the event type
							if (val == "PlayerUp")
							{
								physicsComponent.velocity.Set(0, -100);
								std::cout << "Up" << std::endl;
							}

							if (val == "PlayerDown")
							{
								physicsComponent.velocity.Set(0, 100);
								std::cout << "Down" << std::endl;
							}

							if (val == "PlayerLeft")
							{
								physicsComponent.velocity.Set(-100,0);
								std::cout << "Left" << std::endl;
							}

							if (val == "PlayerRight")
							{
								physicsComponent.velocity.Set(100, 0);
								std::cout << "Right" << std::endl;
							}
						}
					}

				}
			});
		services_.GetEventManager().Subscribe<Engine::EventType::UserDefined>(id);
	}
}

//end of namespace Engine