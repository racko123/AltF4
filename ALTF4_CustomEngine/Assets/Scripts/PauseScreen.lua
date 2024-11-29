local PauseScreen = {}

local transformData = {}

function PauseScreen:Start(identifier)
	local data = GetObjectData(identifier)

	transformData.backgroundPosition = Vector2D(data["backgroundPosX"], data["backgroundPosY"])
    transformData.resumeButtonPosition = Vector2D(data["resumeButtonPosX"], data["resumeButtonPosY"])
    transformData.restartButtonPosition = Vector2D(data["restartButtonPosX"], data["restartButtonPosY"])
	transformData.quitButtonPosition = Vector2D(data["quitButtonPosX"], data["quitButtonPosY"])
    
	local background = FindObject("PauseScreen_Background")
	transformData.backgroundTransform = GetTransform(background)
	transformData.defaultBackgroundPosition = Vector2D(-1000, -1000)

    local resumeButton = FindObject("PauseScreen_ResumeButton")
	transformData.resumeButtonTransform = GetTransform(resumeButton)
	transformData.defaultResumeButtonPosition = Vector2D(-1000, -1000)

    local restartButton = FindObject("PauseScreen_RestartButton")
	transformData.restartButtonTransform = GetTransform(restartButton)
	transformData.defaultRestartButtonPosition = Vector2D(-1000, -1000)

	local quitButton = FindObject("PauseScreen_QuitButton")
	transformData.quitButtonTransform = GetTransform(quitButton)
	transformData.defaultQuitButtonPosition = Vector2D(-1000, -1000)
end

function PauseScreen:Update(identifier)
	local cameraPosition = GetCameraPosition()

	if Input:CheckKeyTriggered(KEY_ESCAPE) then
		if _G.currentGameState == 2 then
            _G.currentGameState = 1
        elseif _G.currentGameState == 1 then
            _G.currentGameState = 2
		end
	end

	if _G.currentGameState == 2 then
        transformData.resumeButtonTransform.position = cameraPosition - transformData.resumeButtonPosition
        transformData.restartButtonTransform.position = cameraPosition - transformData.restartButtonPosition
		transformData.quitButtonTransform.position = cameraPosition - transformData.quitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.backgroundPosition
	else
        transformData.resumeButtonTransform.position = cameraPosition - transformData.defaultResumeButtonPosition
        transformData.restartButtonTransform.position = cameraPosition - transformData.defaultRestartButtonPosition
		transformData.quitButtonTransform.position = cameraPosition - transformData.defaultQuitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.defaultBackgroundPosition
	end
end

function PauseScreen:Exit(identifier)
end

return PauseScreen