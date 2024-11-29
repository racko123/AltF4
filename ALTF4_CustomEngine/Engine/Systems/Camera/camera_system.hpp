/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		camera_system.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the declaration for the Camera System. This system will
			handle the camera. One camera will be on the player and more can be added.
@log		29/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CAMERA_SYSTEM__ 
#define __CAMERA_SYSTEM__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system base class
#include "../system.hpp"

// Provides the component needed for the component system
#include "camera_component.hpp"
#include "../Transform/transform_component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class CameraSystem : public System
	{
	public:

		//===================//
		// Interface
		//===================//

		// Constructor for the graphics system. cm refers to componentManager
		using System::System;

		// Initialize the graphics system
		void Initialise() override;

		// System update
		void Update() override;

		// System termination and clean up
		void Terminate() override {};

		// Update the camera aspect ratio, height, viewTransform, cameraToNDCTransform, worldToNDCTransform
		// using the position from the transform component
		void UpdateCamera(CameraComponent& camera, TransformComponent& transform);

		//void SetMainCamera();

		//void ProcessEditorInput();
	};
}

#endif// __CAMERA_SYSTEM__  