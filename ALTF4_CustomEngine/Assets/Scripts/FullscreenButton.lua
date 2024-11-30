local FullscreenButton = {}

function FullscreenButton:Start(identifier)
end

function FullscreenButton:Update(identifier)
	local mousePos = Input:CheckMouseWorldPosition()
	local transform = GetTransform(identifier)
	local texture = GetTexture(identifier)
	local fullscreenTick = FindObject("FullscreenTick")
	local fullscreenTickTransform = GetTransform(fullscreenTick)

	if IsPointInBox(mousePos, transform.position, transform.scale) then
		if Input:CheckMouseButtonTriggered(0) then
			PlayAudioOneShot("Unlock", _G.sfxVolume)
			CallExtern("LevelLoader", "SetFullscreen", identifier)
		end
	end

	if _G.fullscreen == 1 then
		fullscreenTickTransform.position.x = 1000
	else
		fullscreenTickTransform.position.x = -1000
	end
end

function FullscreenButton:Exit(identifier)
end

return FullscreenButton