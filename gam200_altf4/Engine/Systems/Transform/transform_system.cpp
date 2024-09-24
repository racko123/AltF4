/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       transform_system.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the definitions for the Transform System. This system will
			handle the transformations for all objects such as position, scale, rotation
			and parent child relationships.
\log        22/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "transform_system.hpp"

//===================//
//  DEFINITION
//===================//

void Engine::TransformSystem::Initialise()
{
	services_.GetComponentManager().RegisterComponent<TransformComponent>("TransformComponent");
}

void Engine::TransformSystem::Update()
{
	ObjectPool<TransformComponent>& pool = services_.GetComponentManager().GetComponentPool<TransformComponent>();
	
	for (size_t active : pool.GetAllActiveObjectIndexes())
	{
		TransformComponent& component = pool.GetObjectReference(active);

		// Follows the parent transform
		// Note that this will overwrite the child's position
		if (component.followParent_ == true)
		{
			if (pool.IsObjectActive(component.parent_) == true)
			{
				TransformComponent& parentComponent = pool.GetObjectReference(component.parent_);
				component.position_ = parentComponent.position_ + component.localPosition_;
			}
		}
	}
}

void Engine::TransformSystem::Terminate()
{

}

void Engine::FollowParent(size_t parent, TransformComponent& child, Vector2D offset)
{
	child.followParent_ = true;
	child.parent_ = parent;
	child.localPosition_ = offset;
}

void Engine::StopFollow(TransformComponent& child)
{
	child.followParent_ = false;
}