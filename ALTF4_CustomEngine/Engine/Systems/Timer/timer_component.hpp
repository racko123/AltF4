/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       timer_component.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function declaration for timer to track time for various
			purposes within the game engine.
\log        15/10/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __TIMER_COMPONENT__ 
#define __TIMER_COMPONENT__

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

    class TimerComponent : public Component
    {
    public:

        // Default constructor
        TimerComponent()
            : duration(0.0f), startTime(0.0f), endTime(0.0f), elapsedTime_(0.0f), isActive_(false) {}

        // Parameterized constructor
        TimerComponent(float duration)
            : duration(duration), startTime(0.0f), endTime(duration), elapsedTime_(0.0f), isActive_(false) {}

        // start timer
        void Start(float currentGameTime);

        // pause timer
        void Pause();

        // resume timer
        void Resume();

        // reset timer
        void Reset();

        // get callback for updating while timer is running
        std::function<void(float)> GetUpdateCallback() const;

        // set callback for updating while timer is running
        void SetUpdateCallback(const std::function<void(float)>& callback);

        // get callback for when timer ends
        std::function<void()> GetEndCallback() const;

        // set callback for when timer ends
        void SetEndCallback(const std::function<void()>& callback);

        // set current time of timer
        float SetElapsedTime(float elapsedTime);

        // get current time of timer
        float GetElapsedTime() const;

        // check if timer is active
        bool IsActive() const;


        // variables
        float duration;                    // total time for timer

        float startTime;                   // start time for timer

        float endTime;                     // end time for timer

    private:

        float elapsedTime_;                 // how much time passed since timer start

        bool isActive_;                     // timer is running or paused

        // callback for updating timer (each frame while timer is running)
        std::function<void(float)> updateCallback_;

        // callback for when timer ends
        std::function<void()> endCallback_;

    };
}

#endif // __TIMER_COMPONENT__ 
