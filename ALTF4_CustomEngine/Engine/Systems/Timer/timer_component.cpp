/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       timer_component.cpp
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
#include "timer_component.hpp"

// Access system services
#include "../system_services.hpp"

//===================//
//  DEFINITIONS
//===================//

namespace Engine
{   
    // start the timer
    void TimerComponent::Start(float currentGameTime)
    {
        if (!isActive_) 
        {
            startTime = currentGameTime;
            endTime = startTime + duration;
            isActive_ = true;
            elapsedTime_ = 0.0f;
        }
    }

    // pause timer
    void TimerComponent::Pause() { isActive_ = false; }

    // resume timer
    void TimerComponent::Resume() { isActive_ = true; }

    // reset timer
    void TimerComponent::Reset()
    {
        elapsedTime_ = 0.f;
        isActive_ = true;
    }

    // get callback for updating while timer is running
    std::function<void(float)> TimerComponent::GetUpdateCallback() const { return updateCallback_; }

    // Set callback for updating while timer is running
    void TimerComponent::SetUpdateCallback(const std::function<void(float)>& callback) { updateCallback_ = callback; }

    // get callback for when timer ends
    std::function<void()> TimerComponent::GetEndCallback() const { return endCallback_; }

    // Set callback for when timer ends
    void TimerComponent::SetEndCallback(const std::function<void()>& callback) { endCallback_ = callback; }

    // set current time of timer
    float TimerComponent::SetElapsedTime(float elapsedTime) 
    {
        //elapsedTime_ = std::clamp(elapsedTime, 0.0f, duration);
        elapsedTime_ = elapsedTime;
        return elapsedTime_;
    }

    // get current time of timer
    float TimerComponent::GetElapsedTime() const { return elapsedTime_; }

    // check if timer is active
    bool TimerComponent::IsActive() const { return isActive_; }

}
