/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the AudioManager class. It is
			responsible for initializing and managing audio playback through FMOD.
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
	// This is a custom deleter for FMOD::System objects
	struct FMODSystemDeleter 
	{
		inline void operator()(FMOD::System* system) const 
		{
			if (system != nullptr)
			{
				system->close();	// close the FMOD system
				system->release();	// release resources held by FMOD
				system = nullptr;	// set the system to nullptr
			}
		}
	};

	// Type alias for std::unique_ptr<FMOD::System, FMODSystemDeleter>
	using FMODSystemPtr = std::unique_ptr<FMOD::System, FMODSystemDeleter>;
	// Type alias for FMOD::Channel*
	using FMODChannelPtr = FMOD::Channel*;

	// This is a struct to place sound in 3D space
	struct Vector3D
	{
		float x;
		float y;
		float z;
	};

	// This class is responsible for managing audio playback within the game,
	// utilizing the FMOD sound system.
	class AudioManager
	{
		public:
			// This is the constructor
			AudioManager(int maxChannels = 1024);

			// This function a sound immediately without creating an audio channel
			// Example of use case: PlayAudioOneShot(assetManager_.GetSound("Roblox_Oof"), 0.5f);
			void PlayAudioOneShot(FMOD::Sound const& sound, float volume = 1.0f);
				
			// This function creates and plays a new audio channel
			// It allows the audio system to directly change the properties.
				//store channel in each audio component
				//channel->setVolume(1.0f);
				//channel->setPitch(1.0f);
				//channel->setPan(0.0f);
				//channel->stop();
				//channel->setPaused(true);
				//channel->setPaused(false);
			FMOD::Channel* CreateAudioChannel(FMOD::Sound const& sound);

			// This function updates the FMOD system.
			void UpdateFMODSystem();

			// This function checks the result of FMOD operations
			void CheckFMODResult(FMOD_RESULT result);

			// This function returns the FMOD::System by reference
			FMOD::System& GetSystem() { return *system_; };

			// This function sets the master volume for the audio system,
			// controlling the overall audio level across all sounds
			void SetMasterVolume(float volume);

			// This function returns the current master volume of the audio system
			float GetMasterVolume() const;

			// This function clears all the sound channels and sound mappings
			void Clear();

		private:

			//smart ptr managing the FMOD system object
			FMODSystemPtr system_;

			//A map that stores sound channels by their associated string identifiers
			std::unordered_map<std::string, FMODChannelPtr> soundMap_;

	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__