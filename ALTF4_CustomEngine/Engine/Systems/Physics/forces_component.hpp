/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       forces_component.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the `ForcesComponent` class and
			the `Force` struct, which represents the forces applied to entities.
			struct
\log        30/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __FORCES_COMPONENT__
#define __FORCES_COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	//this struct represents one force
	struct Force
	{
		// default constructor
		Force() {};

		//this is a parameterised constructor for struct force
		Force(Vector2D inputDirection, float inputMagnitude, float inputLifetime, bool inputActive = false);

		//variables
		Vector2D direction{};		//unit direction. examples are: {0,1}, {1,0}, {0,-1}, {-1,0}
		float magnitude = 0;		//it's like the multiplier for the direction. multiplying them together will form the vector
		float lifetime = 0;			//the amount of time the force should be applied for (negative value = infinite)
		float age = 0;				//used to track the amount of time the force has been applied for
		bool isActive = false;		//whether the force is active or not
	};

	//this class handles forces applied to game objects
	//each game object can have multiple forces acting on it.
	class ForcesComponent : public Component
	{
		public:
			//default constructor
			ForcesComponent();

			//this function adds a force to the forceVector, which will then be added to the SummedForces
			int AddForce(Vector2D inputDirection, float inputMagnitude, float inputLifetime, bool activeImmediate = false);

			// functions to enable and disable forces by index
			// Note that these forces must be initialised in Start() NOT Update()
			void SetForce(int index, bool active = true);

			// function to enable and disable all forces
			void SetAllForces(bool active = true);

			//this vector stores all the forces that will be acting on one game object.
			std::vector<Force>forcesVector;

			//the summed forces is stored here after the function CalculateSummedForces() gets called
			Vector2D summedForces;

	}; //end of class ForcesComponent

} //end of namespace Engine

#endif// __FORCES_COMPONENT__