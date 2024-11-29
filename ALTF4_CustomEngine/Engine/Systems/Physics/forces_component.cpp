/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       forces_component.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the `ForcesComponent` class and
			the `Force` struct, which represents the forces applied to entities.
\log        30/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "forces_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	//default constructor for forces component
	ForcesComponent::ForcesComponent() {}

	//this function adds forces to the forceVector, which will then be added to the SummedForces
	int ForcesComponent::AddForce(Vector2D inputDirection, float inputMagnitude, float inputLifetime, bool activeImmediate)
	{
		//emplace back is to append a new element to the end of the container
		//so, since forcesVector is a struct, emplacing back these variables means that it just goes into the struct
		//and that these are the characteristics for my force
		forcesVector.emplace_back(inputDirection, inputMagnitude, inputLifetime, activeImmediate);
		return static_cast<int>(forcesVector.size()) - 1;
	}

	void ForcesComponent::SetForce(int index, bool active)
	{
		if (index >= forcesVector.size())
		{
			THROW_ERROR("Index out of range.");
		}

		forcesVector[index].isActive = active;
	}

	void ForcesComponent::SetAllForces(bool active)
	{
		for (Force& force : forcesVector)
		{
			force.isActive = active;
		}
	}
 
	//constructor for force struct
	Force::Force(Vector2D inputDirection, float inputMagnitude, float inputLifetime, bool inputActive)
		: direction(inputDirection), magnitude(inputMagnitude), lifetime(inputLifetime), age(0.f), isActive(inputActive)
	{}
}