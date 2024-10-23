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
			Engine::GraphicsManager::renderLayer["debug"].emplace_back(std::make_pair("debug", index));
			if (texturePool.IsObjectActive(index))
			{
				TextureComponent& textureComponent = texturePool.GetObjectReference(index);
				layerName = textureComponent.layer;  // Determine the layer
				Engine::GraphicsManager::renderLayer[layerName].emplace_back(std::make_pair(textureComponent.GetModelRef(), index));
				continue;
			}
			if (colorPool.IsObjectActive(index))
			{
				ColorComponent& colorComponent = colorPool.GetObjectReference(index);
				layerName = colorComponent.layer;  // Determine the layer
				Engine::GraphicsManager::renderLayer[layerName].emplace_back(std::make_pair(colorComponent.GetModelRef(), index));
			}
		}
		for (auto& layer : GraphicsManager::renderLayer)
		{
			std::sort(layer.second.begin(), layer.second.end(),
				[](std::pair<std::string, size_t> const& a, std::pair<std::string, size_t> const& b)
				{
					return a.first < b.first;
				});
		}
		
	}

	void Engine::GraphicsSystem::RenderLayers()
	{
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& TexturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& PhysicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
		auto& ColorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& CollisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

		Engine::GraphicsManager::ClearInstanceTransform();
		// For each layer
		for (const std::string& layerName : Engine::GraphicsManager::renderOrder)
		{
			// Get the objects in this layer
			std::vector<std::pair<std::string, size_t>>& objectIndices = Engine::GraphicsManager::renderLayer[layerName];
			if (objectIndices.size() == 0)
			{
				continue;
			}

			// Render the debug layer
			if (layerName == "debug")
			{
				for (std::pair<std::string, size_t> pair : objectIndices)
				{
					// Reference to the components needed for rendering
					TransformComponent& transform = transformPool.GetObjectReference(pair.second);
					PhysicsComponent& physicsComponent = PhysicsPool.GetObjectReference(pair.second);
					CollisionComponent& collisionComponent = CollisionPool.GetObjectReference(pair.second);

					// Calculate the transformation matrix
					glm::mat3 transformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation
					);
					// Debug Draw for Velocity
					if (debugDrawVelocity && PhysicsPool.IsObjectActive(pair.second))
					{
						Engine::GraphicsManager::DebugDrawLine(transform.position, transform.position + physicsComponent.velocity);
					}

					// Debug Draw for Collider
					else if (debugDrawCollider && CollisionPool.IsObjectActive(pair.second))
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

			std::string currentTexture = TexturePool.GetObjectReference(objectIndices[0].second).GetModelRef();
			// Render each active object in the current layer
			for (size_t i{}; i < objectIndices.size(); ++i)
			{
				std::pair<std::string, size_t>& pair = objectIndices[i];
				// Reference to the components needed for rendering
				TransformComponent& transform = transformPool.GetObjectReference(pair.second);
				TextureComponent& textureComponent = TexturePool.GetObjectReference(pair.second);


				glm::mat3 componentTransformMatrix;
				// Calculate the transformation matrix
				if (currentTexture == textureComponent.GetModelRef())
				{
					componentTransformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation
					);
					GraphicsManager::instanceTransformMatrix.push_back(componentTransformMatrix);
				}


				// Draw the texture for this object when the texture has changed
				else if (textureComponent.GetModelRef() != currentTexture)
				{
					Engine::GraphicsManager::DrawTexture(GraphicsManager::instanceTransformMatrix, currentTexture);
					currentTexture = textureComponent.GetModelRef();
					Engine::GraphicsManager::ClearInstanceTransform();
					componentTransformMatrix = Engine::GraphicsManager::CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation
					);
					GraphicsManager::instanceTransformMatrix.push_back(componentTransformMatrix);
				}		

				// If it is the last object, draw the remaining object and clear the instance transform
				if (i == objectIndices.size() - 1)
				{
					Engine::GraphicsManager::DrawTexture(GraphicsManager::instanceTransformMatrix, currentTexture);
					currentTexture = textureComponent.GetModelRef();
					Engine::GraphicsManager::ClearInstanceTransform();
				}

				//Draw the color for this object
				if (ColorPool.IsObjectActive(pair.second))
				{
					ColorComponent& ColorComponent = ColorPool.GetObjectReference(pair.second);
					Engine::GraphicsManager::DrawColor(componentTransformMatrix, ColorComponent.GetModelRef(), ColorComponent.color_);
				}
			}
		}
		Engine::GraphicsManager::ClearRender();
	}



}






