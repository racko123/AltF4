	/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       rigid_body.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for 2d rigid body.
\log        21/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "rigid_body.hpp"

namespace Engine
{
	RigidBody::RigidBody(TransformComponent& transform, PhysicsComponent& physics) :
	transform_(transform), physics_(physics), isStatic_(false), useExternalForces_(true) {}

	//updates the position and velocity of the rigid body based on whether it should be influenced by external forces
	void RigidBody::Update(float deltaTime)
	{
		if (useExternalForces_ && !isStatic_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			physics_.SetVelocity(physics_.GetAcceleration() * deltaTime);			//velocity = acceleration * time
			Vector2D distanceTravelled = physics_.GetVelocity() * deltaTime;		//distance travelled = velocity * time
			Vector2D newPosition = transform_.GetPosition() + distanceTravelled;	//new position = old position + distrance travelled
			transform_.SetPosition(newPosition);									//update the position
		}
	}

	//if the rigid body can be influenced by externel forces, apply force to it
	void RigidBody::ApplyForce(const Vector2D& force)
	{
		if (useExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			physics_.ApplyForce(force);				//apply forces
		}
		else										//otherwise,
		{
			physics_.SetVelocity(Vector2D{ 0,0 });	//set velocity to (0,0) -> dont move
		}
	}

	//if the rigid body can be influenced by externel forces, apply friction to it
	void RigidBody::ApplyFriction(float frictionCoefficient)	//friction coefficient is typically between 0.f and 1.f
	{
		if (useExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			Vector2D velocity = physics_.GetVelocity();	//get current velocity of the rigid body
			float velocityMagnitude = ComputeLength(velocity);
			if (velocityMagnitude > 0)
			{ 
				Vector2D normalizedVelocity;
				NormalizeVector(-velocity, normalizedVelocity);	//gets the unit vector in the opposite direction (cus friction is opposite)
				Vector2D frictionUnitVector = normalizedVelocity * frictionCoefficient;
				Vector2D frictionForce = frictionUnitVector * physics_.GetMass();	//friction force = friction unit vector * normal force(which is the mass)
				physics_.ApplyForce(frictionForce);	//applies the calculated friction
			}
		}
	}

	//mutator for ExternalForces
	void RigidBody::SetUseExternalForces(bool use) 
	{ 
		useExternalForces_ = use; 
	}

	//accessor for ExternalForces
	bool RigidBody::IsUsingExternalForces() const 
	{ 
		return useExternalForces_; 
	}

	//mutator for isStatic
	void RigidBody::SetStatic(bool isStatic) 
	{ 
		isStatic_ = isStatic; 
	}

	//accessor for isStatic
	bool RigidBody::IsStatic() const 
	{ 
		return isStatic_; 
	}
}