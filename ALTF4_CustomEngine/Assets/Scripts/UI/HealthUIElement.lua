-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		HealthUIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen and switch texture depending on current health
--@date		29/01/2025

local HealthUIElement = {}

function HealthUIElement:Start(identifier)
end

function HealthUIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetUICameraPosition()
	local transform = GetTransform(identifier)
    local texture = GetTexture(identifier)

    if GetGlobalData("PlayerHealth") >= objectData.heart then
        texture.texture = "HUD_Heart"
    else
        texture.texture = "HUD_EmptyHeart"
    end
    
	transform.position = Vector2D(objectData.xPos + cameraPosition.x, objectData.yPos + cameraPosition.y)
end

function HealthUIElement:Exit(identifier)
end

return HealthUIElement