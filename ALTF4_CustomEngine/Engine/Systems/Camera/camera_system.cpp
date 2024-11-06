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

	void CameraSystem::Initialise()
	{
		// Register the camera component
		COMPONENT_MANAGER.RegisterComponent<CameraComponent>("CameraComponent");
		//CAMERA_MANAGER.isCameraSet = false;
	}



	void CameraSystem::Update()
	{
		if (GAME_OBJECT_MANAGER.IsGameObjectActive(CAMERA_MANAGER.mainCameraIndex) == false ||
			GAME_OBJECT_MANAGER.IsComponentActive<TransformComponent>(CAMERA_MANAGER.mainCameraIndex) == false ||
			GAME_OBJECT_MANAGER.IsComponentActive<CameraComponent>(CAMERA_MANAGER.mainCameraIndex) == false)
		{
			CAMERA_MANAGER.SetDefaultCameraTransform();
			//Window::Console::Log("This Scene has no Active Camera!");
			return;
		}

		CameraComponent& camera = GAME_OBJECT_MANAGER.GetComponent<CameraComponent>(CAMERA_MANAGER.mainCameraIndex);
		TransformComponent& transform = GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(CAMERA_MANAGER.mainCameraIndex);
		UpdateCamera(camera, transform);
		CAMERA_MANAGER.UpdateCameraTransform(camera.worldToNDCTransform);

		//ProcessEditorInput();
		//SetMainCamera();

		// Get current game state
		//GameState gameState = services_.GetSceneManager().GetCurrentGameState();
		//
		//switch (gameState)
		//{
		//	//case GameState::Stopped:
		//	//{
		//	//	if (CAMERA_MANAGER.GetActiveCamera() >= 0)
		//	//	{
		//	//		CAMERA_MANAGER.SetDefaultCamera();
		//	//	}
		//	//	CAMERA_MANAGER.CalculateEditorCameraWorldToNDCTransform();
		//	//	break;
		//	//}
		//	//case GameState::Paused:
		//	//{
		//	//	// Same as GameState::Playing
		//	//}
		//	case GameState::Playing:
		//	{
		//		
		//		auto& cameraPool = COMPONENT_MANAGER.GetComponentPool<CameraComponent>();
		//		auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		//		// Ensures the cameras in camera manager is always valid
		//		// Polling method
		//		CAMERA_MANAGER.cameras.clear();
		//		CAMERA_MANAGER.cameras.reserve(cameraPool.GetAllActiveObjectIndexes().size());
		//
		//
		//		if (cameraPool.GetAllActiveObjectIndexes().empty())
		//		{
		//			CAMERA_MANAGER.SetDefaultCameraTransform();
		//			break;
		//		}
		//		// For each camera attached to an object
		//		//size_t mainCameraIndex = GAME_OBJECT_MANAGER.FindGameObjectByName(CAMERA_MANAGER.mainCameraIndex);
		//		for (size_t index : cameraPool.GetAllActiveObjectIndexes())
		//		{
		//			if (transformPool.IsObjectActive(index) == false) continue;
		//			CameraComponent& camera = cameraPool.GetObjectReference(index);
		//			TransformComponent& transform = transformPool.GetObjectReference(index);
		//			CAMERA_MANAGER.cameras.push_back(static_cast<int>(index));
		//			UpdateCamera(camera, transform);
		//			if (index == CAMERA_MANAGER.mainCameraIndex)
		//			{
		//				//CAMERA_MANAGER.SetActiveCamera(index);
		//				CAMERA_MANAGER.UpdateCameraTransform(camera.worldToNDCTransform);
		//			}
		//
		//		}
		//		break;
		//	}
		//}
	}


	void CameraSystem::UpdateCamera(CameraComponent& camera, TransformComponent& transform)
	{
		// Get the base height and base width when the application first started
		static GLfloat baseHeight		= static_cast<GLfloat>(Window::GLFWApplication::windowHeight);
		static GLfloat baseWidth		= static_cast<GLfloat>(Window::GLFWApplication::windowWidth);

		// Change the height only if the screen is resized or the screen changed
		static GLint lastCameraHeight = Window::GLFWApplication::windowHeight;
		if (lastCameraHeight != Window::GLFWApplication::windowHeight)
		{
			lastCameraHeight = Window::GLFWApplication::windowHeight;
			camera.cameraHeight = static_cast<int>(lastCameraHeight);
		}
		
		// Change the aspect ratio only if the screen is resized or the screen changed
		static GLfloat lastAspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		if (camera.aspectRatio != lastAspectRatio)
		{
			camera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		}


		// Offset from left origin at (0, 0) 
		GLfloat centerXOffset = Window::GLFWApplication::windowWidth / 2.0f;
		GLfloat centerYOffset = Window::GLFWApplication::windowHeight / 2.0f;
			
		// Translate the camera 
		CreateTranslationMatrix
		(
			camera.viewTransform, -transform.position.x + centerXOffset, 
			transform.position.y - centerYOffset
		);
		
		// Calculate the width 
		GLfloat width = camera.cameraHeight * camera.aspectRatio;

		// Calculate the width scale multipler and height scale multipler when window size has changed
		GLfloat widthMultipler = width / baseWidth;
		GLfloat heightMultipler = camera.cameraHeight / baseHeight;

		// Calculate the camera to NDC transform using the width and height 
		CreateScalingMatrix
		(
			camera.cameraToNDCTransform,
			widthMultipler * 2 / baseWidth,
			heightMultipler * 2/ baseHeight
		);

		// Calculate the camera world to NDC transform
		camera.worldToNDCTransform = camera.cameraToNDCTransform * camera.viewTransform;
	}

	//void CameraSystem::ProcessEditorInput()
	//{
	//	// Return if the game is not in editor mode
	//	if (Window::GLFWApplication::mode != Window::LaunchMode::Editor) return;
	//
	//	// Return if the game is playing
	//	if (SCENE_MANAGER.GetCurrentGameState() == GameState::Playing) return;
	//
	//	// Process Input: Needed as ProcessInput is not called in editor mode
	//	INPUT_MANAGER.ProcessInput(Window::GLFWApplication::ptrWindow);
	//
	//	// Control camera movement speed with Right and Left Arrow Keys
	//	if (INPUT_MANAGER.CheckKeyTriggered(GLFW_KEY_RIGHT))
	//	{
	//		// Increase move speed
	//		CAMERA_MANAGER.editorCamera.cameraMoveSpeed *= 2;
	//	}
	//
	//	if (INPUT_MANAGER.CheckKeyTriggered(GLFW_KEY_LEFT))
	//	{
	//		// // Decrease move speed
	//		CAMERA_MANAGER.editorCamera.cameraMoveSpeed /= 2;
	//
	//		// Ensure minimum speed of 1
	//		if (CAMERA_MANAGER.editorCamera.cameraMoveSpeed == 0)
	//		{
	//			CAMERA_MANAGER.editorCamera.cameraMoveSpeed = 1;
	//		}
	//	}
	//
	//	// Move right
	//	if (INPUT_MANAGER.CheckKeyPressed('D'))
	//	{
	//		CAMERA_MANAGER.editorCamera.position.x += CAMERA_MANAGER.editorCamera.cameraMoveSpeed; 
	//	}
	//
	//	// Move left
	//	if (INPUT_MANAGER.CheckKeyPressed('A')) 
	//	{
	//		CAMERA_MANAGER.editorCamera.position.x -= CAMERA_MANAGER.editorCamera.cameraMoveSpeed; 
	//	}
	//
	//	// Move up
	//	if (INPUT_MANAGER.CheckKeyPressed('W')) 
	//	{
	//		CAMERA_MANAGER.editorCamera.position.y -= CAMERA_MANAGER.editorCamera.cameraMoveSpeed; 
	//	}
	//
	//	// Move down
	//	if (INPUT_MANAGER.CheckKeyPressed('S')) 
	//	{
	//		CAMERA_MANAGER.editorCamera.position.y += CAMERA_MANAGER.editorCamera.cameraMoveSpeed;
	//	}
	//}


	//void CameraSystem::SetMainCamera()
	//{
	//	if (CAMERA_MANAGER.isCameraSet) return;
	//
	//	if (GAME_OBJECT_MANAGER.IsGameObjectActive(CAMERA_MANAGER.mainCameraIndex) == false &&
	//		GAME_OBJECT_MANAGER.IsComponentActive<CameraComponent>(CAMERA_MANAGER.mainCameraIndex) == false)
	//	{
	//		CAMERA_MANAGER.SetDefaultCamera();
	//	}
	//	else
	//	{
	//		size_t mainCameraIndex = CAMERA_MANAGER.mainCameraIndex;
	//		auto& cameraPool = COMPONENT_MANAGER.GetComponentPool<CameraComponent>();
	//		if (cameraPool.IsObjectActive(mainCameraIndex))
	//		{
	//			CAMERA_MANAGER.SetActiveCamera(mainCameraIndex);
	//		}
	//	}
	//	CAMERA_MANAGER.isCameraSet = true;
	//}
}
