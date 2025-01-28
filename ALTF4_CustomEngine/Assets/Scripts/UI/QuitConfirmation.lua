--@file     QuitConfirmation.lua
--@author   Hermione See (h.see@digipen.edu)
--@brief    Quit Confirmation
--@date     24/01/2025

local QuitConfirmation = {}

local quitConfirmationBg
local noButton
local yesButton

function QuitConfirmation:OpenPrompt(identifier)

	-- get player's current position
	local cameraPosition = GetCameraPosition()

	-- CreateInstanceWithParams(instanceName, position, layerName)
	quitConfirmationBg = CreateInstanceWithParams("Background", cameraPosition, "4:BackInterface")
	
	-- background texture for comfirmation prompt
	local bgTexture = GetTexture(quitConfirmationBg)
	bgTexture.texture = "QuitConfirmation_Background"

	noButton = CreateInstanceWithParams("NoButton", cameraPosition + Vector2D(200, 110), "5:UserInterface")
	yesButton = CreateInstanceWithParams("YesButton", cameraPosition + Vector2D(-200, 110), "5:UserInterface")

end

function QuitConfirmation:ClosePrompt(identifier)
	DestroyObject(quitConfirmationBg)
	DestroyObject(noButton)
	DestroyObject(yesButton)
end

function QuitConfirmation:Start(identifier)
end

function QuitConfirmation:Update(identifier)
end

function QuitConfirmation:Exit(identifier)
end

return QuitConfirmation
