-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		WeaponBBullet.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       Handles bullet logic for weapon B
-- @date		24/01/2025

local WeaponBBullet = {}

function WeaponBBullet:Initialise(identifier, params)
    -- set velocity
    local physics = GetPhysics(identifier)
    physics.velocity = params.velocity

    -- start a timer
    local timer = GetTimer(identifier)
    timer.duration = params.duration
    timer:Start()

    -- special multiplier
    local transform = GetTransform(identifier)
    transform.scale = Vector2D(transform.scale.x * params.scale, transform.scale.y * params.scale)

    -- add as a collidable
    AddObjectToLayer(identifier, "MainCollision")
end

function WeaponBBullet:Start(identifier)
end

function WeaponBBullet:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    local collision = GetCollision(identifier)
    local timer = GetTimer(identifier)
    local transform = GetTransform(identifier)

    -- timer runs out
    if not timer:IsActive() then
        if transform.scale.x <= 0 then
            DestroyObject(identifier)
        end

        transform.scale = transform.scale - Vector2D(200, 200) * DeltaTime()
    end
end

function WeaponBBullet:Exit(identifier)
end

return WeaponBBullet