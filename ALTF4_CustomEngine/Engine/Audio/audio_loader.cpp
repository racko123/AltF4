/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
@file    	audio_loader.hpp
@author  	Ang Zi Hui (a.zihui@digipen.edu)
@brief    	This file contains function declarations for functions that will
			deal with loading audio files.
@log		26/08/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS
//===================//

// Main header
#include "audio_loader.hpp"

namespace Engine
{
    //AudioLoader::AudioLoader();

    //this function loads audio into the map using the asset id as the key
    //void AudioLoader::LoadAudio(AudioManager& manager, size_t assetID, const std::string& filePath)
    //{
    //    FMOD::Sound* sound = nullptr;
    //
    //    //load the audio file
    //    FMOD_RESULT result = manager.fmodSystem_->createSound(filePath.c_str(), FMOD_DEFAULT, nullptr, &sound);
    //
    //    if (result != FMOD_OK)
    //    {
    //        throw std::runtime_error("Failed to load audio file: " + filePath);
    //    }
    //
    //    //store the loaded sound in the map using unique_ptr
    //    audioMap_[assetID] = std::make_unique<FMOD::Sound>(sound);
    //}
    //
    ////this function gets a reference to the loaded audio file based on the asset id
    //FMOD::Sound& AudioLoader::GetAudio(size_t assetID)
    //{
    //    auto it = audioMap_.find(assetID);
    //    if (it == audioMap_.end())
    //    {
    //        throw std::runtime_error("Audio asset could not be found for the asset id: " + std::to_string(assetID));
    //    }
    //
    //    return *(it->second); //returns a reference to the sound
    //}
}