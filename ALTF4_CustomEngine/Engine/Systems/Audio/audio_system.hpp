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

			//initialises the audio system by registering the AudioComponent
			//this allows the system to interact with audio components
			void Initialise() override;

			//updates the audio system
			void Update() override;

			//cleans up or finalizes any resources when the audio system is no longer needed
			void Terminate() override;

			void UpdateAudioComponent(AudioComponent& audioComponent);

			void PauseAllAudio();
			void ResumeAllAudio();
			void ClearAllAudio();

		private:
			bool pauseFlag = false;
			std::vector<size_t> pausedAudioCache{};
	}; //end of class AudioSystem

} //end of namespace Engine

#endif	// __AUDIO_SYSTEM__