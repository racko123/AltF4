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
		COMPONENT_MANAGER.RegisterComponent<Engine::TextComponent>("TextComponent");
		SetBackgroundColor(0.0f, 0.0f, 0.0f, 0.0f);
		glViewport(0, 0, Window::GLFWApplication::windowWidth, Window::GLFWApplication::windowHeight);
	}



	void Engine::GraphicsSystem::Update()
	{
		auto& textPool = COMPONENT_MANAGER.GetComponentPool<TextComponent>();
		// reset draw call value
		GRAPHICS_MANAGER.ResetDrawCallCount();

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
		//auto& activeObjects = GAME_OBJECT_MANAGER.GetAllActiveGameObjects();
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		//auto& textPool = COMPONENT_MANAGER.GetComponentPool<TextComponent>();

		// Clear the previous frame's layer data
		// Reserve memory for each layer to avoid frequent reallocations
		//size_t totalActiveObjects = activeObjects.size();
		for (auto& layer : GRAPHICS_MANAGER.renderLayer)
		{
			layer.second.clear(); // Clear the vector for each layer
			//layer.second.reserve(totalActiveObjects); // Reserve enough space based on estimated active objects
		}

		for (int x{}; x < GRAPHICS_MANAGER.renderOrder.size(); ++x)
		{
			std::string layerName = GRAPHICS_MANAGER.renderOrder[x];
			for (size_t index : GAME_OBJECT_MANAGER.GetAllGameObjectsFromLayer(layerName))
			{
				if (transformPool.IsObjectActive(index) == false)
				{
					continue;
				}

				if (texturePool.IsObjectActive(index))
				{
					TextureComponent& textureComponent = texturePool.GetObjectReference(index);
					GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(textureComponent.GetModelRef(), index));
				}
				else if (colorPool.IsObjectActive(index))
				{
					ColorComponent& colorComponent = colorPool.GetObjectReference(index);
					GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(colorComponent.GetModelRef(), index));
				}

				// uh, text rendering doesnt use models
				//else if (textPool.IsObjectActive(index))
				//{
				//	TextComponent& textComponent = textPool.GetObjectReference(index);
				//	GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(TextComponent.GetModelRef(), index));
				//}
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
		auto& textPool = COMPONENT_MANAGER.GetComponentPool<TextComponent>();

		Matrix3x3 cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();

		GRAPHICS_MANAGER.ClearInstanceTransform();

		// For each layer
		for (std::string const& layerName : GRAPHICS_MANAGER.renderOrder)
		{
			// Get the objects in this layer
			std::vector<std::pair<std::string, size_t>>& objectIndices = GRAPHICS_MANAGER.renderLayer[layerName];
			if (objectIndices.size() == 0)
			{
				continue;
			}
			
			std::string currentTexture = texturePool.GetObjectReference(objectIndices[0].second).GetModelRef();
			// Render each active object in the current layer
			for (size_t i{}; i < objectIndices.size(); ++i)
			{
				std::pair<std::string, size_t>& pair = objectIndices[i];
				// Reference to the components needed for rendering
				TransformComponent& transform = transformPool.GetObjectReference(pair.second);
				TextureComponent& textureComponent = texturePool.GetObjectReference(pair.second);

				Matrix3x3 componentTransformMatrix;
				// Calculate the transformation matrix
				if (currentTexture == textureComponent.GetModelRef())
				{
					componentTransformMatrix = GRAPHICS_MANAGER.CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation,
						cameraTransform
					);
					GRAPHICS_MANAGER.instanceTransformMatrix.push_back(componentTransformMatrix);
				}


				// Draw the texture for this object when the texture has changed
				else if (textureComponent.GetModelRef() != currentTexture)
				{
					GRAPHICS_MANAGER.DrawTexture(GRAPHICS_MANAGER.instanceTransformMatrix, currentTexture, 
						ASSET_MANAGER.GetShader("texture"));
					currentTexture = textureComponent.GetModelRef();
					GRAPHICS_MANAGER.ClearInstanceTransform();
					componentTransformMatrix = GRAPHICS_MANAGER.CalculateTransformationMatrix
					(
						transform.position,
						transform.scale,
						transform.rotation,
						cameraTransform
					);
					GRAPHICS_MANAGER.instanceTransformMatrix.push_back(componentTransformMatrix);
				}		

				// If it is the last object, draw the remaining object and clear the instance transform
				if (i == objectIndices.size() - 1)
				{
					GRAPHICS_MANAGER.DrawTexture(GRAPHICS_MANAGER.instanceTransformMatrix, currentTexture, 
						ASSET_MANAGER.GetShader("texture"));
					currentTexture = textureComponent.GetModelRef();
					GRAPHICS_MANAGER.ClearInstanceTransform();
				}

				//Draw the color for this object
				if (colorPool.IsObjectActive(pair.second))
				{
					ColorComponent& colorComponent = colorPool.GetObjectReference(pair.second);
					GRAPHICS_MANAGER.DrawColor(componentTransformMatrix, colorComponent.GetModelRef(), 
						colorComponent.color_, ASSET_MANAGER.GetShader("color"));
				}

				//Draw the text for this object (not working/cant test)
				//if (textPool.IsObjectActive(pair.second))
				//{
				//	TextComponent& textComponent = textPool.GetObjectReference(pair.second);
				//	GRAPHICS_MANAGER.DrawText(ASSET_MANAGER.GetFont(textComponent.fontName), 
				//		textComponent.textContent, transform.position, transform.scale, textComponent.textColor, ASSET_MANAGER.GetShader("text"));
				//}
			}
		}
		GRAPHICS_MANAGER.ClearRender();
	}



}






