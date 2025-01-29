/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       timer_system.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function definitions for timer to track time for various
            purposes within the game engine.
\log        15/10/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "timer_system.hpp"

// Access system services
#include "../system_services.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine 
{
    void TimerSystem::Initialise()
    {
        // Register the TimerComponent with the ComponentManager
        //    - allows interaction between TimerSystem and TimerComponents
        COMPONENT_MANAGER.RegisterComponent<TimerComponent>("TimerComponent");
    }

    void TimerSystem::Update()
    {
        if (SCRIPT_MANAGER.isInGameStatePaused) return;

        float deltaTime = DELTA_TIME_EXPLICIT;

        auto& componentPool = COMPONENT_MANAGER.GetComponentPool<TimerComponent>();

        // Update all active timer
        for (size_t index : componentPool.GetAllActiveObjectIndexes())
        {
            TimerComponent& component = componentPool.GetObjectReference(index);
            if (component.IsActive())
            {
                UpdateTimer(component, deltaTime);
            }
        }

    }

    void TimerSystem::Terminate() {}

    // update timer with delta time
    void TimerSystem::UpdateTimer(TimerComponent& timer, float deltaTime)
    {
        if (!timer.IsActive()) return;

        float newElapsedTime = timer.GetElapsedTime() + deltaTime;
        timer.SetElapsedTime(newElapsedTime);

        // execute update callback if set
        if (auto updateCallback = timer.GetUpdateCallback())
        {
            updateCallback(newElapsedTime);
        }

        // check if timer has completed
        if (newElapsedTime >= timer.duration)
        {
            // execute end callback if set
            if (auto endCallback = timer.GetEndCallback())
            {
                endCallback();
            }

            timer.Reset();

        }
    }

}

