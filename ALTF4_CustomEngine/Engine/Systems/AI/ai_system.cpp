/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_system.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains the definitions for the AI System. This system will
			handle the enemy states.
@log		18/09/2024 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "ai_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void Engine::AISystem::Initialise()
	{
		COMPONENT_MANAGER.RegisterComponent<AIComponent>("AIComponent");
	}

	void Engine::AISystem::Update()
	{
		//GameObject target;
		//try
		//{
		//	target = GAME_OBJECT_MANAGER.FindGameObjectByName("Player");
		//}
		//catch (std::exception const& exception)
		//{
		//	Window::Console::Log(exception.what());
		//	return;
		//}
		//auto& targetTf = GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(target);
		//auto& AIPool = COMPONENT_MANAGER.GetComponentPool<AIComponent>();
		//for (size_t index : AIPool.GetAllActiveObjectIndexes())
		//{
		//	AIComponent& component = AIPool.GetObjectReference(index);
		//	switch (component.currentState)
		//	{
		//	case AIState::Roam:
		//		if (true/*Place if line collision between player and game obj*/) 
		//		{
		//			component.currentState = AIState::Attack;
		//		}
		//		else 
		//		{
		//
		//		}
		//
		//		break;
		//	case AIState::Attack:
		//		std::cout << targetTf.position << std::endl;
		//		break;
		//	default:
		//		break;
		//	}
		//}
	}

	void Engine::AISystem::Terminate()
	{
	}
}