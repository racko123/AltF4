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

#include <string>
#include <unordered_map>
#include <iostream>

#include "audio_loader.hpp"

// temporary implementation
inline static Engine::AudioLoader TEMP_AUDIO_LOADER;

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
			AudioManager() { Initialise(); }
			~AudioManager() { Terminate(); }

			void LoadAudioFile(std::string const& fileName, AudioType type);

		protected:
			void Initialise();
			void Terminate();

		private:
			FMOD::System* system;
	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__