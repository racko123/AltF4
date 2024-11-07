/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       forces_system.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the `ForcesSystem` class and its
			related functions, designed to manage and process forces.
\log        30/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "forces_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void ForcesSystem::Initialise()
	{
		COMPONENT_MANAGER.RegisterComponent<ForcesComponent>("ForcesComponent");
	}

	//updates the forces system for all active objects
	void ForcesSystem::Update()
	{
		for (int x = 0; x < Window::GLFWApplication::fixedTimeSteps; ++x)
		{
			//retrieve object pool for forces
			ObjectPool<ForcesComponent>& forcesPool = COMPONENT_MANAGER.GetComponentPool<ForcesComponent>();

			//iterate through all active objects in the forces pool
			for (size_t index : forcesPool.GetAllActiveObjectIndexes())
			{
				ForcesComponent& forcesComponent = forcesPool.GetObjectReference(index);	//retrieve reference to forcesComponent
				UpdateForcesComponent(forcesComponent);										//then update the forces
			}
		}
	}

	//cleans up or finalizes any resources when the physics system is no longer needed
	void ForcesSystem::Terminate() {}

	//this function updates the forces. the age gets incremented here and inactive forces will get removed from the vector
	void ForcesSystem::UpdateForcesComponent(ForcesComponent& forcesComponent)
	{
		//calculates the sum resultant force after taking all the forces into consideration, and stores it in summedForces
		CalculateSummedForces(forcesComponent);

		//iterate through the forces in the vector
		for (Force& force : forcesComponent.forcesVector)
		{
			if (force.isActive)						//if the force is active,
			{
				force.age += FIXED_DELTA_TIME;		//increment the age (till it reaches the lifetime)
				if (force.lifetime >= 0 && force.age >= force.lifetime)	//when the age of the force hits/exceeds its lifetime,
				{
					force.isActive = false;			//set the isActive boolean for that force to false
				}
			}
		}

		//std::vector<Force> activeForces;			//initialise a new vector for active forces
		//
		////iterate through the forces in the vector
		//for (const Force& force : forcesComponent.forcesVector)
		//{
		//	if (force.isActive)						//if the force is active,
		//	{
		//		activeForces.push_back(force);		//add the active force into the new vector
		//	}
		//}
		//
		////transfer everything from the newly created activeForces vector to the original forcesVector
		////this means that the forcesVector now only  containsforces that are currently active/still active after the age got updated
		//forcesComponent.forcesVector = std::move(activeForces);

		// only erase after applying
		forcesComponent.forcesVector.erase(
			std::remove_if(
				forcesComponent.forcesVector.begin(),
				forcesComponent.forcesVector.end(),
				[](const Force& force)
				{
					return (force.lifetime >= 0) && (force.age >= force.lifetime) && (force.isActive == false);
				}),
			forcesComponent.forcesVector.end());
	}

	//-------------------------------------------------------------------------------------------------------------------------------

	//this function calculates and stores the sum resultant force in summedForces
	void CalculateSummedForces(ForcesComponent& forcesComponent)
	{
		Vector2D resultantForce{ 0,0 };
		Vector2D vectorDirection{ 0,0 };

		//iterate through the forces in the vector
		for (const Force& force : forcesComponent.forcesVector)
		{
			if (force.isActive)	//if the force is active,
			{
				vectorDirection = force.direction * force.magnitude;	//calculate the vector based on the force's direction and magnitude
				resultantForce += vectorDirection;						//add the vector to the resultant force
			}
		}
		//return resultantForce;

		forcesComponent.summedForces = resultantForce;
	}

	//this function removes a specific force from the forcesVector.
	//this means that SummedForces() will no longer include this specific force in its resultant force
	void RemoveForce(ForcesComponent& forcesComponent, size_t index)
	{
		//if index is less than the size of the vector, meaning that it is a valid index,
		if (index < forcesComponent.forcesVector.size())
		{
			//remove the force element from the forcesVector
			//parameter for erase is 'begin() + index' because erase takes in an iterator
			//adding it together like this will return an interator which fits the required parameter type for erase
			forcesComponent.forcesVector.erase(forcesComponent.forcesVector.begin() + index);
		}
		else//otherwise, if the index is invalid,
		{
			//throw!!!
			throw ("invalid index for forcesVector!");
		}
	}

	//this function activates the force. this means that SummedForces will only activate once this function is called.
	void ActivateForces(ForcesComponent& forcesComponent, bool inputActive)
	{
		//iterate through the forces in the vector
		for (Force& force : forcesComponent.forcesVector)
		{
			//set whether the force is active or not depending on the input parameter
			force.isActive = inputActive;
		}
	}

	//this function clears all forces
	void ClearForces(ForcesComponent& forcesComponent)
	{
		forcesComponent.forcesVector.clear();	//clear all elements from the vector
	}

}//end of namespace Engine