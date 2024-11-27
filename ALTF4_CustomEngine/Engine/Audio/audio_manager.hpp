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

	using FMODChannelPtr = FMOD::Channel*;

	//struct to place sound in 3D space
	struct Vector3D
	{
		float x;
		float y;
		float z;
	};

	class AudioManager
	{
		public:
			AudioManager(int maxChannels = 1024);

			//this function plays a sound directly without a channel
			//example of use case: PlayAudioOneShot(assetManager_.GetSound("Roblox_Oof"), 0.5f);
			void PlayAudioOneShot(FMOD::Sound const& sound, float volume = 1.0f);
				
			//this function creates and plays a new audio channel
			//also allows the audio system to directly change the properties
				//store channel in each audio component
				//channel->setVolume(1.0f);
				//channel->setPitch(1.0f);
				//channel->setPan(0.0f);
				//channel->stop();
				//channel->setPaused(true);
				//channel->setPaused(false);
			FMOD::Channel* CreateAudioChannel(FMOD::Sound const& sound);

			//this function updates the fmod system
			void UpdateFMODSystem();

			//this function checks the result of FMOD functions
			void CheckFMODResult(FMOD_RESULT result);

			//returns the FMOD::System by reference
			FMOD::System& GetSystem() { return *system_; };

			// get and sets the volume of the system
			void SetMasterVolume(float volume);
			float GetMasterVolume() const;

			//this function sets up the 3d audio listener attributes
			//void Set3DListenerAndOrientation(const Vector3D& positionOfAudio = Vector3D{ 0, 0, 0 }, float volume = 0.0f);
			//FMOD_VECTOR VectorToFMOD(const Vector3D& vPosition);

			//type aliases
			//typedef std::map<std::string, FMODSoundPtr> SoundMap;	//
			//typedef std::map<int, FMODChannelPtr> ChannelMap;		//key int

			//maps
			//SoundMap mSounds;
			//ChannelMap mChannels;//each FMODChannelPtr represents an audio instance currently being played
			//FMOD_VECTOR vector;	//struct with x, y, and z. meant for 3d space
			//int TotalChannelIDs = 0;

			// clear audio manager
			void Clear();

		private:
			FMODSystemPtr system_;
			std::unordered_map<std::string, FMODChannelPtr> soundMap_;
	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__