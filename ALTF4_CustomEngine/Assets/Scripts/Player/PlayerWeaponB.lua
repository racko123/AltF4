-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		PlayerWeaponB.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       Handles weapon B's firing and ultimate
-- @date		24/01/2025

local PlayerWeaponB = {}

-- default values
local ultimateCooldown = 10.0
local weaponDamage = 1.0
local fireSpeed = 1.0

-- calculated
local timeBetweenBullet

-- Shoot Function
function PlayerWeaponB:Shoot(identifier)
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)
    
    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Shoot " .. RandomInt(1, 6) })

    -- set position
    local mousePos = Input:CheckMouseWorldPosition()
    local direction = NormaliseVector(mousePos - transform.position)

    -- create bullet
    local bulletInstance = CreateInstanceWithParams("WeaponBBullet", transform.position + direction * 100, "3:Foreground")
    CallExternWithParams("WeaponBBullet", "Initialise", bulletInstance, { velocity = direction * 500, duration = 0.5, scale = 1 })
end

function PlayerWeaponB:Ultimate(identifier)
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)
    
    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Ultimate 1" })

    -- set position
    local mousePos = Input:CheckMouseWorldPosition()
    local direction = NormaliseVector(mousePos - transform.position)

    -- create bullet
    local bulletInstance = CreateInstanceWithParams("WeaponBBullet", transform.position + direction * 200, "3:Foreground")
    CallExternWithParams("WeaponBBullet", "Initialise", bulletInstance, { velocity = direction * 300, duration = 1, scale = 5 })
end

function PlayerWeaponB:Start(identifier)
    SetGlobalData("PlayerEnergy", 1.0)
    SetGlobalData("PlayerDamage", weaponDamage)
    SetGlobalData("PlayerFireSpeed", fireSpeed)
    timeBetweenBullet = 0
end

function PlayerWeaponB:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    -- regenerate ultimate energy
    local currentEnergy = GetGlobalData("PlayerEnergy")
    if currentEnergy < 1.0 then
        currentEnergy = currentEnergy + DeltaTime() / ultimateCooldown
        if currentEnergy > 1.0 then
            currentEnergy = 1.0
        end
        SetGlobalData("PlayerEnergy", currentEnergy)
    end 

    if timeBetweenBullet > 0.0 then
        timeBetweenBullet = timeBetweenBullet - DeltaTime()
    end

    if (Input:CheckMouseButtonTriggered(LEFT_MOUSE) or Input:CheckMouseButtonHeld(LEFT_MOUSE)) and timeBetweenBullet <= 0.0 then
        PlayerWeaponB:Shoot(identifier)
        timeBetweenBullet = 1.0 / GetGlobalData("PlayerFireSpeed")
    end

    if Input:CheckMouseButtonTriggered(RIGHT_MOUSE) and GetGlobalData("PlayerEnergy") >= 1.0 then
        SetGlobalData("PlayerEnergy", 0)
        PlayerWeaponB:Ultimate(identifier)
    end
end

function PlayerWeaponB:Exit(identifier)
end

return PlayerWeaponB