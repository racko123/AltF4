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

		UpdateRenderLayer();
		RenderLayers();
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


	void Engine::GraphicsSystem::UpdateRenderLayer()
	{
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();

		// Clear the previous frame's layer data
		// Reserve memory for each layer to avoid frequent reallocations
		size_t totalActiveObjects = transformPool.GetAllActiveObjectIndexes().size();
		for (auto& layer : Engine::GraphicsManager::renderLayer)
		{
			layer.second.clear();  // Clear the vector for each layer
			layer.second.reserve(totalActiveObjects); // Reserve enough space based on estimated active objects
		}



		// Recategorize objects for the current frame
		for (size_t index : transformPool.GetAllActiveObjectIndexes())
		{
			std::string layerName;
			Engine::GraphicsManager::renderLayer["debug"].push_back(index);
			if (texturePool.IsObjectActive(index))
			{
				TextureComponent& textureComponent = texturePool.GetObjectReference(index);
				layerName = textureComponent.layer;  // Determine the layer
				Engine::GraphicsManager::renderLayer[layerName].push_back(index);
				continue;
			}
			if (colorPool.IsObjectActive(index))
			{
				ColorComponent& colorComponent = colorPool.GetObjectReference(index);
				layerName = colorComponent.layer;  // Determine the layer
				Engine::GraphicsManager::renderLayer[layerName].push_back(index);
			}
		}
	}

	void Engine::GraphicsSystem::RenderLayers()
	{
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& TexturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& PhysicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
		auto& ColorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& CollisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

		// For each layer
		for (const std::string& layerName : Engine::GraphicsManager::renderOrder)
		{
			// Get the objects in this layer
			std::vector<size_t>& objectIndices = Engine::GraphicsManager::renderLayer[layerName];


			// Render the debug layer
			if (layerName == "debug")
			{
				for (size_t index : objectIndices)
				{
					// Reference to the components needed for rendering
					TransformComponent& transform = transformPool.GetObjectReference(index);
					PhysicsComponent& physicsComponent = PhysicsPool.GetObjectReference(index);
					CollisionComponent& collisionComponent = CollisionPool.GetObjectReference(index);

					// Calculate the transformation matrix
					glm::mat3 transformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation
					);
					// Debug Draw for Velocity
					if (debugDrawVelocity && PhysicsPool.IsObjectActive(index))
					{
						Engine::GraphicsManager::DebugDrawLine(transform.position, transform.position + physicsComponent.velocity);
					}

					// Debug Draw for Collider
					else if (debugDrawCollider && CollisionPool.IsObjectActive(index))
					{
						// Draw green if colliding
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

						// Draw red if not colliding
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
				continue;
			}

			// Render each active object in the current layer
			for (size_t index : objectIndices)
			{
				// Reference to the components needed for rendering
				TransformComponent& transform = transformPool.GetObjectReference(index);
				TextureComponent& textureComponent = TexturePool.GetObjectReference(index);

				// Calculate the transformation matrix
				glm::mat3 transformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
				(
					transform.position,
					transform.scale,
					transform.rotation
				);

				// Draw the texture for this object
				Engine::GraphicsManager::DrawTexture(transformMatrix, textureComponent.GetModelRef());

				// Draw the color for this object
				if (ColorPool.IsObjectActive(index))
				{
					ColorComponent& ColorComponent = ColorPool.GetObjectReference(index);
					Engine::GraphicsManager::DrawColor(transformMatrix, ColorComponent.GetModelRef(), ColorComponent.color_);
				}
			}
		}
		Engine::GraphicsManager::ClearRender();
	}



}






