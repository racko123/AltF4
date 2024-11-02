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

	void Engine::GraphicsSystem::UpdateRenderLayer()
	{
		auto& activeObjects = GAME_OBJECT_MANAGER.GetAllActiveGameObjects();
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& animationPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();

		// Clear the previous frame's layer data
		// Reserve memory for each layer to avoid frequent reallocations
		size_t totalActiveObjects = activeObjects.size();
		for (auto& layer : GRAPHICS_MANAGER.renderLayer)
		{
			layer.second.clear();  // Clear the vector for each layer
			layer.second.reserve(totalActiveObjects); // Reserve enough space based on estimated active objects
		}



		// Recategorize objects for the current frame
		for (size_t index : activeObjects)
		{
			if (transformPool.IsObjectActive(index) == false)
			{
				continue;
			}

			RenderOrder layerName;
			//GRAPHICS_MANAGER.renderLayer[RenderOrder::DEBUG].emplace_back(std::make_pair("debug", index));

			if (texturePool.IsObjectActive(index))
			{
				TextureComponent& textureComponent = texturePool.GetObjectReference(index);
				layerName = static_cast<RenderOrder>(textureComponent.layer);  // Determine the layer
				GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(textureComponent.GetModelRef(), index));
			}
			else if (animationPool.IsObjectActive(index))
			{
				AnimationComponent& animationComponent = animationPool.GetObjectReference(index);
				layerName = static_cast<RenderOrder>(animationComponent.layer);  // Determine the layer
				GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(animationComponent.GetCurrentTextureName(), index));
			}
			else if (colorPool.IsObjectActive(index))
			{
				ColorComponent& colorComponent = colorPool.GetObjectReference(index);
				layerName = static_cast<RenderOrder>(colorComponent.layer);  // Determine the layer
				GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(colorComponent.GetModelRef(), index));
			}
		}

		// Sort the object based on the object mesh name 
		for (auto& layer : GRAPHICS_MANAGER.renderLayer)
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
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& animationPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();
		
		Matrix3x3 cameraTransform;

		// Get active camera index
		int activeCameraIndex = CAMERA_MANAGER.GetActiveCamera();
		if (activeCameraIndex >= 0)
		{
			cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
		}
		// Use the default camera transform if there is no active camera: For Editor mode
		else
		{
			cameraTransform = CAMERA_MANAGER.editorCamera.worldToNDCTransform;
		}



		GRAPHICS_MANAGER.ClearInstanceTransform();
		GRAPHICS_MANAGER.ResetDrawCallNumber();
		// For each layer
		for (const RenderOrder& layerName : GRAPHICS_MANAGER.renderOrder)
		{
			// Get the objects in this layer
			std::vector<std::pair<std::string, size_t>>& objectIndices = GRAPHICS_MANAGER.renderLayer[layerName];
			if (objectIndices.size() == 0)
			{
				continue;
			}
			
			// Texture of the current batch / instance drawing
			std::string currentTexture = objectIndices[0].first;

			// Render each active object in the current layer
			for (size_t i{}; i < objectIndices.size(); ++i)
			{
				// Object indice has is a pair with string as the texture name and size_t as the index
				std::pair<std::string, size_t>& pair = objectIndices[i];

				// Texture of the current object
				std::string objectTexture;

			
				// If it is using texture component
				if (texturePool.IsObjectActive(pair.second))
				{
					objectTexture = texturePool.GetObjectReference(pair.second).GetModelRef();
				}
				// Else if it is using animation component
				else if (animationPool.IsObjectActive(pair.second))
				{
					objectTexture = animationPool.GetObjectReference(pair.second).GetCurrentTextureName();
				}

				
				// If texture has changed, batch / instance draw the previous object with that texture
				if (currentTexture != objectTexture)
				{
					GRAPHICS_MANAGER.DrawTexture(GRAPHICS_MANAGER.instanceTransformMatrix, currentTexture,
						ASSET_MANAGER.GetShader("texture"));
					currentTexture = objectTexture;
					GRAPHICS_MANAGER.ClearInstanceTransform();
				}

				// Calculate the transformation matrix
				Matrix3x3 componentTransformMatrix;
				TransformComponent& transform = transformPool.GetObjectReference(pair.second);
				componentTransformMatrix = GRAPHICS_MANAGER.CalculateTransformationMatrix
				(
					transform.position,
					transform.scale,
					transform.rotation,
					cameraTransform
				);
				// Push back the transform matrix for instance drawing
				GRAPHICS_MANAGER.instanceTransformMatrix.push_back(componentTransformMatrix);

				// If it is the last object, draw the remaining object and clear the instance transform
				if (i == objectIndices.size() - 1)
				{
					GRAPHICS_MANAGER.DrawTexture
					(
						GRAPHICS_MANAGER.instanceTransformMatrix, 
						currentTexture, 
						ASSET_MANAGER.GetShader("texture")
					);
					currentTexture = objectTexture;
					GRAPHICS_MANAGER.ClearInstanceTransform();
				}

				//Draw the color for this object
				if (colorPool.IsObjectActive(pair.second))
				{
					ColorComponent& colorComponent = colorPool.GetObjectReference(pair.second);
					GRAPHICS_MANAGER.DrawColor
					(
						componentTransformMatrix, 
						colorComponent.GetModelRef(), 
						colorComponent.color_, 
						ASSET_MANAGER.GetShader("color")
					);
				}
			}
		}
		GRAPHICS_MANAGER.ClearRender();

		// Set debug draw to false every frame. 
		// It will be set to active if needed by the other system DebugDraw()
		// And will be called by graphics system Debug Draw
		if (services_.GetGraphicsManager().debugDrawCollision == true)
		{
			services_.GetGraphicsManager().debugDrawCollision = false;
		}

		if (services_.GetGraphicsManager().debugDrawVelocity == true)
		{
			services_.GetGraphicsManager().debugDrawVelocity = false;
		}
	}

	void GraphicsSystem::DrawDebug()
	{
		DebugDrawVelocity();
		DebugDrawCollision();
	}


	void GraphicsSystem::DebugDrawVelocity()
	{
		// return if not debug drawing velocity lines
		if (GRAPHICS_MANAGER.debugDrawVelocity == false) return;

		//retrieve object pool for transform
		ObjectPool<TransformComponent>& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		//retrieve object pool for physics
		ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

		Matrix3x3 cameraTransform;
		int activeCameraIndex = CAMERA_MANAGER.GetActiveCamera();
		if (activeCameraIndex >= 0)
		{
			cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
		}
		// Use the default camera transform if there is no active camera: For Editor mode
		else
		{
			cameraTransform = CAMERA_MANAGER.editorCamera.worldToNDCTransform;
		}

		//iterate through all active objects in the physics pool
		for (size_t index : physicsPool.GetAllActiveObjectIndexes())
		{
			if (transformPool.IsObjectActive(index))
			{
				TransformComponent& transformComponent = transformPool.GetObjectReference(index);	//retrieve reference to transformComponent
				PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);			//retrieve reference to physicsComponent

				GRAPHICS_MANAGER.DebugDrawLine(ASSET_MANAGER.GetShader("color"), transformComponent.position,
					transformComponent.position + physicsComponent.velocity, cameraTransform);
			}
		}
	}

	void GraphicsSystem::DebugDrawCollision()
	{
		if (GRAPHICS_MANAGER.debugDrawCollision == false) return;

		auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

		Matrix3x3 cameraTransform;
		int activeCameraIndex = CAMERA_MANAGER.GetActiveCamera();
		if (activeCameraIndex >= 0)
		{
			cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
		}
		// Use the default camera transform if there is no active camera: For Editor mode
		else
		{
			cameraTransform = CAMERA_MANAGER.editorCamera.worldToNDCTransform;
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



}






