/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       particle_component.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the declaration for the particle component
@log		24/01/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PARTICLE_COMPONENT__ 
#define __PARTICLE_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class ParticleComponent : public Engine::Component
	{
		public:
			//===================//
			// Interface
			//===================//
		
			// Default constructor that initialize the shader ref to particle
			ParticleComponent() : modelRef_("square"), shaderRef_("particle") {}

			// Get the reference to the shader program
			std::string GetShaderRef() const { return shaderRef_; };

			// Get the reference to the model or mesh
			std::string GetModelRef() const { return modelRef_; };

			//===================//
			// Data Member
			//===================//

			std::string modelRef_;
			std::string shaderRef_;
			
			int emissionType = 0;
			int particleCount = 100;
			int directions = 16;
			float threshold = 0.2f;
			float particleSize = 0.001f;
			float speed = 1.0f;
			Color4D particleColor = PresetColor::COLOR_WHITE;

	};
}


#endif// __PARTICLE_COMPONENT__