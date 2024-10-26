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

// Provides the FMOD Error Checks
// Included here since it can only be included where FMOD_ErrorString is used
#include <fmod_errors.h>

//===================//
//  DEFINITION
//===================//

namespace Engine
{
    AudioManager::AudioManager(int maxChannels) : system(nullptr, FMODSystemDeleter())
    {
        FMOD::System* newSystem = nullptr;

        //create FMOD system
        FMOD_RESULT result = FMOD::System_Create(&newSystem);
        CheckFMODResult(result);

        //initialize FMOD system
        result = newSystem->init(maxChannels, FMOD_INIT_NORMAL, nullptr);
        CheckFMODResult(result);

        //move newSystem to system
        system.reset(newSystem);
    }

    void AudioManager::PlayAudioOneShot(FMOD::Sound const& sound, float volume)
    {
        FMOD::Channel* channel = nullptr;

        //plays a sound
        //(Sound *sound, ChannelGroup *channelgroup, bool paused, Channel **channel);
        FMOD_RESULT result = system->playSound(const_cast<FMOD::Sound*>(&sound), nullptr, false, &channel);
        //set volume later
        CheckFMODResult(result);    //check if the audio was played successfully
        if (channel != nullptr)         //if something is playing,
        {
            if (volume >= 0.f && volume <= 1.f)
            {
                channel->setVolume(volume); //set the volume of that channel
            }
            else
            {
                channel->setVolume(1.f);
            }
        }

        // channel is discarded
        // the audio will be played until the end and cannot be modified
    }   

    FMODChannelPtr AudioManager::CreateAudioChannel(FMOD::Sound const& sound)
    {
        FMOD::Channel* channel = nullptr;
        //plays a sound
        //(Sound *sound, ChannelGroup *channelgroup, bool paused, Channel **channel);
        FMOD_RESULT result = system->playSound(const_cast<FMOD::Sound*>(&sound), nullptr, false, &channel);
        CheckFMODResult(result);    //check if the audio was played successfully
        //return the channel for this audio channel, can be used to modify
        return FMODChannelPtr(channel, FMODChannelDeleter());
    }

    void AudioManager::CheckFMODResult(FMOD_RESULT result)
    {
        if (result != FMOD_OK)  //FMOD_OK means no errors. if there are errors,
        {
            std::ostringstream oss;
            oss << "FMOD Error: " << FMOD_ErrorString(result);  //print error string to the output stream
            THROW_ERROR(oss.str());                             //and throw error
        }
    }

} // end of namespace Engine