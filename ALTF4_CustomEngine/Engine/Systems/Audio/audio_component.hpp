/*========================================================================================//
|  all content © 2024/2025 digipen institute of technology singapore. all rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.hpp
\author     ang zi hui (a.zihui@digipen.edu)
\brief      This file contains the declarations for the AudioComponent class, which is
            responsible for managing audio playback in individual components.
\log        16/10/24 - created file
*/
//========================================================================================//

// header guard
#ifndef __AUDIO_COMPONENT__
#define __AUDIO_COMPONENT__

//===================//
//  headers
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
	// unique ptr wrapper for channels
	//struct FMODChannelDeleter
	//{
	//	inline void operator()(FMOD::Channel*) const
	//	{
	//		// do not delete directly
	//		// handled by fmod
	//	}
	//};
	using FMODChannelPtr = FMOD::Channel*;// , FMODChannelDeleter > ;
	// std::unique_ptr<Channel> 

	class AudioComponent : public Component
	{
		public:
			// private variables exposed to system
			friend class AudioSystem;

			//variables
			float volume;			//volume of the audio
			bool isPlaying;			//whether the audio is playing
			bool isMuted;			//whether the audio is muted
			bool isLooping;			//whether the audio is looping
			bool isPaused;			//whether the audio is paused 
			std::string audioFile;	//name of audio file

			// this function sets up the params for audio component
			void SetUpAudio(std::string const& fileName, float startVolume, bool loopable, bool playImmediate = false);

			// helper functions to control audio channel

			//this function sets the volume of the audio playback.
			void SetVolume(float newVolume);

			//this function toggles the pause state of the audio playback.
			void TogglePause();

			//this function pauses audio playback.
			void SetPause();

			//this function plays audio playback from the beginning.
			void SetPlay();

			//this function resumes audio playback.
			void SetResume();

			//this function stops audio playback and resets the channel.
			void SetStop();
		
		private:
			//this function assigns a specific audio channel to the audio component
			void SetChannel(FMODChannelPtr channel);

			std::string audioFileCache;
			FMODChannelPtr channel_;

	};	//end of class AudioComponent

} //end of namespace Engine

#endif	// __AUDIO_COMPONENT__