/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the audio manager.
			It handles playing of audio files and has an interface for adjusting
			audio-related settings.
\log        16/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_MANAGER__
#define __AUDIO_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// unique ptr wrapper for system
	struct FMODSystemDeleter 
	{
		inline void operator()(FMOD::System* system) const 
		{
			if (system != nullptr)
			{
				system->close();
				system->release();
				system = nullptr;
			}
		}
	};
	using FMODSystemPtr = std::unique_ptr<FMOD::System, FMODSystemDeleter>;

	// unique ptr wrapper for channels
	struct FMODChannelDeleter
	{
		inline void operator()(FMOD::Channel*) const
		{
			// do not delete directly
			// handled by fmod
		}
	};
	using FMODChannelPtr = std::unique_ptr<FMOD::Channel, FMODChannelDeleter>;

	class AudioManager
	{
		public:
			AudioManager(int maxChannels = 512);

			//play the sound directly
			//useful if you do not need a channel
			void PlayAudioOneShot(FMOD::Sound const& sound, float volume = 1.0f);

			//create and return an audio channel
			//allows the audio system to directly change the properties
			//store channel in each audio component
			//channel->setVolume(1.0f);
			//channel->setPitch(1.0f);
			//channel->setPan(0.0f);
			//channel->stop();
			//channel->setPaused(true);
			//channel->setPaused(false);
			FMODChannelPtr CreateAudioChannel(FMOD::Sound const& sound);

			//this function checks the result of FMOD functions
			void CheckFMODResult(FMOD_RESULT result);

			//returns the FMOD::System by reference
			FMOD::System& GetSystem() { return *system; };

		private:
			FMODSystemPtr system;
	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__