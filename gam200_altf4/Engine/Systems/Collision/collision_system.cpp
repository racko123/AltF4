/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_system.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains definitions for Collision System class that handles all
			the processes of collision component data.
\log        20/09/24 - Created file
            27/09/24 - Made changes to solve frame by frame issue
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
        // update the positions of all colliders based on their transform components
        UpdateColliderPositions();

        // detect collisions between all active colliders
        DetectCollisions();

        // process and resolve the detected collisions
        ProcessCollisions();
    }

    void CollisionSystem::Terminate()
    {
        // clear previous frame collision pair
        collisionPairs.clear();
    }

    // check for collision present
    bool CollisionSystem::CheckCollision(CollisionComponent& collider1, CollisionComponent& collider2)
    {
        // references to the component pools neded
        auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& physicsPool   = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        // list of all ACTIVE collision objects
        std::vector<size_t> activeCollisionObjects = collisionPool.GetAllActiveObjectIndexes();

        // create Axis-Aligned Bounding Boxes for both colliders
        AABB aabb1 = collider1.CreateAABB(collider1.GetPosition());
        AABB aabb2 = collider2.CreateAABB(collider2.GetPosition());

        float firstTimeOfCollision = 0;
        bool collisionDetected = false;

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
        for (size_t i = 0; i < activeCollisionObjects.size(); ++i) 
        {
            // object A
            size_t objectA = activeCollisionObjects[i];

            // references to components of obj A
            auto& colliderA = collisionPool.GetObjectReference(objectA);
            auto& transformA = transformPool.GetObjectReference(objectA);
            auto& physicsA   = physicsPool.GetObjectReference(objectA);

            // check collision with all other ACTIVE collision objects
            for (size_t j = 0; j < activeCollisionObjects.size(); ++j) 
            {
                // if same object, continue
                if (i == j) { continue; }

                // object B
                size_t objectB = activeCollisionObjects[j];

                // skip if object has already collided
                if (collisionPool_.GetObjectReference(i).IsTriggered()) continue;

                // references to components of obj B
                auto& colliderB = collisionPool.GetObjectReference(objectB);
                auto& transformB = transformPool.GetObjectReference(objectB);
                auto& physicsB   = physicsPool.GetObjectReference(objectB);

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
            }
        }

        // Return true if any collision is detected
        return collisionDetected;
    }

    // resolve collision between 2 specified objects
    void CollisionSystem::ResolveCollision(CollisionComponent& collider1, CollisionComponent& collider2,
        PhysicsComponent& physics1, PhysicsComponent& physics2)
    {
        // calculate the normal vector of the collision
        Vector2D collisionNormal = collider2.GetPosition() - collider1.GetPosition();

        // check if the collision normal is a zero vector
        if (collisionNormal.x == 0 && collisionNormal.y == 0)
        {
            collisionNormal = Vector2D(1, 0);
        }
        else
        {
            NormalizeVector(collisionNormal, collisionNormal);
        }
        // calculate the relative velocity of the colliding objects
        Vector2D relativeVelocity = physics2.velocity_ - physics1.velocity_;

        // calculate the velocity along the normal direction
        float velocityAlongNormal = ComputeDotProduct(relativeVelocity, collisionNormal);

        // if velocities are separating, no resolution is needed
        if (velocityAlongNormal > 0)
            return;

        // calculate the change in momentum (impulse) of an object
        float restitution = 0.8f;
        float impulseMagnitude = -(1 + restitution) * velocityAlongNormal;
        impulseMagnitude /= 1 / physics1.mass_ + 1 / physics2.mass_;

        // apply the change in momentum (impulse) to change velocity
        Vector2D impulse = collisionNormal * impulseMagnitude;
        physics1.velocity_ -= impulse / physics1.mass_;
        physics2.velocity_ += impulse / physics2.mass_;
    }

    // update the positions of all colliders based on their transform components
    void CollisionSystem::UpdateColliderPositions()
    {
        // references to the transform and collision component pools
        auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

        // iterating all ACTIVE collision components
        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            // check if got corresponding active transform component
            if (transformPool.IsObjectActive(index))
            {
                // reference to the transform and collision components
                TransformComponent& transform = transformPool.GetObjectReference(index);
                CollisionComponent& collision = collisionPool.GetObjectReference(index);

                // update collision component position to match in transfom
                collision.SetPosition(transform.position_);
            }
        }
    }

    // detect collisions between all active colliders
    void CollisionSystem::DetectCollisions()
    {
        // reference to the collision component pool
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

        // iterating all active collision components
        for (size_t i : collisionPool.GetAllActiveObjectIndexes())
        {
            // set first collider obj
            CollisionComponent& colliderA = collisionPool.GetObjectReference(i);

            // reset collision state
            colliderA.SetColliding(false);

            // check against all other active collision components
            for (size_t j : collisionPool.GetAllActiveObjectIndexes())
            {
                if (i != j)
                {
                    // set second collider obj
                    CollisionComponent& colliderB = collisionPool.GetObjectReference(j);

                    if (CheckCollision(colliderA, colliderB))
                    {
                        // mark both objects as colliding
                        colliderA.SetColliding(true);
                        colliderB.SetColliding(true);

                        // store respective collision pairs
                        collisionPairs.emplace_back(i, j);
                    }
                }
            }
        }
    }

    // process and resolve the detected collisions
    void CollisionSystem::ProcessCollisions()
    {
        // references to the collision and physics component pools
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        // iterating all ACTIVE collision components
        for (const auto& pair : collisionPairs)
        {
            // check if both objects in the pair have ACTIVE physics components
            if (physicsPool.IsObjectActive(pair.objectAIndex) && physicsPool.IsObjectActive(pair.objectBIndex))
            {
                // get references to the collision and physics components for obj A
                CollisionComponent& colliderA = collisionPool.GetObjectReference(pair.objectAIndex);
                PhysicsComponent& physicsA = physicsPool.GetObjectReference(pair.objectAIndex);

                // get references to the collision and physics components for obj B
                CollisionComponent& colliderB = collisionPool.GetObjectReference(pair.objectBIndex);
                PhysicsComponent& physicsB = physicsPool.GetObjectReference(pair.objectBIndex);

                // resolve the collision between the two objects
                ResolveCollision(colliderA, colliderB, physicsA, physicsB);
            }
        }
    }

} //end of namespace Engine