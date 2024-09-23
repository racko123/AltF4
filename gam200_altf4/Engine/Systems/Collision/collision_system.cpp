/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_system.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains definitions for Collision System class that handles all
			the processes of collision component data.
\log        20/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "collision_system.hpp"

namespace Engine
{
    CollisionSystem::CollisionSystem(Engine::ComponentManager& cm)
        : Engine::System("CollisionSystem", cm) {}

    void CollisionSystem::Initialise()
    {
        // Register the CollisionComponent with the ComponentManager
        //    - allows interaction between CollisionSystemCollisionComponents
        componentManager_.RegisterComponent<CollisionComponent>("CollisionComponent");
    }

    void CollisionSystem::Update()
    {
        CheckCollisions();
    }

    void CollisionSystem::Terminate() {}


    void CollisionSystem::CheckCollisions()
    {
        // references to the component pools neded
        ObjectPool<TransformComponent>& transformPool_ = componentManager_.GetComponentPool<TransformComponent>();
        ObjectPool<CollisionComponent>& collisionPool_ = componentManager_.GetComponentPool<CollisionComponent>();
        ObjectPool<PhysicsComponent>&   physicsPool_   = componentManager_.GetComponentPool<PhysicsComponent>();

        // list of all ACTIVE collision objects
        std::vector<size_t> activeCollisionObjects_ = collisionPool_.GetAllActiveObjectIndexes();

        // loop thru all ACTIVE collision objects
        for (size_t i = 0; i < activeCollisionObjects_.size(); ++i)
        {
            // object A
            size_t objectA_ = activeCollisionObjects_[i];

            // skip if object dont have all required components for A
            if (!transformPool_.IsObjectActive(objectA_) || !physicsPool_.IsObjectActive(objectA_)) continue;

            // references to components of obj A
            TransformComponent& transformA_ = transformPool_.GetObjectReference(objectA_);
            CollisionComponent& collisionA_ = collisionPool_.GetObjectReference(objectA_);
            PhysicsComponent&   physicsA_   = physicsPool_.GetObjectReference(objectA_);

            // check for collision with all other ACTIVE collision objects
            for (size_t j = i + 1; j < activeCollisionObjects_.size(); ++j)
            {
                // object B
                size_t objectB_ = activeCollisionObjects_[j];

                // skip if object dont have all required components for B
                if (!transformPool_.IsObjectActive(objectB_) || !physicsPool_.IsObjectActive(objectB_)) continue;

                // references to components of obj B
                TransformComponent& transformB_ = transformPool_.GetObjectReference(objectB_);
                CollisionComponent& collisionB_ = collisionPool_.GetObjectReference(objectB_);
                PhysicsComponent&   physicsB_   = physicsPool_.GetObjectReference(objectB_);

                // Create AABBs for both objects A and B
                AABB aabbA = collisionA_.GetAABB(transformA_.position_);
                AABB aabbB = collisionB_.GetAABB(transformB_.position_);

                float timeOfCollision_ = 0.0f;

                // check for collision between obj A and B AABBs
                if (CollisionIntersectionRectARectB(aabbA, physicsA_.velocity_, aabbB, physicsB_.velocity_, timeOfCollision_))
                {
                    DetectedCollision(objectA_, objectB_, timeOfCollision_);
                }
                else 
                {
                    collisionA_.SetTriggered(false);
                    collisionB_.SetTriggered(false);
                }
            }
        }
    }

    void CollisionSystem::DetectedCollision(size_t objectA, size_t objectB, float timeOfCollision)
    {
        // references to collision components of the colliding objects
        CollisionComponent& collisionA_ = componentManager_.GetComponentPool<CollisionComponent>().GetObjectReference(objectA);
        CollisionComponent& collisionB_ = componentManager_.GetComponentPool<CollisionComponent>().GetObjectReference(objectB);

        // set triggered flag for both obj A and B
        collisionA_.SetTriggered(true);
        collisionB_.SetTriggered(true);

        // will add more collision logic stuff
    }


} //end of namespace Engine