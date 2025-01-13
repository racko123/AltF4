--@file		AudioManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Handles audio and playing of sounds
--@date		13/01/2024

local AudioManager = {}

---------------
-- FUNCTIONS --
---------------

function AudioManager:SetBGMVolume(identifier, table)
	-- set new values
	SetGlobalData("BGMVolume", table[1])

	-- update audio component
	audio = GetAudio(identifier)
	audio:SetVolume(bgmVolume)
end

function AudioManager:SetSFXVolume(identifier, table)
	-- set new values
	SetGlobalData("SFXVolume", table[1])
end

function AudioManager:PlaySound(identifier, table)
	PlayAudioOneShot(table[1], GetGlobalData("SFXVolume"))
end

-----------
-- OTHER --
-----------

function AudioManager:Start(identifier)
	-- get data from data component
	local data = GetObjectData(identifier)

	-- set up global data for volume control
	if not GlobalDataExist("MasterVolume") then
		SetGlobalData("MasterVolume", data.masterVolume)
		SetGlobalData("BGMVolume", data.bgmVolume)
		SetGlobalData("SFXVolume", data.sfxVolume)
	end

	-- set up master volume
	SetMasterVolume(data.masterVolume)

	-- set up audio component
	audio = GetAudio(identifier)
	audio:SetUp(data.bgmFile, data.bgmVolume, true, true)
end

function AudioManager:Update(identifier)
end

function AudioManager:Exit(identifier)
end

return AudioManager