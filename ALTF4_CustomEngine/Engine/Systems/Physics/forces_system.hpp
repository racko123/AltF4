/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       forces_system.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the `ForcesSystem` class and its
			related functions, designed to manage and process forces.
\log        30/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __FORCES_SYSTEM__
#define __FORCES_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "forces_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class ForcesSystem : public System
	{
		public:
			using System::System;

			//initialises the forces system by registering the ForcesComponent
			//doing this allows the system to interact with forces components
			void Initialise() override;

			//updates the forces system for all active objects
			void Update() override;

			//cleans up or finalizes any resources when the forces system is no longer needed
			void Terminate() override;

			//this function updates the forces, increments age, and removes inactive forces
			void UpdateForcesComponent(ForcesComponent& forcesComponent);

	};	//end of class ForcesSystem

	//this function returns the summed resultant force after adding all the forces together
	Vector2D SummedForces(ForcesComponent& forcesComponent);

	//this function removes a specific force from the forcesVector.
	//this also means that SummedForces() will no longer include this specific force
	void RemoveForce(ForcesComponent& forcesComponent, size_t index);

	//this function activates the forces. this means that SummedForces will only activate once this function is called.
	void ActivateForces(ForcesComponent& forcesComponent, bool forceActive);

	//this function clears all forces from the forces vector
	void ClearForces(ForcesComponent& forcesComponent);

} //end of namespace Engine

#endif// __FORCES_SYSTEM__