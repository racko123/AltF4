/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		camera_system.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Camera System. This system will
			handle the camera. One camera will be on the player and more can be added.
@log		29/09/2024 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "camera_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{

	void Engine::CameraSystem::Initialise()
	{
		// Register the camera component
		COMPONENT_MANAGER.RegisterComponent<Engine::CameraComponent>("CameraComponent");
	}



	void Engine::CameraSystem::Update()
	{
		auto& cameraPool = COMPONENT_MANAGER.GetComponentPool<CameraComponent>();
		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();

		// If there is no active camera
		//if (cameraManager.activeCamera < 0)
		//{
		//	// Get the active camera based on the player
		//	cameraManager.activeCamera = static_cast<int>(GAME_OBJECT_MANAGER.FindGameObjectByName("Player"));
		//
		//	// Push the camera into the container
		//	cameraManager.cameras.push_back(cameraManager.activeCamera);
		//}
		GameState gameState = services_.GetSceneManager().GetCurrentGameState();

		switch (gameState)
		{
		case GameState::Stopped:
		{
			if (CAMERA_MANAGER.activeCamera >= 0)
			{
				CAMERA_MANAGER.activeCamera = -1;
			}
			break;
		}
		case GameState::Paused:
		{

		}
		case GameState::Playing:
		{
			// Ensures the cameras in camera manager is always valid
			// Polling method
			CAMERA_MANAGER.cameras.clear();
			CAMERA_MANAGER.cameras.reserve(cameraPool.GetAllActiveObjectIndexes().size());

			// For each camera attached to an object
			for (size_t index : cameraPool.GetAllActiveObjectIndexes())
			{
				if (transformPool.IsObjectActive(index) == false) continue;
				CameraComponent& camera = cameraPool.GetObjectReference(index);
				TransformComponent& transform = transformPool.GetObjectReference(index);
				CAMERA_MANAGER.cameras.push_back(static_cast<int>(index));
				UpdateCamera(camera, transform);
				if (camera.mainCamera)
				{
					CAMERA_MANAGER.activeCamera = index;
				}
			}
			break;
		}
		}



	}


	void Engine::CameraSystem::UpdateCamera(CameraComponent& camera, TransformComponent& transform)
	{
		// Change the aspect ratio only if the screen is resized or the screen changed
		static GLfloat lastAspectRatio = 0.0f;
		if (camera.aspectRatio != lastAspectRatio)
		{
			camera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
			lastAspectRatio = camera.aspectRatio;
			camera.cameraHeight = Window::GLFWApplication::windowHeight;
		}

		// Offset from left origin at (0, 0) 
		GLfloat centerXOffset = Window::GLFWApplication::windowWidth / 2.0f;
		GLfloat centerYOffset = Window::GLFWApplication::windowHeight / 2.0f;
			
		// Translate the camera 
		CreateTranslationMatrix(camera.viewTransform, -transform.position.x + centerXOffset, transform.position.y - centerYOffset);
		
		// Calculate the width 
		GLfloat width = camera.cameraHeight * camera.aspectRatio;

		// Calculate the camera to NDC transform using the width and height 
		CreateScalingMatrix(camera.cameraToNDCTransform,
							2.0f / width,
							2.0f / camera.cameraHeight);

		// Calculate the camera world to NDC transform
		camera.worldToNDCTransform = camera.cameraToNDCTransform * camera.viewTransform;
	}




}






