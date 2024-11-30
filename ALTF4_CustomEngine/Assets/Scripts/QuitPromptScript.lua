local QuitPromptScript = {}

_G.isQuitting = false

local quitPromptBackground
local yesButton
local noButton

function QuitPromptScript:OpenPrompt(identifier)
	isQuitting = true
	local cameraPosition = GetCameraPosition() 
	quitPromptBackground = CreateInstanceWithParams("Background", cameraPosition, "UserInterface")
	local bgTexture = GetTexture(quitPromptBackground)
	bgTexture.texture = "QuitGame_Background"

	yesButton = CreateInstanceWithParams("YesButton", cameraPosition + Vector2D(-200, 110), "Overlay")
	noButton = CreateInstanceWithParams("NoButton", cameraPosition + Vector2D(200, 110), "Overlay")
end

function QuitPromptScript:ClosePrompt(identifier)
	DestroyObject(quitPromptBackground)
	DestroyObject(noButton)
	DestroyObject(yesButton)
	isQuitting = false	
end

function QuitPromptScript:Start(identifier)
end

function QuitPromptScript:Update(identifier)
end

function QuitPromptScript:Exit(identifier)
end

return QuitPromptScript