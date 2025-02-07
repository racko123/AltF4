/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_system.cpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)		| 80%
@co-author  Kok Rui Huang (ruihuang.kok@digipen.edu)	| 20%
@brief    	This file contains the definition for the Graphics System. This system will
			handle the rendering of texture.
@log		18/09/2024 - Created file
			24/01/2025 - Add particle system rendering pipeline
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
		COMPONENT_MANAGER.RegisterComponent<Engine::ParticleComponent>("ParticleComponent");
		COMPONENT_MANAGER.RegisterComponent<Engine::LightComponent>("LightComponent");

		SetBackgroundColor(0.0f, 0.0f, 0.0f, 0.0f);
		glViewport(0, 0, Window::GLFWApplication::windowWidth, Window::GLFWApplication::windowHeight);

		EventCallbackIdentifier ObjectChange = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
			{
				UNREFERENCED_PARAMETER(context);
				GRAPHICS_MANAGER.ObjectChanged();
			});
		EVENT_MANAGER.Subscribe<EventType::AddObject>(ObjectChange);
		EVENT_MANAGER.Subscribe<EventType::RemoveObject>(ObjectChange);
		EVENT_MANAGER.Subscribe<EventType::ResetObject>(ObjectChange);
	}



	void Engine::GraphicsSystem::Update()
	{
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

		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& particlePool = COMPONENT_MANAGER.GetComponentPool<ParticleComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& textPool = COMPONENT_MANAGER.GetComponentPool<TextComponent>();
		auto& animationPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();
		auto& lightPool = COMPONENT_MANAGER.GetComponentPool<LightComponent>();

		//if (GRAPHICS_MANAGER.objectChangedFlag)
		{
			//GRAPHICS_MANAGER.objectChangedFlag = false;
			// Clear the previous frame's layer data
			for (auto& layer : GRAPHICS_MANAGER.renderLayer)
			{
				layer.second.clear(); // Clear the vector for each layer
			}

			for (int x{}; x < DEFAULT_RENDER_LAYERS.size(); ++x)
			{
				std::string layerName = DEFAULT_RENDER_LAYERS[x];

				// skip layer is it is not active
				if (GAME_OBJECT_MANAGER.IsLayerActive(layerName) == false) continue;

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
					else if (animationPool.IsObjectActive(index))
					{
						AnimationComponent& animationComponent = animationPool.GetObjectReference(index);
						GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(animationComponent.GetCurrentTextureName(), index));
					}
					else if (colorPool.IsObjectActive(index))
					{
						ColorComponent& colorComponent = colorPool.GetObjectReference(index);
						GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(colorComponent.GetModelRef(), index));
					}
					else if (particlePool.IsObjectActive(index))
					{
						ParticleComponent& particleComponent = particlePool.GetObjectReference(index);
						GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair(particleComponent.GetModelRef(), index));
					}
					
					if (textPool.IsObjectActive(index))
					{
						// TextComponent& textComponent = textPool.GetObjectReference(index);
						GRAPHICS_MANAGER.renderLayer[layerName].emplace_back(std::make_pair("default", index));
					}
				}
			}

			// Sort the object based on the object mesh name 
			//for (auto& layer : GRAPHICS_MANAGER.renderLayer)
			//{
			//	std::sort(layer.second.begin(), layer.second.end(),
			//		[](std::pair<std::string, size_t> const& a, std::pair<std::string, size_t> const& b)
			//		{
			//			return a.first < b.first;
			//		});
			//}

			// Accumulate all light sources
			GRAPHICS_MANAGER.lightSources.clear();
			GRAPHICS_MANAGER.lightSourceColors.clear();
			for (auto& index : lightPool.GetAllActiveObjectIndexes())
			{
				if (transformPool.IsObjectActive(index) == false)
				{
					continue;
				}

				glm::mat3 viewMatrix = CAMERA_MANAGER.GetActiveCameraMatrix();
				glm::vec2 lightPositionWorld = glm::vec2
				(
					transformPool.GetObjectReference(index).position.x - (Window::GLFWApplication::windowHeight * Window::GLFWApplication::windowAspectRatio / 2.0f),
					(Window::GLFWApplication::windowDefaultHeight / 2.0f) - transformPool.GetObjectReference(index).position.y
				);
				glm::vec2 lightPositionView = glm::vec2(viewMatrix * glm::vec3(lightPositionWorld, 1.0f));
				GRAPHICS_MANAGER.lightSources.push_back(
					glm::vec4(lightPositionView, 
						lightPool.GetObjectReference(index).range, 
						lightPool.GetObjectReference(index).brightness)
				);

				GRAPHICS_MANAGER.lightSourceColors.push_back(lightPool.GetObjectReference(index).color);
			}
		}
	}


	void Engine::GraphicsSystem::RenderLayers()
	{
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		auto& texturePool = COMPONENT_MANAGER.GetComponentPool<TextureComponent>();
		auto& particlePool = COMPONENT_MANAGER.GetComponentPool<ParticleComponent>();
		auto& colorPool = COMPONENT_MANAGER.GetComponentPool<ColorComponent>();
		auto& textPool = COMPONENT_MANAGER.GetComponentPool<TextComponent>();
		auto& animationPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();

		Matrix3x3 cameraTransform;
		GameState gameState = services_.GetSceneManager().GetCurrentGameState();
		switch (gameState)
			{
			case GameState::Stopped:
			{
				cameraTransform = CAMERA_MANAGER.editorCamera.worldToNDCTransform;
				break;
			}
			case GameState::Paused:
			{
				// Same as GameState::Playing
			}
			case GameState::Playing:
			{
				cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
			}
		}

		GRAPHICS_MANAGER.ClearInstanceTransform();

		// For each layer
		for (std::string const& layerName : DEFAULT_RENDER_LAYERS)
		{
			// Get the objects in this layer
			std::vector<std::pair<std::string, size_t>>& objectIndices = GRAPHICS_MANAGER.renderLayer[layerName];
			if (objectIndices.size() == 0)
			{
				continue;
			}

			// Texture of the current batch / instance drawing
			std::string currentTexture = objectIndices[0].first;

			// Post processing flag
			bool cachedEnablePostProcessing = false;
			// Lighting flag
			bool cachedEnableLighting = false;

			if (texturePool.IsObjectActive(objectIndices[0].second))
			{
				cachedEnablePostProcessing = texturePool.GetObjectReference(objectIndices[0].second).enablePostProcessing;
				cachedEnableLighting = texturePool.GetObjectReference(objectIndices[0].second).enableLighting;
			}
			else if (animationPool.IsObjectActive(objectIndices[0].second))
			{
				cachedEnablePostProcessing = animationPool.GetObjectReference(objectIndices[0].second).enablePostProcessing;
				cachedEnableLighting = animationPool.GetObjectReference(objectIndices[0].second).enableLighting;
			}

			// Render each active object in the current layer
			for (size_t i{}; i < objectIndices.size(); ++i)
			{
				std::pair<std::string, size_t>& pair = objectIndices[i];

				// Texture of the current object
				std::string objectTexture;
				bool enablePostProcessing = false;
				bool enableLighting = false;

				// If it is using texture component
				if (texturePool.IsObjectActive(pair.second))
				{
					objectTexture = texturePool.GetObjectReference(pair.second).GetModelRef();
					enablePostProcessing = texturePool.GetObjectReference(pair.second).enablePostProcessing;
					enableLighting = texturePool.GetObjectReference(pair.second).enableLighting;
				}
				// Else if it is using animation component
				else if (animationPool.IsObjectActive(pair.second))
				{
					objectTexture = animationPool.GetObjectReference(pair.second).GetCurrentTextureName();
					enablePostProcessing = animationPool.GetObjectReference(pair.second).enablePostProcessing;
					enableLighting = animationPool.GetObjectReference(pair.second).enableLighting;
				}

				// If texture has changed, batch / instance draw the previous object with that texture
				if (currentTexture != objectTexture)
				{
					GRAPHICS_MANAGER.DrawTexture
					(
						GRAPHICS_MANAGER.instanceTransformMatrix,
						currentTexture,
						ASSET_MANAGER.GetShader("texture"),
						cachedEnablePostProcessing,
						cachedEnableLighting
					);

					cachedEnablePostProcessing = enablePostProcessing;
					cachedEnableLighting = enableLighting;
					currentTexture = objectTexture;
					GRAPHICS_MANAGER.ClearInstanceTransform();
				}
			
				// Reference to the components needed for rendering
				TransformComponent& transform = transformPool.GetObjectReference(pair.second);

				// Calculate the transformation matrix
				Matrix3x3 componentTransformMatrix;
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
						ASSET_MANAGER.GetShader("texture"),
						cachedEnablePostProcessing,
						cachedEnableLighting
					);

					cachedEnablePostProcessing = enablePostProcessing;
					cachedEnableLighting = enableLighting;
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
				else if (particlePool.IsObjectActive(pair.second))
				{
					ParticleComponent& comp = particlePool.GetObjectReference(pair.second);
					GRAPHICS_MANAGER.DrawParticle
					(
						componentTransformMatrix,
						comp.emissionType,
						comp.particleCount,
						comp.directions,
						comp.particleSize,
						comp.particleColor,
						comp.threshold,
						comp.speed,
						glm::vec2(transform.scale.x, transform.scale.y),
						ASSET_MANAGER.GetShader("particle")
					);
				}
				else if (textPool.IsObjectActive(pair.second))
				{
					TextComponent& textComponent = textPool.GetObjectReference(pair.second);

					if (ASSET_MANAGER.HasFont(textComponent.fontName) == false)
					{
						// fail save, generally shouldnt reach this condition
						Window::Console::Log("Unknown Font Name: " + textComponent.fontName);
						continue;
					}

					GRAPHICS_MANAGER.DrawText(
						ASSET_MANAGER.GetFont(textComponent.fontName),
						transform.position,
						textComponent,
						ASSET_MANAGER.GetShader("text"));
				}
			}
		}
		GRAPHICS_MANAGER.ClearRender();
	}
}






