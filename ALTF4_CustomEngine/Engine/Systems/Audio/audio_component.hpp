/*========================================================================================//
|  all content © 2024/2025 digipen institute of technology singapore. all rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the audio component class.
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
			float volume;
			bool isPlaying;
			bool isMuted;
			bool isLooping;
			bool isPaused;
			std::string audioFile;

			// set up the params for audio component
			void SetUpAudio(std::string const& fileName, float startVolume, bool loopable, bool playImmediate = false);

			// helper functions to control audio channel
			void SetVolume(float newVolume);
			void TogglePause();
			void SetPause();
			void SetPlay();
			void SetResume();
			void SetStop();
		
		private:
			//this function assigns a specific audio channel to the audio component
			void SetChannel(FMODChannelPtr channel);

			std::string audioFileCache;
			FMODChannelPtr channel_;
	};	//end of class AudioComponent

} //end of namespace Engine

#endif	// __AUDIO_COMPONENT__