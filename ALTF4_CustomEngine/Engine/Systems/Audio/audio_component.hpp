/*========================================================================================//
|  all content © 2024/2025 digipen institute of technology singapore. all rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the declarations for the AudioComponent class, which is
            responsible for managing audio playback in individual components.
\log        16/10/24 - created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_COMPONENT__
#define __AUDIO_COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"

//#include "../Transform/transform_component.hpp"	//for 3d sound later

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Type alias
	using FMODChannelPtr = FMOD::Channel*;

	class AudioComponent : public Component
	{
		public:
			// private variables exposed to system
			friend class AudioSystem;

			// Variables
			float volume;			// Volume of the audio
			bool isPlaying;			// Boolean for whether the audio is playing
			bool isMuted;			// Boolean for whether the audio is muted
			bool isLooping;			// Boolean for whether the audio is looping
			bool isPaused;			// Boolean for whether the audio is paused 
			std::string audioFile;	// Name of audio file

			// This function sets up the audio parameters
			void SetUpAudio(std::string const& fileName,		// The path to the audio file to be used
										float startVolume,		// The starting volume level of the audio
										bool loopable,			// Whether the audio should loop when finished
										bool playImmediate);	// Whether to start playing the audio immediately after setup

			// helper functions to control audio channel

			// This function sets the volume of the audio playback.
			void SetVolume(float newVolume);

			// This function toggles the pause state of the audio playback.
			void TogglePause();

			// This function pauses audio playback.
			void SetPause();

			// This function plays audio playback from the beginning.
			void SetPlay();

			// This function resumes audio playback.
			void SetResume();

			// This function stops audio playback and resets the channel.
			void SetStop();
			
			// Functions to set and get the current position
			unsigned int GetCurrentPosition();
			void SetCurrentPosition (unsigned int newPosition);

		private:
			// This function assigns a specific audio channel to the audio component
			void SetChannel(FMODChannelPtr channel);

			std::string audioFileCache;	//audio file
			FMODChannelPtr channel_;	//smart ptr managing the FMOD channel

	};	//end of class AudioComponent

} //end of namespace Engine

#endif	// __AUDIO_COMPONENT__