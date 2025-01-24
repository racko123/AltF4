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
            05/11/24 - Refactored
*/
//========================================================================================//

// Header Guard
#ifndef __COLLISION_SYSTEM_H__ 
#define __COLLISION_SYSTEM_H__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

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
        size_t objectAIndex;        // object A
        size_t objectBIndex;        // object B

        // initializes a pair of colliding objects by storing their indices for easy reference during collision handling
        CollisionPair(size_t index1, size_t index2) : objectAIndex(index1), objectBIndex(index2) {}
    };

    class CollisionSystem : public System
    {
    public:

        using System::System;

        //pure virtual functions must be overidden in derived classes

        //initialises the collision system by registering the CollisionComponent, allows the system to interact with collsion components
        void Initialise() override;

        //updates the collsion system for all active objects
        void Update() override;

        // draw debug objects
        void DrawDebug() override;  

        //cleans up or finalizes any resources when the collsion system is no longer needed
        void Terminate() override;

        // get ACTIVE collision components to process
        //std::vector<size_t> GetActiveCollisionComponents(ObjectPool<CollisionComponent>& collisionPool,
        //    ObjectPool<TransformComponent>& transformPool);

        // update the current collider position
        //void UpdateColliderPositions();
        
        // Update each collision components collider
        void UpdateColliderPositions(ObjectPool<CollisionComponent>& collisionPool,
            ObjectPool<PhysicsComponent>& physicsPool, ObjectPool<TransformComponent>& transformPool);

        // reset all collision flags for ACTIVE collision components
        void ResetCollisionFlags(ObjectPool<CollisionComponent>& collisionPool);

        // creates a list of potential collision pairs based on respective obj position & size
        std::vector<CollisionPair> CreatePotentialPairs(ObjectPool<CollisionComponent>& collisionPool,
            ObjectPool<TransformComponent>& transformPool);

        // validate and remove duplicate collision pairs
        std::vector<CollisionPair> ValidateCollisionPairs(const std::vector<CollisionPair>& collisionPairs);

        // processing of collision status
        std::vector<CollisionPair> ProcessCollisions(const std::vector<CollisionPair>& validatedPairs,
            ObjectPool<CollisionComponent>& collisionPool, ObjectPool<PhysicsComponent>& physicsPool);

        std::vector<CollisionPair> FilterReflectionPairs(const std::vector<CollisionPair>& collisionPairs,
            ObjectPool<CollisionComponent>& collisionPool);

        // Process the reflection vector for each remaining collision pair
        void ProcessReflectionPairs(ObjectPool<CollisionComponent>& collisionPool,
            ObjectPool<PhysicsComponent>& physicsPool, const std::vector<CollisionPair>& reflectionVector);

        // detect the current collision
        //void DetectCollisions();

        // ------------ Helper Functions ------------

        // checks collision between 2 collision components
        bool CheckCollision(const CollisionComponent& collider1, const CollisionComponent& collider2,
            const PhysicsComponent& physics1, const PhysicsComponent& physics2);

        void ResolvePenetration(Vector2D& normalAtCollision, CollisionComponent& collider1,
            CollisionComponent& collider2, PhysicsComponent& physics1, PhysicsComponent& physics2);

        // resolve the reflection collision state between the two objects
        void ResolveReflection(CollisionComponent& collider1, CollisionComponent& collider2,
            PhysicsComponent& physics1, PhysicsComponent& physics2);

        // checks if collision is happening within bufferDistance
        bool IsInRange(const CollisionComponent& collider1, const CollisionComponent& collider2, float bufferDistance);

        // ------------ Public Variables ------------

        // storage for "possible" collision pairs
        std::vector<CollisionPair> potentialPairs;

        // storage for all potential reflection pairs
        std::vector<CollisionPair> reflectionPairs;

    private:

        // Storage for all collision components
        std::unordered_map<std::type_index, std::shared_ptr<CollisionComponent>> collisionComponents_;

    };

}

#endif// __COLLISION_SYSTEM_H__
