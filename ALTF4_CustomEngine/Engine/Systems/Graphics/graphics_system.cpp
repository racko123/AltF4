/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_system.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the Graphics System. This system will
			handle the rendering of texture.
@log		18/09/2024 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "graphics_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine 
{

	void Engine::GraphicsSystem::Initialise()
	{
		COMPONENT_MANAGER.RegisterComponent<Engine::TextureComponent>("TextureComponent");
		COMPONENT_MANAGER.RegisterComponent<Engine::ColorComponent>("ColorComponent");
		SetDebugEvent();
		SetBackgroundColor(0.0f, 0.0f, 0.0f, 0.0f);
		glViewport(0, 0, Window::GLFWApplication::windowWidth, Window::GLFWApplication::windowHeight);
	}



	void Engine::GraphicsSystem::Update()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		// For transparency of image 
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& TexturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& PhysicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
		auto& ColorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& CollisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

		// iterating all ACTIVE transform components
		for (size_t index : transformPool.GetAllActiveObjectIndexes())
		{
			TransformComponent& transform = transformPool.GetObjectReference(index);
			PhysicsComponent& physicsComponent = PhysicsPool.GetObjectReference(index);
			CollisionComponent& collisionComponent = CollisionPool.GetObjectReference(index);
			glm::mat3 transformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
										(
											transform.position, 
											transform.scale, 
											transform.rotation
										);
			// check if got corresponding active texture component
			if (TexturePool.IsObjectActive(index))
			{
				// reference to the texture components
				TextureComponent& textureComponent = TexturePool.GetObjectReference(index);
				Engine::GraphicsManager::DrawTexture(transformMatrix, textureComponent.GetModelRef());
				if (debugDrawVelocity && PhysicsPool.IsObjectActive(index))
				{
					Engine::GraphicsManager::DebugDrawLine(transform.position, transform.position + physicsComponent.velocity);
				}

				else if (debugDrawCollider && CollisionPool.IsObjectActive(index))
				{
					if (collisionComponent.IsColliding())
					{
						Engine::GraphicsManager::DebugDrawSquare
						(
							collisionComponent.GetPosition(),
							Vector2D
							(
								collisionComponent.GetSize().x * collisionComponent.GetScale().x, 
								collisionComponent.GetSize().y * collisionComponent.GetScale().y
							),
							0.0f,
							PresetColour::COLOUR_GREEN
						);
					}

					else
					{
						Engine::GraphicsManager::DebugDrawSquare
						(
							collisionComponent.GetPosition(),
							Vector2D
							(
								collisionComponent.GetSize().x * collisionComponent.GetScale().x,
								collisionComponent.GetSize().y * collisionComponent.GetScale().y
							),
							0.0f,
							PresetColour::COLOUR_RED
						);
					}
				}


			}
			if (ColorPool.IsObjectActive(index))
			{
				ColorComponent& ColorComponent = ColorPool.GetObjectReference(index);
				Engine::GraphicsManager::DrawColor(transformMatrix, ColorComponent.GetModelRef(), ColorComponent.color_);
			}
		}
		// Clean up
		glDisable(GL_BLEND);
	}


	void Engine::GraphicsSystem::SetDebugEvent()
	{
		Engine::EventCallbackIdentifier id = services_.GetEventManager().RegisterCallback(
			[this](Engine::EventContext const& context)
			{
				currentDebugDraw = 
					static_cast<DebugDrawType>(context.GetContext<Engine::EventType::SetDebugDraw>());

				switch (currentDebugDraw)
				{
					case DebugDrawType::DebugDrawCollider:
						Window::Console::Log("Debug Draw Mode is enabled: Collider");
						debugDrawCollider = true;
						debugDrawVelocity = false;
						break;

					case DebugDrawType::DebugDrawVelocity:
						Window::Console::Log("Debug Draw Mode is enabled: Velocity");
						debugDrawCollider = false;
						debugDrawVelocity = true;
						break;

					case DebugDrawType::DebugDrawNone:
						Window::Console::Log("Debug Draw Mode is disabled");
						debugDrawCollider = false;
						debugDrawVelocity = false;
						break;

					default:
						Window::Console::Log("Debug Draw Mode is enabled");
						break;
				}
			});

		services_.GetEventManager().Subscribe<Engine::EventType::SetDebugDraw>(id);
	}


}






