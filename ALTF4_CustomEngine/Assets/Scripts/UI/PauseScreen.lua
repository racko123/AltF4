-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     PauseScreen.lua
--@author   Hermione See (h.see@digipen.edu)
--@brief    Pause Screen to pause the game with buttons to return or exit from the game
--@date     30/01/2025

local PauseScreen = {}

local pauseScreenCursor
local pauseBackground

local resumeButton
local restartButton
local howToPlayButton
local mainMenuButton
local quitButton

local howToPlayBg
local howToPlayBackButton

function PauseScreen:OpenPrompt(identifier)

	-- get player's current position
	local cameraPosition = GetCameraPosition()

	-- Create Cursor
	pauseScreenCursor = CreateInstanceWithParams("MenuCursor", cameraPosition, "8:Cursor")

	-- CreateInstanceWithParams(instanceName, position, layerName)
	pauseBackground = CreateInstanceWithParams("Background", cameraPosition, "5:UserInterface")

	-- background texture for pause screen
	local bgTexture = GetTexture(pauseBackground)
	bgTexture.texture = "Pause_Background"

	-- for all buttons on pause screen
	resumeButton = CreateInstanceWithParams("ResumeButton", cameraPosition + Vector2D(0, -150), "5:UserInterface")
	restartButton = CreateInstanceWithParams("RestartButton", cameraPosition + Vector2D(0, -60), "5:UserInterface")
	howToPlayButton = CreateInstanceWithParams("HowToPlayButton", cameraPosition + Vector2D(0, 30), "5:UserInterface")
	mainMenuButton = CreateInstanceWithParams("MainMenuButton", cameraPosition + Vector2D(0, 120), "5:UserInterface")
	quitButton = CreateInstanceWithParams("QuitGameButton", cameraPosition + Vector2D(0, 210), "5:UserInterface")
    
end

function PauseScreen:ClosePrompt(identifier)
	DestroyObject(pauseScreenCursor)
	DestroyObject(pauseBackground)

	DestroyObject(resumeButton)
	DestroyObject(restartButton)
	DestroyObject(howToPlayButton)
	DestroyObject(mainMenuButton)
	DestroyObject(quitButton)

	if howToPlayBg then
		DestroyObject(howToPlayBg)
		DestroyObject(howToPlayBackButton)
	end

	SetGlobalData("GameState", "Running")
    ProxyResume()

end

function PauseScreen:HowToPlayOverlay(identifier)

	-- get player's current position
	local cameraPosition = GetCameraPosition()

	howToPlayBg = CreateInstanceWithParams("Background", cameraPosition, "6:FrontInterface")

	-- background texture for how to play screen
	local bgTexture = GetTexture(howToPlayBg)
	bgTexture.texture = "HowToPlay_Background"

	howToPlayBackButton = CreateInstanceWithParams("HowToPlayBackButton", cameraPosition - Vector2D(500,-400), "7:Overlay")
	
end

function PauseScreen:CloseHowToPlay(identifier)

	DestroyObject(howToPlayBg)
	DestroyObject(howToPlayBackButton)
end

function PauseScreen:Start(identifier) 
end

function PauseScreen:Update(identifier)
end

function PauseScreen:Exit(identifier)  
end

return PauseScreen
