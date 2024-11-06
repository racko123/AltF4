/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		camera_manager.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Camera Manager. This will
			store the index of cameras as well as the current active camera.
@log		29/10/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "camera_manager.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	CameraManager::CameraManager()
	{
		// starting offset (may not be accurate)
		editorCamera.height = static_cast<float>(Window::GLFWApplication::windowDefaultHeight);
		//editorCamera.position = { Window::GLFWApplication::windowWidth / 2.0f, Window::GLFWApplication::windowHeight / 2.0f };
		//editorCamera.scale = {static_cast<float>(Window::GLFWApplication::windowWidth), static_cast<float>(Window::GLFWApplication::windowHeight)};
		//editorCamera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		//
		//CalculateEditorCameraWorldToNDCTransform();
	}

	void CameraManager::CalculateEditorCameraWorldToNDCTransform()
	{
		// Get the base height and base width when the application first started
		//static GLfloat baseHeight = static_cast<GLfloat>(Window::GLFWApplication::windowHeight);
		//static GLfloat baseWidth = static_cast<GLfloat>(Window::GLFWApplication::windowWidth);
		//
		//// Change the height only if the screen is resized or the screen changed
		//static GLint lastCameraHeight = Window::GLFWApplication::windowHeight;
		//if (lastCameraHeight != Window::GLFWApplication::windowHeight)
		//{
		//	lastCameraHeight = Window::GLFWApplication::windowHeight;
		//	editorCamera.height = static_cast<float>(lastCameraHeight);
		//}
		//
		//// Change the aspect ratio only if the screen is resized or the screen changed
		//static GLfloat lastAspectRatio = 0.0f;
		//if (editorCamera.aspectRatio != lastAspectRatio)
		//{
		//	lastAspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		//	editorCamera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		//	editorCamera.height = static_cast<float>(Window::GLFWApplication::windowHeight);
		//}

		// Offset from left origin at (0, 0) 
		//GLfloat centerXOffset = Window::GLFWApplication::windowWidth / 2.0f;
		//GLfloat centerYOffset = Window::GLFWApplication::windowHeight / 2.0f;

		// Translate the camera 
		CreateTranslationMatrix
		(
			editorCamera.viewTransform, -editorCamera.position.x,// + centerXOffset, 
			editorCamera.position.y// - centerYOffset
		);

		// Calculate the width 
		GLfloat width = editorCamera.height * editorCamera.aspectRatio;

		// Calculate the width scale multipler and height scale multipler when window size has changed
		//GLfloat widthMultipler = width;// / baseWidth;
		//GLfloat heightMultipler = editorCamera.height;// / baseHeight;

		// Calculate the camera to NDC transform using the width and height 
		CreateScalingMatrix
		(
			editorCamera.cameraToNDCTransform,
			2.0f / width,//widthMultipler * 2,// / baseWidth,
			2.0f / editorCamera.height//heightMultipler * 2// / baseHeight
		);

		// Calculate the camera world to NDC transform
		editorCamera.worldToNDCTransform = editorCamera.cameraToNDCTransform * editorCamera.viewTransform;
	}


	void CameraManager::SetDefaultCameraTransform()
	{
		// Get the base height and base width when the application first started
		static GLfloat baseHeight = static_cast<GLfloat>(Window::GLFWApplication::windowHeight);
		static GLfloat baseWidth = static_cast<GLfloat>(Window::GLFWApplication::windowWidth);

		// Offset from left origin at (0, 0) 
		GLfloat centerXOffset = 0.0f;//Window::GLFWApplication::windowWidth / 2.0f;
		GLfloat centerYOffset = 0.0f;//Window::GLFWApplication::windowHeight / 2.0f;

		Matrix3x3 viewTransform;

		// Translate the camera 
		CreateTranslationMatrix
		(
			viewTransform, 
			centerXOffset, 
			centerYOffset
		);

		// Calculate the width  and height
		GLfloat width = static_cast<GLfloat>(Window::GLFWApplication::windowWidth);
		GLfloat height = static_cast<GLfloat>(Window::GLFWApplication::windowHeight);

		// Calculate the width scale multipler and height scale multipler when window size has changed
		GLfloat widthMultipler = width / baseWidth;
		GLfloat heightMultipler = height / baseHeight;

		// Calculate the camera to NDC transform using the width and height 
		Matrix3x3 cameraToNDCTransform;
		CreateScalingMatrix
		(
			cameraToNDCTransform,
			widthMultipler * 2 / baseWidth,
			heightMultipler * 2 / baseHeight
		);

		// Calculate the camera world to NDC transform
		Matrix3x3 worldToNDCTransform = cameraToNDCTransform * viewTransform;
		UpdateCameraTransform(worldToNDCTransform);
	}


	//void CameraManager::SetActiveCamera(size_t id, Matrix3x3 matrix)
	//{
	//	activeCamera = id;
	//	activeCameraMatrix_ = matrix;
	//}

	void CameraManager::SetActiveCamera(size_t id)
	{
		mainCameraIndex = id;
		Window::Console::Log("Using Active Camera: " + std::to_string(id));
	}

	
	void CameraManager::UpdateCameraTransform(Matrix3x3 matrix)
	{
		activeCameraMatrix_ = matrix;
	}


	void CameraManager::SetDefaultCamera()
	{
		mainCameraIndex = SIZE_MAX;
		Window::Console::Log("Using Default Camera");
	}

	Matrix3x3 const& CameraManager::GetEditorCameraMatrix()
	{
		return editorCamera.worldToNDCTransform;
	}

	// helpers to ensure the matrix is valid
	Matrix3x3 const& CameraManager::GetActiveCameraMatrix() const
	{
		return activeCameraMatrix_;
	}


	size_t CameraManager::GetActiveCamera() const 
	{
		return mainCameraIndex;
	}

}