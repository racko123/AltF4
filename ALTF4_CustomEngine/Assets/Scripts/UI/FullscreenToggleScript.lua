-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     FullscreenToggleScript.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    This file handles the fullscreen toggle functionality.
--@date     29/01/2025

local FullscreenToggle = {}
local isFullscreen = true

function FullscreenToggle:Start(identifier)
	local checkboxData = GetObjectData(identifier)
	local checkmark = FindObject("Checkmark")	--find the game object called Checkmark in the editor
	local checkmarkTransform = GetTransform(checkmark)

	if isFullscreen == true then
        checkmarkTransform.position.x = checkboxData.shownXPosition
    else
        checkmarkTransform.position.x = checkboxData.hiddenXPosition
    end
end

function FullscreenToggle:SwitchFullscreenMode(shownXPosition, hiddenXPosition)
	local checkmark = FindObject("Checkmark")	--find the game object called Checkmark in the editor
	local checkmarkTransform = GetTransform(checkmark)

	--change from fullscreen to windowed mode
	if isFullscreen == true then
		isFullscreen = false
		SetWindowed()
		checkmarkTransform.position.x = hiddenXPosition

	--change from windowed mode to fullscreen
	else
		isFullscreen = true
		SetFullscreen()
		checkmarkTransform.position.x = shownXPosition
	end
end

function FullscreenToggle:Update(identifier)
	local mousePosition = Input:CheckMouseWorldPosition()
	local transform = GetTransform(identifier)
	local checkboxData = GetObjectData(identifier)

	if IsPointInBox(mousePosition, transform.position, transform.scale) then
		if Input:CheckMouseButtonTriggered(0) then
			CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
			FullscreenToggle:SwitchFullscreenMode(checkboxData.shownXPosition, checkboxData.hiddenXPosition)
		end
	end
end

function FullscreenToggle:Exit(identifier)
end

return FullscreenToggle