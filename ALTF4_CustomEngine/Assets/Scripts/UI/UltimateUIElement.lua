-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		UltimateUIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen and handle the energy bar
--@date		29/01/2025

local UltimateUIElement = {}

function UltimateUIElement:Start(identifier)
end

function UltimateUIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetUICameraPosition()
	local transform = GetTransform(identifier)
    transform.scale.x = objectData.scaleX * GetGlobalData("PlayerEnergy")
	transform.position = Vector2D(objectData.xPos + cameraPosition.x - objectData.scaleX / 2 + transform.scale.x / 2, objectData.yPos + cameraPosition.y)  
end

function UltimateUIElement:Exit(identifier)
end

return UltimateUIElement