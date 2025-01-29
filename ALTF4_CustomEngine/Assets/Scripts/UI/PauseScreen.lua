--@file     PauseScreen.lua
--@author   
--@brief    
--@date     

local PauseScreen = {}

local pauseBackground

function PauseScreen:OpenPrompt(identifier)
	local cameraPosition = GetCameraPosition()
	pauseBackground = CreateInstanceWithParams("Background", cameraPosition, "6:FrontInterface")
	local texture = GetTexture(pauseBackground)
	texture.texture = "Pause_Background"
    
end

function PauseScreen:ClosePrompt(identifier)
	DestroyObject(pauseBackground)
end

function PauseScreen:Start(identifier) 
end

function PauseScreen:Update(identifier)
end

function PauseScreen:Exit(identifier)  
end

return PauseScreen
