/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
\log        16/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header  
#include "audio_manager.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
    void AudioManager::LoadAudioFile(std::string const& fileName, AudioType type)
    {
        // Load sound
        FMOD::Sound* soundFile;
        
        FMOD_MODE mode;
        switch (type)
        {
            case AudioType::BGM:
                mode = FMOD_LOOP_NORMAL;
                break;

            case AudioType::SFX:
                mode = FMOD_LOOP_NORMAL;
                break;
        }

        FMOD_RESULT result = system->createSound(fileName.c_str(), mode, nullptr, &soundFile);
        if (result != FMOD_OK) 
        {
            THROW_ERROR("FMOD Error: " + std::string(FMOD_ErrorString(result)));
        }
    }

    void AudioManager::Initialise()
	{
        // Create FMOD system
        FMOD_RESULT result = FMOD::System_Create(&system);
        if (result != FMOD_OK) 
        {
            THROW_ERROR("FMOD Error: " + std::string(FMOD_ErrorString(result)));
        }

        // Initialize FMOD system
        result = system->init(512, FMOD_INIT_NORMAL, nullptr);

        if (result != FMOD_OK) 
        {
            THROW_ERROR("FMOD Error: " + std::string(FMOD_ErrorString(result)));
        }
	}

    void AudioManager::Terminate()
    {
        // Clean up
        system->close();
        system->release();
    }

} // end of namespace Engine