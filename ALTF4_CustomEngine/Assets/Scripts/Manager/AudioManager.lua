--@file		AudioManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Handles audio and playing of sounds
--@date		13/01/2024

local AudioManager = {}

---------------
-- FUNCTIONS --
---------------

local audioManagerIdentifier

function AudioManager:SetBGMVolume(identifier, table)
	-- set new values
	SetGlobalData("BGMVolume", table.volume)

	print("Audio Manager's Global BGM data: " .. table.volume)

	-- update audio component
	local audio = GetAudio(audioManagerIdentifier)
	audio:SetVolume(table.volume)
end

function AudioManager:SetSFXVolume(identifier, table)
	-- set new values
	SetGlobalData("SFXVolume", table.volume)

	print("Audio Manager's Global SFX data: " .. table.volume)
end

function AudioManager:PlaySound(identifier, table)
	if not table.multiplier then
		table.multiplier = 1
	end
	PlayAudioOneShot(table.soundFile, GetGlobalData("SFXVolume") * table.multiplier)
end

-----------
-- OTHER --
-----------

function AudioManager:Start(identifier)
	-- get data from data component
	local data = GetObjectData(identifier)

	audioManagerIdentifier = identifier

	-- set up global data for volume control
	if not GlobalDataExist("MasterVolume") then
		SetGlobalData("MasterVolume", data.masterVolume)
		SetGlobalData("BGMVolume", data.bgmVolume)
		SetGlobalData("SFXVolume", data.sfxVolume)
		SetMasterVolume(data.masterVolume)
	end

	-- set up audio component
	audio = GetAudio(identifier)
	audio:SetUp(data.bgmFile, GetGlobalData("BGMVolume"), true, true)

	if data.persist then
		audio:SetCurrentPosition(GetGlobalData("CurrentBGMPosition"))
	end
end

function AudioManager:Update(identifier)
	local audio = GetAudio(identifier)
	SetGlobalData("CurrentBGMPosition", audio:GetCurrentPosition())
end

function AudioManager:Exit(identifier)
end

return AudioManager