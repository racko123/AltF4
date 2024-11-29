/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       camera_component.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the definition for the camera component. It will contain
			the various information for the camera component to use.
@log		29/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CAMERA_COMPONENT__ 
#define __CAMERA_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class CameraComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//



		//===================//
		// Data Member
		//===================//

		// Mapping the view area of the camera to the standardized OpenGL coordinate space
		// [ 2/width	0		0]
		// [ 0		2/height	0]
		// [0			0		1]
		Matrix3x3 cameraToNDCTransform;

		// Translation of camera position based on player position
		Matrix3x3 viewTransform;

		// transforms objects in world space to camera space according to the camera's view and projection
		// worldToNDCTransform = cameraToNDCTransform * viewTransform
		// Used to multiply against Object Model matrix 
		// Model to NDC matrix = worldToNDCTransform * ObjectModelMatrix
		Matrix3x3 worldToNDCTransform;


		// These two vectors are used for camera rotation
		// rightVector	= Rotation Matrix (camera rotation angle) [1][0], [1][1]
		// upVector		= Rotation Matrix (camera rotation angle) [0][0], [0][1]
		Vector2D rightVector;
		Vector2D upVector;

		float rotationInDegree;
		
		// height on camera, based on windows height
		int cameraHeight;
		
		// aspect ratio is important when resizing windows. Width is calculated using aspectRatio and height
		// width = aspectRatio * height
		//float aspectRatio = 1;

		// current game object index that contains the camera
		size_t cameraIndex;

		// Bool to check if it is main camera
		bool mainCamera;
	};
}

#endif// __CAMERA_COMPONENT__
