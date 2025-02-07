-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		WeaponABullet.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       Handles bullet logic for weapon A
-- @date		24/01/2025

local WeaponABullet = {}
local WeaponABulletTimer = {}

function WeaponABullet:Initialise(identifier, params)
    -- set velocity
    local physics = GetPhysics(identifier)
    physics.velocity = params.velocity

    -- start a timer
    local timer = GetTimer(identifier)
    timer.duration = params.duration
    timer:Start()

    -- add as a collidable
    AddObjectToLayer(identifier, "MainCollision")
end

function WeaponABullet:Start(identifier)
    WeaponABulletTimer[identifier] = { timer = -2.0 * DeltaTime(), maxTimer = 0.1 }
end

function WeaponABullet:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    local collision = GetCollision(identifier)
    local timer = GetTimer(identifier)
    local animation = GetAnimation(identifier)
    local transform = GetTransform(identifier)

    WeaponABulletTimer[identifier].timer = WeaponABulletTimer[identifier].timer + DeltaTime()
    -- timer runs out
    if not timer:IsActive() then
        local instance = CreateInstanceWithParams("WeaponABulletImpact", transform.position, "3:Foreground")
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
        DestroyObject(identifier)
        return
    end

    -- bullet hits
    if collision:IsColliding() then 
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 2 then
                if WeaponABulletTimer[identifier].timer > WeaponABulletTimer[identifier].maxTimer then
                    CreateInstanceWithParams("WeaponABulletImpact", transform.position, "3:Foreground")
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
                    WeaponABulletTimer[identifier].timer = 0
                -- spawn in a wall, remove it to prevent weird collisions
                elseif WeaponABulletTimer[identifier].timer < 0 then
                    CreateInstanceWithParams("WeaponABulletImpact", transform.position, "3:Foreground")
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
                    DestroyObject(identifier)
                    return
                end
            end

            if targetTransform.tag == 0 or targetTransform.tag == 1 then
                local instance = CreateInstanceWithParams("WeaponABulletImpact", targetTransform.position, "3:Foreground")
                local instanceTransform = GetTransform(instance)
                instanceTransform.scale = instanceTransform.scale * 2
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_ImpactEnemy" })
                DestroyObject(identifier)
            end
        end
    end
end

function WeaponABullet:Exit(identifier)
end

return WeaponABullet