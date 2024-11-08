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

//===================//
//  DEFINITIONS
//===================//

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
        for (int x = 0; x < Window::GLFWApplication::fixedTimeSteps; ++x)
        {
            // update the positions of all colliders based on their transform components
            UpdateColliderPositions();

            // detect collisions between all active colliders
            DetectCollisions();

            // process and resolve the detected collisions
            ProcessCollisions();
        }
    }

    void CollisionSystem::DrawDebug()
    {
        // update collider positions for debug even if the game is not playing
        if (SCENE_MANAGER.GetCurrentGameState() != GameState::Playing)
        {
            UpdateColliderPositions();
            DetectCollisions();
        }

        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

        Matrix3x3 cameraTransform;
        if (SCENE_MANAGER.GetCurrentGameState() == GameState::Playing)
        {
            cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
        }
        else
        {
            cameraTransform = CAMERA_MANAGER.GetEditorCameraMatrix();
        }

        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            CollisionComponent& collisionComponent = collisionPool.GetObjectReference(index);

            // Draw green if colliding
            if (collisionComponent.IsColliding())
            {
                GRAPHICS_MANAGER.DebugDrawSquare
                (
                    ASSET_MANAGER.GetShader("color"),
                    collisionComponent.GetPosition(),
                    Vector2D
                    (
                        collisionComponent.GetSize().x * collisionComponent.GetScale().x,
                        collisionComponent.GetSize().y * collisionComponent.GetScale().y
                    ),
                    cameraTransform,
                    0.0f,
                    PresetColor::COLOR_GREEN
                );
            }

            // Draw red if not colliding
            else
            {
                GRAPHICS_MANAGER.DebugDrawSquare
                (
                    ASSET_MANAGER.GetShader("color"),
                    collisionComponent.GetPosition(),
                    Vector2D
                    (
                        collisionComponent.GetSize().x * collisionComponent.GetScale().x,
                        collisionComponent.GetSize().y * collisionComponent.GetScale().y
                    ),
                    cameraTransform,
                    0.0f,
                    PresetColor::COLOR_RED
                );
            }
        }
    }

    void CollisionSystem::Terminate()
    {
        // clear previous frame collision pair
        collisionPairs.clear();
    }

    // check for collision present
    bool CollisionSystem::CheckCollision(const CollisionComponent& collider1, const CollisionComponent& collider2,
                        const PhysicsComponent& physics1, const PhysicsComponent& physics2)
    {
        float firstTimeOfCollision = 0.f;

        // Use pre-calculated AABBs stored in collision components
        return CheckAABBCollision(collider1.GetAABB(), physics1.velocity * FIXED_DELTA_TIME,
                                  collider2.GetAABB(), physics2.velocity * FIXED_DELTA_TIME,
                                  firstTimeOfCollision);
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
                collision.UpdateAABB();  // Recalculate AABB
            }
        }
    }

    // detect collisions between all active colliders
    void CollisionSystem::DetectCollisions()
    {
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        for (auto const& [layerName, layer] : GAME_OBJECT_MANAGER.GetLayers())
        {
            // layer name must have the "Collision" to be processed
            if (layerName.find("Collision") == std::string::npos) continue;

            std::vector<size_t> gameObjects = layer.GetAllGameObjects();

            // Reset collision states and prepare for new detections
            for (size_t index : gameObjects)
            {
                if (collisionPool.IsObjectActive(index) == false) continue;
                CollisionComponent& collision = collisionPool.GetObjectReference(index);
                collision.SetColliding(false);
            }

            // Detect collisions using pre-calculated AABBs
            for (size_t i = 0; i < gameObjects.size(); ++i)
            {
                size_t objectA = gameObjects[i];
                if (collisionPool.IsObjectActive(objectA) == false || 
                    physicsPool.IsObjectActive(objectA) == false) continue;

                auto& collisionA = collisionPool.GetObjectReference(objectA);
                auto& physicsA = physicsPool.GetObjectReference(objectA);

                for (size_t j = i + 1; j < gameObjects.size(); ++j)
                {
                    size_t objectB = gameObjects[j];

                    if (collisionPool.IsObjectActive(objectB) == false ||
                        physicsPool.IsObjectActive(objectB) == false) continue;

                    auto& collisionB = collisionPool.GetObjectReference(objectB);
                    auto& physicsB = physicsPool.GetObjectReference(objectB);

                    if (CheckCollision(collisionA, collisionB, physicsA, physicsB))
                    {
                        // Mark both objects as colliding
                        collisionA.SetColliding(true);
                        collisionB.SetColliding(true);

                        // Store collision pair for later processing
                        collisionPairs.emplace_back(objectA, objectB);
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
        auto& physicsPool   = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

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

        // clear collision pairs
        collisionPairs.clear();
    }

} //end of namespace Engine