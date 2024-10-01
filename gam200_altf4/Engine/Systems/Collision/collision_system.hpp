/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		collision_system.hpp
\author		Hermione See (h.see@digipen.edu)
\brief		This file contains declarations for Collision System class that handles all
			the processes of collision component data.
\log		20/09/24 - Created file
			27/09/24 - Made changes to solve frame by frame issue
*/
//========================================================================================//

// Header Guard
#ifndef __COLLISION_SYSTEM_H__ 
#define __COLLISION_SYSTEM_H__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "../Physics/physics_component.hpp"
#include "collision.hpp"
#include "collision_component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
    // a struct to represent a collision pair
    struct CollisionPair
    {
        size_t object1Index;
        size_t object2Index;

        CollisionPair(size_t index1, size_t index2) : object1Index(index1), object2Index(index2) {}
    };

    class CollisionSystem : public System
    {
    public:
        using System::System;

        void Initialise() override;
        void Update() override;
        void Terminate() override;

        // checks collision between 2 collision components
        bool CheckCollision(CollisionComponent& collider1, CollisionComponent& collider2);

        // 
        void ResolveCollision(CollisionComponent& collider1, CollisionComponent& collider2, PhysicsComponent& physics1, PhysicsComponent& physics2);

        // ______ Helper methods _____
        void UpdateColliderPositions();
        void DetectCollisions();
        void ProcessCollisions();

        // Storage for collision pairs
        std::vector<CollisionPair> collisionPairs;

    private:
        std::unordered_map<std::type_index, std::shared_ptr<CollisionComponent>> collisionComponents;
    };

}

#endif __COLLISION_SYSTEM_H__