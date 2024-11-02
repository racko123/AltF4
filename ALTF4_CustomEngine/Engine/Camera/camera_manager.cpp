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
		editorCamera.height = Window::GLFWApplication::windowHeight;
		editorCamera.position = { Window::GLFWApplication::windowWidth / 2.0f, Window::GLFWApplication::windowHeight / 2.0f };
		editorCamera.scale = {static_cast<float>(Window::GLFWApplication::windowWidth), static_cast<float>(Window::GLFWApplication::windowHeight)};
		editorCamera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
		editorCamera.cameraMoveSpeed = 1;
		CalculateEditorCameraWorldToNDCTransform();
	}

	void CameraManager::CalculateEditorCameraWorldToNDCTransform()
	{
		// Change the aspect ratio only if the screen is resized or the screen changed
		static GLfloat lastAspectRatio = 0.0f;
		if (editorCamera.aspectRatio != lastAspectRatio)
		{
			editorCamera.aspectRatio = static_cast<float>(Window::GLFWApplication::windowAspectRatio);
			lastAspectRatio = editorCamera.aspectRatio;
			editorCamera.height = Window::GLFWApplication::windowHeight;
		}

		// Offset from left origin at (0, 0) 
		GLfloat centerXOffset = Window::GLFWApplication::windowWidth / 2.0f;
		GLfloat centerYOffset = Window::GLFWApplication::windowHeight / 2.0f;

		// Translate the camera 
		CreateTranslationMatrix(editorCamera.viewTransform, -editorCamera.position.x + centerXOffset, editorCamera.position.y - centerYOffset);

		// Calculate the width 
		GLfloat width = editorCamera.height * editorCamera.aspectRatio;

		// Calculate the camera to NDC transform using the width and height 
		CreateScalingMatrix(editorCamera.cameraToNDCTransform,
			2.0f / width,
			2.0f / editorCamera.height);

		// Calculate the camera world to NDC transform
		editorCamera.worldToNDCTransform = editorCamera.cameraToNDCTransform * editorCamera.viewTransform;
	}


	void CameraManager::SetActiveCamera(int id, Matrix3x3 matrix)
	{
		activeCamera = id;
		activeCameraMatrix_ = matrix;
	}

	void CameraManager::SetActiveCamera(int id)
	{
		activeCamera = id;
	}


	void CameraManager::SetActiveCameraTransform(Matrix3x3 matrix)
	{
		activeCameraMatrix_ = matrix;
	}


	void CameraManager::SetDefaultCamera()
	{
		activeCamera = -1;
	}

	// helpers to ensure the matrix is valid
	Matrix3x3 const& CameraManager::GetActiveCameraMatrix() const
	{
		return activeCameraMatrix_;
	}


	int CameraManager::GetActiveCamera() const 
	{
		return activeCamera;
	}

}