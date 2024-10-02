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
#include "../../Debug/debug_draw_component.hpp"

namespace Engine
{

    void CollisionSystem::Initialise()
    {
        // Register the CollisionComponent with the ComponentManager
        //    - allows interaction between CollisionSystem and CollisionComponents
        COMPONENT_MANAGER.RegisterComponent<CollisionComponent>("CollisionComponent");
    }

    void CollisionSystem::Update()
    {
        CheckCollisions();
    }

    void CollisionSystem::Terminate() {}


    void CollisionSystem::CheckCollisions()
    {
        // references to the component pools neded
        ObjectPool<TransformComponent>& transformPool_ = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        ObjectPool<CollisionComponent>& collisionPool_ = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        ObjectPool<PhysicsComponent>&   physicsPool_   = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        // list of all ACTIVE collision objects
        std::vector<size_t> activeCollisionObjects_ = collisionPool_.GetAllActiveObjectIndexes();

        for (size_t i = 0; i < activeCollisionObjects_.size(); ++i)
        {
            size_t index = activeCollisionObjects_[i];

            collisionPool_.GetObjectReference(index).SetTriggered(false);

            // Debug colliders
            if (physicsPool_.GetObjectReference(index).velocity.IsZero() == true)
                DEBUG_DRAW_SQUARE(
                    PresetColour::COLOUR_RED, 
                    index,
                    transformPool_.GetObjectReference(index).position,
                    collisionPool_.GetObjectReference(index).GetSize());
        }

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

                // skip if object has already collided
                if (collisionPool_.GetObjectReference(i).IsTriggered()) continue;

                // references to components of obj B
                TransformComponent& transformB_ = transformPool_.GetObjectReference(objectB_);
                CollisionComponent& collisionB_ = collisionPool_.GetObjectReference(objectB_);
                PhysicsComponent&   physicsB_   = physicsPool_.GetObjectReference(objectB_);

                collisionA_.SetSize(transformA_.scale);
                collisionB_.SetSize(transformB_.scale);

                // Create AABBs for both objects A and B
                AABB aabbA = collisionA_.GetAABB(transformA_.position);
                AABB aabbB = collisionB_.GetAABB(transformB_.position);

                float timeOfCollision_ = 0.0f;

                // check for collision between obj A and B AABBs
                if (CollisionIntersectionRectARectB(aabbA, physicsA_.velocity * DELTA_TIME_EXPLICIT, 
                    aabbB, physicsB_.velocity * DELTA_TIME_EXPLICIT, timeOfCollision_))
                {
                    // Draw green square if there is a collision
                    DEBUG_DRAW_SQUARE(PresetColour::COLOUR_GREEN, objectA_, transformA_.position, collisionA_.GetSize());
                    DEBUG_DRAW_SQUARE(PresetColour::COLOUR_GREEN, objectB_, transformB_.position, collisionB_.GetSize());

                    DetectedCollision(objectA_, objectB_, timeOfCollision_);
                    break;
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
        UNREFERENCED_PARAMETER(timeOfCollision);

        // references to collision components of the colliding objects
        CollisionComponent& collisionA_ = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>().GetObjectReference(objectA);
        CollisionComponent& collisionB_ = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>().GetObjectReference(objectB);

        // set triggered flag for both obj A and B
        collisionA_.SetTriggered(true);
        collisionB_.SetTriggered(true);

        // will add more collision logic stuff
    }


} //end of namespace Engine