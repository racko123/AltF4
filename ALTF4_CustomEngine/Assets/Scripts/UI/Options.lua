--@file     OptionsPopUp.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    Settings
--@date     24/01/2025

--scriptName is Options
local Options = {}
local settingsPopUp
local backButton

--functionName is OpenPopUp
function Options:OpenPopUp(identifier)
	local cameraPosition = GetCameraPosition() 

	--make instance
	settingsPopUp = CreateInstanceWithParams("Background", cameraPosition, "4:BackInterface")	--json name
	
	local bgTexture = GetTexture(settingsPopUp)	--attach a texture to Options.settingsPopUp
	bgTexture.texture = "Options_Background" --png name --the texture to be attached is this png name

	--json name, position of instance, layer
	backButton = CreateInstanceWithParams("BackButton", Vector2D(300, 180), "5:UserInterface")
end

function Options:ClosePopUp(identifier)
	DestroyObject(settingsPopUp)
	DestroyObject(backButton)
end

function Options:Start(identifier)
end

function Options:Update(identifier)
end

function Options:Exit(identifier)
end

return Options