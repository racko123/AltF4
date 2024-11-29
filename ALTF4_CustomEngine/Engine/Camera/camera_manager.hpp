/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		camera_manager.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the declaration for the Camera Manager. This will
			store the index of cameras as well as the current active camera.
@log		29/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CAMERA_MANAGER__ 
#define __CAMERA_MANAGER__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"


//===================//
//  DECLARATION
//===================//

namespace Engine
{

	class CameraManager
	{
	public:

		//===================//
		// Interface
		//===================//
		CameraManager();

		struct EditorCamera
		{
			float height;
			Vector2D position;
			Vector2D scale;
			Matrix3x3 worldToNDCTransform;
			Matrix3x3 viewTransform;
			Matrix3x3 cameraToNDCTransform;
			GLfloat aspectRatio;
			float cameraMoveSpeed;
		};

		void CalculateEditorCameraWorldToNDCTransform();

		void SetDefaultCameraTransform();

		// SHOULD ONLY BE SET THROUGH THE EDITOR, AND NOT OVERRIDDEN
		//void SetActiveCamera(size_t id, Matrix3x3 matrix);

		void SetActiveCamera(size_t id);

		// SHOULD BE UPDATED TO ENSURE THE MATRIX IS UP TO DATE BY THE SYSTEMS
		void UpdateCameraTransform(Matrix3x3 matrix);

		// for -1 scenario if no camera is in the scene (not counting editor)
		void SetDefaultCamera();

		Matrix3x3 const& GetEditorCameraMatrix();

		// helpers to ensure the matrix is valid
		Matrix3x3 const& GetActiveCameraMatrix() const;
		size_t GetActiveCamera() const;

		//===================//
		// Data Member
		//===================//
		// Player index, important as one camera will be attached to player
		
		// List of index that are camera
		// USE CAMERA_SYSTEM GET O
		//std::vector<int> cameras;
		EditorCamera editorCamera;
		size_t mainCameraIndex;
		//bool isCameraSet;

	private:
		Matrix3x3 activeCameraMatrix_;
		//int activeCamera = -1;
	};
}

#endif // __CAMERA_MANAGER__
