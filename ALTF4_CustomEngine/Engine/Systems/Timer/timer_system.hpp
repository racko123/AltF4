/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       timer_system.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function declaration for timer to track time for various
            purposes within the game engine.
\log        15/10/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __TIMER_SYSTEM__ 
#define __TIMER_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "timer_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{

    class TimerSystem : public System
    {
    public:

        using System::System;

        // pure virtual functions must be overidden in derived classes

        // initialises the timer system by registering the TimerComponent, allows the system to interact with timer components
        void Initialise() override;

        // updates the timer system for all active objects
        void Update() override;

        // cleans up or finalizes any resources when the timer system is no longer needed
        void Terminate() override;

        // add timer to system
        void RegisterTimer(TimerComponent* timer);

        // remove timer from system
        void UnregisterTimer(TimerComponent* timer);

        // update respective timer with delta time
        void UpdateTimer(TimerComponent* timer, float deltaTime);

        // clean up any completed or inactive timers
        void CleanupInactiveTimers();

        // get number of active timers
        size_t GetActiveTimerCount() const;

    private:

        // Storage for all timer components
        std::vector<TimerComponent*> timers_;

        float currentGameTime_ = 0.f;

    };
}

#endif // __TIMER_SYSTEM__ 