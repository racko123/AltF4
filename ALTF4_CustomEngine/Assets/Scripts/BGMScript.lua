local BGMScript = {}
	
	local masterVolume = 1.0
	local bgmVolume = 0.5
	local sfxVolume = 0.5
	local volumeSteps = 0.1
	local bgm = "BGM1_WIP"

function BGMScript:Start(identifier)
	SetMasterVolume(masterVolume)
	local audio = GetAudio(identifier)
	audio:SetUp(bgm, bgmVolume, true, true)
	CallExtern("PlayerScript", "Test", 69)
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
	if Input:CheckKeyTriggered(KEY_P) then
		audio:Toggle()
	end

	-- play sounds (2 sfx via key bind), +1 sfx when character walks
	if Input:CheckKeyTriggered(KEY_1) then
		PlayAudioOneShot("Electricity_Spark", sfxVolume)
	elseif Input:CheckKeyTriggered(KEY_2) then
		PlayAudioOneShot("Unlock", sfxVolume)
	end
end

function BGMScript:Exit(identifier)
end

return BGMScript