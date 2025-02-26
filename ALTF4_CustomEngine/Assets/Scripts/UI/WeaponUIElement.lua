-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		WeaponUIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen and change texture depending on the current weapon equipped
--@date		29/01/2025

local WeaponUIElement = {}

function WeaponUIElement:Start(identifier)
    local texture = GetTexture(identifier)
    if GlobalDataExist("StartingWeapon") == false then
        texture.texture = "HUD_WeaponA"
    else
        local weaponString = GetGlobalData("StartingWeapon")
        local extracted = weaponString:gsub("Player", "")
        local hudString = "HUD_" .. extracted
        texture.texture = hudString
    end

    local weapon = FindObject("WeaponLogic")
    WeaponUIElement[identifier] = 
    {
        currentWeaponIdentifier = weapon
    }
end

function WeaponUIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetUICameraPosition()
	local transform = GetTransform(identifier)
    local texture = GetTexture(identifier)

    
    local weaponName = GetBehaviourName(WeaponUIElement[identifier].currentWeaponIdentifier)
    local extracted = weaponName:gsub("Player", "") -- Remove "HUD_"
    local weapon = "HUD_" .. extracted
   
    texture.texture = weapon

	transform.position = Vector2D(objectData.xPos + cameraPosition.x, objectData.yPos + cameraPosition.y)
end

function WeaponUIElement:Exit(identifier)
    WeaponUIElement[identifier] = {}
end

return WeaponUIElement