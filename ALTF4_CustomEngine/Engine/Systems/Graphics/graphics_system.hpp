/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_system.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Graphics System. This system will 
			handle the rendering of texture.
@log		18/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __GRAPHICS_SYSTEM__ 
#define __GRAPHICS_SYSTEM__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system base class
#include "../system.hpp"
#include "renderer.hpp"
#include "color_component.hpp"
#include "../Transform/transform_component.hpp"
#include "../../Debug/debug_draw_component.hpp"
#include "graphics_manager.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class GraphicsSystem : public System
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



		// Set up the debug event, where debug draw will be enabled or disabled with a button push
		void SetDebugEvent();

		// Update the object index into the different layers for rendering
		void UpdateRenderLayer();

		// Render the active object based on the layers 
		void RenderLayers();

		//===================//
		// Data Member
		//===================//
		bool debugDrawVelocity = false;
		bool debugDrawCollider = false;
	};

}









#endif// __GRAPHICS_SYSTEM__  