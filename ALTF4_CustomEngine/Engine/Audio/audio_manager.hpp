/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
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
	enum class AudioType : char
	{
		BGM,
		SFX
	};

	class AudioManager
	{
		public:
			//default constructor for AudioManager class
			AudioManager();

			//default destructor for AudioManager class
			~AudioManager();

			//this function loads an audio file
			void LoadAudioFile(std::string const& fileName, AudioType type = AudioType::SFX);

			//this function plays an audio file
			void PlayAudioFile(std::string const& fileName, float volume = 1.0f);

		//functions under protected can only be called by the AudioManager class and any classes that inherit from it
		protected:
			//this function checks the result of FMOD functions
			void CheckFMODResult(FMOD_RESULT result);

			//this function initialises the FMOD system
			void Initialise(int maxChannels = 512);

			//this function terminates the FMOD system
			void Terminate();

		private:
			FMOD::System* system;
			std::map<std::string, FMOD::Sound*> audioMap;	//map to store audio by their name
	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__