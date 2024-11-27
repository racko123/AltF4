local BGMScript = {}

-- global parameters
_G.masterVolume = 1.0
_G.bgmVolume = 0.5
_G.sfxVolume = 0.5

-- local shared parameters
local volumeSteps = 0.1
local audio = nil

function BGMScript:Start(identifier)
	local data = GetObjectData(identifier)
	SetMasterVolume(masterVolume)
	audio = GetAudio(identifier)
	audio:SetUp(data.bgm, bgmVolume, true, true)
end

function BGMScript:SetBGM(identifier, table)
	bgmVolume = table.volume
	audio:SetVolume(bgmVolume)
end

function BGMScript:SetSFX(identifier, table)
	sfxVolume = table.volume
end

function BGMScript:Update(identifier)
	-- master volume control
	if Input:CheckKeyTriggered(KEY_PLUS) then
		masterVolume = masterVolume + volumeSteps
		masterVolume = math.min(masterVolume, 1)
		SetMasterVolume(masterVolume)
		Log("Master Volume Set to " .. masterVolume)
	elseif Input:CheckKeyTriggered(KEY_MINUS) then
		masterVolume = masterVolume - volumeSteps
		masterVolume = math.max(masterVolume, 0)
		SetMasterVolume(masterVolume)
		Log("Master Volume Set to " .. masterVolume)
	end

	-- bgm control
	local audio = GetAudio(identifier)
	if Input:CheckKeyTriggered(KEY_M) then
		audio:Toggle()
	end
end

function BGMScript:Exit(identifier)
end

return BGMScript