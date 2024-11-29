/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_system.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the function declarations for the AudioSystem class, which 
            is responsible for managing audio playback across the engine.
\log        16/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_SYSTEM__
#define __AUDIO_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Other headers
#include "../system.hpp"
#include "audio_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class AudioSystem : public System
	{
		public:
			using System::System;

			//pure virtual functions must be overidden in derived classes

			// This function initialises the audio system by registering the AudioComponent,
			// this allows the system to interact with audio components
			void Initialise() override;

			// This function updates the audio system
			void Update() override;

			// This function cleans up or finalizes any resources when the audio system is no longer needed
			void Terminate() override;

			// This function updates the audio component
			void UpdateAudioComponent(AudioComponent& audioComponent);

			// This function pauses all audio currently playing
			void PauseAllAudio();

			// This function pauses all audio previously paused
			void ResumeAllAudio();

			// This function clears all currently active audio
			void ClearAllAudio();

		private:

			// flag to track whether audio was previously paused
			bool pauseFlag = false;

			// a cache to store the indices of audio components that are currently paused
			// so can easily keep track and resume previously paused audio
			std::vector<size_t> pausedAudioCache{};

	}; //end of class AudioSystem

} //end of namespace Engine

#endif	// __AUDIO_SYSTEM__