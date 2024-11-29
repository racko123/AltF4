/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_system.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains the declaration for the AI System. This system will 
			handle the enemy states.
\log        18/11/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AI_SYSTEM__ 
#define __AI_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Other headers
#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "ai_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
    // Represents an AI system derived from the base System class
    class AISystem : public System {
    public:
        using System::System; // Inherit constructors from the base System class

        // Initializes the AI system, setting up necessary components
        void Initialise() override;

        // Updates the AI system each frame or cycle
        void Update() override;

        // Cleans up resources and shuts down the AI system
        void Terminate() override;
    };
}

#endif // __AI_SYSTEM__ 