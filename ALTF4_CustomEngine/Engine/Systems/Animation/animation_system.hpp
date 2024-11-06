/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_system.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function declarations for animation to handle all processing of
            animations within the game.
\log        15/10/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __ANIMATION_SYSTEM__ 
#define __ANIMATION_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "animation_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{

    class AnimationSystem : public System
    {
    public:

        using System::System;

        // pure virtual functions must be overidden in derived classes

        // initialises the animation system by registering the AnimationComponent, allows the system to interact with animation components
        void Initialise() override;

        // updates the animation system for all active objects
        void Update() override;

        // cleans up or finalizes any resources when the animation system is no longer needed
        void Terminate() override;

        // update current animation component
        void UpdateAnimation(AnimationComponent& component, float deltaTime);

    };
}

#endif // __ANIMATION_SYSTEM__ 