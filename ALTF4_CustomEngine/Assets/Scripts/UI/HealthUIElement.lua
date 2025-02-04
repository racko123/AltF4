--@file		HealthUIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen
--@date		29/01/2024

local HealthUIElement = {}

function HealthUIElement:Start(identifier)
    Log("Player Health:" .. GetGlobalData("PlayerHealth"))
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