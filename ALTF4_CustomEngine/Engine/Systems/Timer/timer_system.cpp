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

        // clean up any completed or inactive timers
        //CleanupInactiveTimers();

    }

    void TimerSystem::Terminate()
    {
        // clear previous frame timers
        //timers_.clear();
    }
    
    //// add timer to system
    //void TimerSystem::RegisterTimer(TimerComponent* timer) 
    //{
    //    if (timer) 
    //    {
    //        // check if timer already exists
    //        if (std::find(timers_.begin(), timers_.end(), timer) == timers_.end())
    //        {
    //            timers_.push_back(timer);
    //        }
    //    }
    //}
    //
    //// remove timer from system
    //void TimerSystem::UnregisterTimer(TimerComponent* timer) 
    //{
    //    // find the timer
    //    auto it = std::remove(timers_.begin(), timers_.end(), timer);
    //
    //    if (it != timers_.end()) 
    //    {
    //        // erase the timer from within list
    //        timers_.erase(it);
    //    }
    //}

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

    //// clean up any completed or inactive timers
    //void TimerSystem::CleanupInactiveTimers() 
    //{
    //    timers_.erase(
    //        std::remove_if(timers_.begin(), timers_.end(),
    //        [](const TimerComponent* timer) { return timer == nullptr; }),
    //        timers_.end());
    //}
    //
    //// get number of active timers
    //size_t TimerSystem::GetActiveTimerCount() const {
    //    return std::count_if(timers_.begin(), timers_.end(),
    //        [](const TimerComponent* timer) { return timer && timer->IsActive(); });
    //}

}

