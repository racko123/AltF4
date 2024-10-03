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
        UNREFERENCED_PARAMETER(collider1);
        UNREFERENCED_PARAMETER(collider2);

        // Return true if any collision is detected
        return false;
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
        Vector2D relativeVelocity = physics2.velocity - physics1.velocity;

        // calculate the velocity along the normal direction
        float velocityAlongNormal = ComputeDotProduct(relativeVelocity, collisionNormal);

        // if velocities are separating, no resolution is needed
        if (velocityAlongNormal > 0)
            return;

        // calculate the change in momentum (impulse) of an object
        float restitution = 0.8f;
        float impulseMagnitude = -(1 + restitution) * velocityAlongNormal;
        impulseMagnitude /= 1 / physics1.mass + 1 / physics2.mass;

        // apply the change in momentum (impulse) to change velocity
        Vector2D impulse = collisionNormal * impulseMagnitude;
        physics1.velocity -= impulse / physics1.mass;
        physics2.velocity += impulse / physics2.mass;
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
                collision.SetPosition(transform.position);
                collision.SetSize(transform.scale);

                // draw
                DEBUG_DRAW_SQUARE(PresetColour::COLOUR_RED, index, transform.position, collision.GetSize());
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
                        // debug 
                        DEBUG_DRAW_SQUARE(PresetColour::COLOUR_GREEN, i, colliderA.GetPosition(), colliderA.GetScale());
                        DEBUG_DRAW_SQUARE(PresetColour::COLOUR_GREEN, j, colliderB.GetPosition(), colliderB.GetScale());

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