-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		Chest.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Chest that spawns a collectible
--@date		05/02/2025

local Chest = {}
local ChestData = {}

function Chest:Start(identifier)
    ChestData[identifier] = { isOpened = false }
end

function Chest:Update(identifier)
    local animation = GetAnimation(identifier)

    if ChestData[identifier].isOpened == true then
        return
    end

    local data = GetObjectData(identifier)
    local transform = GetTransform(identifier)  
    local collision = GetCollision(identifier)
    local player = FindObject("Player_Instance")

    if collision:IsColliding() then 
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            if collisionTargets[i] == player then                   
                animation.current = "chest_open"
                local collectible = CreateInstanceWithParams("Collectible", transform.position + Vector2D(0, -80), "3:Foreground")
                CallExternWithParams("Collectible", "Set", collectible, 
                { 
                    collectibleType = data.collectibleType, 
                    collectibleTexture = data.collectibleTexture
                })
                ChestData[identifier].isOpened = true
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Door_Unlock" })
            end
        end
    end
end

function Chest:Exit(identifier)
    ChestData[identifier] = nil
end

return Chest