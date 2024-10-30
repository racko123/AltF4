/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		camera_manager.hpp
@author  	junkiat.lim@digipen.edu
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

		//===================//
		// Data Member
		//===================//
		// Player index, important as one camera will be attached to player
		int activeCamera = -1;
		// List of index that are camera
		std::vector<int> cameras;
	};
}

#endif // __CAMERA_MANAGER__
