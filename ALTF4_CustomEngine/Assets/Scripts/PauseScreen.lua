local PauseScreen = {}

local isPaused = false
local transformData = {}

function PauseScreen:Start(identifier)
	local data = GetObjectData(identifier)
	isPaused = false

	transformData.backgroundPosition = Vector2D(data["backgroundPosX"], data["backgroundPosY"])
	transformData.quitButtonPosition = Vector2D(data["quitButtonPosX"], data["quitButtonPosY"])

	local background = FindObject("PauseScreen_Background")
	transformData.backgroundTransform = GetTransform(background)
	transformData.defaultBackgroundPosition = Vector2D(-1000, -1000)

	local quitButton = FindObject("PauseScreen_QuitButton")
	transformData.quitButtonTransform = GetTransform(quitButton)
	transformData.defaultQuitButtonPosition = Vector2D(-1000, -1000)
end

function PauseScreen:Update(identifier)
	local cameraPosition = GetCameraPosition()

	if Input:CheckKeyTriggered(KEY_ESCAPE) then
		if isPaused then
			isPaused = false
		else
			isPaused = true
		end
	end

	if isPaused then
		transformData.quitButtonTransform.position = cameraPosition - transformData.quitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.backgroundPosition
	else
		transformData.quitButtonTransform.position = cameraPosition - transformData.defaultQuitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.defaultBackgroundPosition
	end
end

function PauseScreen:Exit(identifier)
end

return PauseScreen