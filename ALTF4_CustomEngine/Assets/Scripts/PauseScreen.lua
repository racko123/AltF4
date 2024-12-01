local PauseScreen = {}

local transformData = {}
local isShowingHowToPlay = false

local howToPlayBackgroundObj
local howToPlayBackButton

function PauseScreen:OpenHowToPlay(identifier)
	isShowingHowToPlay = true
	local cameraPosition = GetCameraPosition() 
	howToPlayBackgroundObj = CreateInstanceWithParams("Background", cameraPosition, "UserInterface")
	local bgTexture = GetTexture(howToPlayBackgroundObj)
	bgTexture.texture = "HowToPlay_Background"

	howToPlayBackButton = CreateInstanceWithParams("HowToPlayBackButton", cameraPosition + Vector2D(-380, 310), "Overlay")

end

function PauseScreen:CloseHowToPlay(identifier)
	DestroyObject(howToPlayBackButton)
	DestroyObject(howToPlayBackgroundObj)
	isShowingHowToPlay = false	
end

function PauseScreen:Start(identifier)
	local data = GetObjectData(identifier)

	transformData.backgroundPosition = Vector2D(data["backgroundPosX"], data["backgroundPosY"])
    transformData.resumeButtonPosition = Vector2D(data["resumeButtonPosX"], data["resumeButtonPosY"])
	transformData.restartButtonPosition = Vector2D(data["restartButtonPosX"], data["restartButtonPosY"])
	transformData.howToPlayButtonPosition = Vector2D(data["howToPlayButtonPosX"], data["howToPlayButtonPosY"])
    transformData.mainMenuButtonPosition = Vector2D(data["mainMenuButtonPosX"], data["mainMenuButtonPosY"])
	transformData.quitButtonPosition = Vector2D(data["quitButtonPosX"], data["quitButtonPosY"])
    
	local background = FindObject("PauseScreen_Background")
	transformData.backgroundTransform = GetTransform(background)
	transformData.defaultBackgroundPosition = Vector2D(-1000, -1000)

    local resumeButton = FindObject("PauseScreen_ResumeButton")
	transformData.resumeButtonTransform = GetTransform(resumeButton)
	transformData.defaultResumeButtonPosition = Vector2D(-1000, -1000)

	local howToPlayButton = FindObject("PauseScreen_HowToPlayButton")
	transformData.howToPlayButtonTransform = GetTransform(howToPlayButton)
	transformData.defaultHowToPlayButtonPosition = Vector2D(-1000, -1000)

    local restartButton = FindObject("PauseScreen_RestartButton")
	transformData.restartButtonTransform = GetTransform(restartButton)
	transformData.defaultRestartButtonPosition = Vector2D(-1000, -1000)

	local mainMenuButton = FindObject("PauseScreen_MainMenuButton")
	transformData.mainMenuButtonTransform = GetTransform(mainMenuButton)
	transformData.defaultMainMenuButtonPosition = Vector2D(-1000, -1000)

	local quitButton = FindObject("PauseScreen_QuitButton")
	transformData.quitButtonTransform = GetTransform(quitButton)
	transformData.defaultQuitButtonPosition = Vector2D(-1000, -1000)
end

function PauseScreen:Update(identifier)
	local cameraPosition = GetCameraPosition()

	if isShowingHowToPlay == false and _G.isQuitting == false then
		if Input:CheckKeyTriggered(KEY_ESCAPE) then
			if _G.currentGameState == 2 then
				_G.currentGameState = 1
			elseif _G.currentGameState == 1 then
				_G.currentGameState = 2
			end
		end
	end

	if _G.currentGameState == 2 and isShowingHowToPlay == false and _G.isQuitting == false then
        transformData.resumeButtonTransform.position = cameraPosition - transformData.resumeButtonPosition
		transformData.howToPlayButtonTransform.position = cameraPosition - transformData.howToPlayButtonPosition
        transformData.restartButtonTransform.position = cameraPosition - transformData.restartButtonPosition
		transformData.mainMenuButtonTransform.position = cameraPosition - transformData.mainMenuButtonPosition
		transformData.quitButtonTransform.position = cameraPosition - transformData.quitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.backgroundPosition
	else
        transformData.resumeButtonTransform.position = cameraPosition - transformData.defaultResumeButtonPosition
		transformData.howToPlayButtonTransform.position = cameraPosition - transformData.defaultHowToPlayButtonPosition
        transformData.restartButtonTransform.position = cameraPosition - transformData.defaultRestartButtonPosition     
		transformData.mainMenuButtonTransform.position = cameraPosition - transformData.defaultMainMenuButtonPosition
		transformData.quitButtonTransform.position = cameraPosition - transformData.defaultQuitButtonPosition
		transformData.backgroundTransform.position = cameraPosition - transformData.defaultBackgroundPosition
	end
end

function PauseScreen:Exit(identifier)
end

return PauseScreen