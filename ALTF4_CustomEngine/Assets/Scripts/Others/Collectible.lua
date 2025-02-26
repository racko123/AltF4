-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		Collectible.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Collectible by player
--@date		05/02/2025

local Collectible = {}
local CollectibleData = {}

function Collectible:Set(identifier, table)
    CollectibleData[identifier] = { collectibleType = table.collectibleType }
    local texture = GetTexture(identifier)
    texture.texture = table.collectibleTexture

    local transform = GetTransform(identifier)
    CollectibleData[identifier].scale = Vector2D(transform.scale.x, transform.scale.y)
    CollectibleData[identifier].minY = transform.position.y - 10
    CollectibleData[identifier].maxY = transform.position.y + 10
    transform.scale = Vector2D(0, 0)
end

function Collectible:Start(identifier)
    --CallExternWithParams("DropShadow", "Create", identifier, {
    --    scale = Vector2D(80, 20),
    --    offset = Vector2D(0, 60)
    --})

    local data = GetObjectData(identifier)
    local transform = GetTransform(identifier)

    if data.collectibleType then
        CollectibleData[identifier] = { collectibleType = data.collectibleType }      
        CollectibleData[identifier].scale = Vector2D(transform.scale.x, transform.scale.y)
        CollectibleData[identifier].minY = transform.position.y - 10
        CollectibleData[identifier].maxY = transform.position.y + 10
    end

    transform.scale = Vector2D(0, 0)
end

function Collectible:Update(identifier)
    local collision = GetCollision(identifier)
    local transform = GetTransform(identifier)
    local player = FindObject("Player_Instance")

    if transform.scale.x < CollectibleData[identifier].scale.x then
        transform.scale = transform.scale + CollectibleData[identifier].scale * DeltaTime() * 2

        if transform.scale.x >= CollectibleData[identifier].scale.x then
            transform.scale = CollectibleData[identifier].scale
            AddObjectToLayer(identifier, "MainCollision")
        end
    end

    transform.position.y = CollectibleData[identifier].minY + (CollectibleData[identifier].maxY - CollectibleData[identifier].minY) * math.sin(GLFWTime())

    if collision:IsColliding() then 
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            if collisionTargets[i] == player then
                
                if CollectibleData[identifier].collectibleType == "PlayerWeaponB" then
                    SetGlobalData("StartingWeapon", "PlayerWeaponB")
                    CallExtern("GameManager", "UpdateWeaponBehaviour", identifier)
                end

                if CollectibleData[identifier].collectibleType == "Heart" then
                    local health = GetGlobalData("PlayerHealth") + 1
                    if health > 3 then
                        health = 3
                    end
                    SetGlobalData("PlayerHealth", health)
                end

                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
                DestroyObject(identifier)
            end
        end
    end
end

function Collectible:Exit(identifier)
    CollectibleData[identifier] = nil
end

return Collectible