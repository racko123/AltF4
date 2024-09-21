/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       rigid_body.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for 2d rigid body.
\log        21/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __RIGID_BODY__
#define __RIGID_BODY__

//===================//
//  HEADERS
//===================//
// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "physics_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class RigidBody
	{
	public:
		RigidBody(TransformComponent& transform, PhysicsComponent& physics);

		void Update(float deltaTime);

		void ApplyForce(const Vector2D& force);
		void ApplyFriction(float friction);

		void SetUseExternalForces(bool use);	//mutator
		bool IsUsingExternalForces() const;		//accessor

		void SetStatic(bool isStatic);	//mutator
		bool IsStatic() const;			//accessor

	private:
		TransformComponent& transform_;
		PhysicsComponent& physics_;

		bool isStatic_;				//indicates whether the object is fixed in place
		bool useExternalForces_;	//indicates whether external forces should affect the object/entity
	};
}

#endif __RIGID_BODY__