/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_component.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the physics component class.
\log        21/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PHYSICS_COMPONENT__
#define __PHYSICS_COMPONENT__

//===================//
//  HEADERS
//===================//
// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../Components/component.hpp"
#include "../Objects/transform_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class PhysicsComponent : public Component
	{
		public:
			// default constructor
			PhysicsComponent();
		
			std::string Serialize() override;
			void Deserialize(std::string const& data);

			void SetUseExternalForces(bool use);
			bool IsUsingExternalForces() const;

			void SetVelocity(Vector2D velocity);	//mutator
			Vector2D GetVelocity() const;			//accessor

			void SetAcceleration(Vector2D acceleration);	//mutator
			Vector2D GetAcceleration() const;				//accessor

			void SetDeltaTime(float deltaTime); //mutator
			float GetDeltaTime() const;			//accessor

			void SetMass(float mass);	//mutator
			float GetMass() const;		//accessor

		private:
			TransformComponent transform_;
			bool useExternalForces_;	//indicates whether external forces should affect the object/entity
			Vector2D velocity_;
			Vector2D acceleration_;
			float deltaTime_;
			float mass_;				//mass of entity, needed to calculate force (acceleration change, friction, etc)
	}; //end of class PhysicsComponent
} //end of namespace Engine

#endif __PHYSICS_COMPONENT__