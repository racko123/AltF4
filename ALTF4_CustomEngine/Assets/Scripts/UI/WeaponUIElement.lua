-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		WeaponUIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen and change texture depending on the current weapon equipped
--@date		29/01/2025

local WeaponUIElement = {}

function WeaponUIElement:Start(identifier)
end

function WeaponUIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetUICameraPosition()
	local transform = GetTransform(identifier)
    local texture = GetTexture(identifier)

    if GetGlobalData("PlayerWeapon") == 1 then
        texture.texture = "HUD_WeaponA"
    elseif GetGlobalData("PlayerWeapon") == 2 then
        texture.texture = "HUD_WeaponB"
    end

	transform.position = Vector2D(objectData.xPos + cameraPosition.x, objectData.yPos + cameraPosition.y)
end

function WeaponUIElement:Exit(identifier)
end

return WeaponUIElement