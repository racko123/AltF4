-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		PlayerWeaponA.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       Handles weapon A's firing and ultimate
-- @date		24/01/2025

local PlayerWeaponA = {}

-- default values
local ultimateCooldown = 3.0
local weaponDamage = 1.0
local fireSpeed = 2.0

-- calculated
local timeBetweenBullet

-- Shoot Function
function PlayerWeaponA:Shoot(identifier)
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)
    
    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Shoot " .. RandomInt(1, 6) })

    -- set position
    local mousePos = Input:CheckMouseWorldPosition()
    local direction = NormaliseVector(mousePos - transform.position)

    -- create bullet
    local bulletInstance = CreateInstanceWithParams("WeaponABullet", transform.position + direction * 100, "3:Foreground")
    CallExternWithParams("WeaponABullet", "Initialise", bulletInstance, { velocity = direction * 1000, duration = 5 })
end

function PlayerWeaponA:Ultimate(identifier)
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)

    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Ultimate 1" })

    -- direction towards mouse
    local mousePos = Input:CheckMouseWorldPosition()
    local baseDirection = NormaliseVector(mousePos - transform.position)

    -- fan properties
    local bulletCount = 5
    local spreadAngle = 90
    local startAngle = -spreadAngle / 2

    -- shoot in a fan pattern
    for i = 0, bulletCount - 1 do
        local angleOffset = startAngle + (i / (bulletCount - 1)) * spreadAngle
        local radianOffset = math.rad(angleOffset)
        local rotatedDirection = RotateVector(baseDirection, radianOffset)
        local bulletInstance = CreateInstanceWithParams("WeaponABullet", transform.position + rotatedDirection * 100, "3:Foreground")
        CallExternWithParams("WeaponABullet", "Initialise", bulletInstance, { velocity = rotatedDirection * 1000, duration = 5 })
    end
end

function PlayerWeaponA:Start(identifier)
    SetGlobalData("PlayerEnergy", 1.0)
    SetGlobalData("PlayerDamage", weaponDamage)
    SetGlobalData("PlayerFireSpeed", fireSpeed)
    timeBetweenBullet = 0
end

function PlayerWeaponA:Update(identifier)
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
        PlayerWeaponA:Shoot(identifier)
        timeBetweenBullet = 1.0 / GetGlobalData("PlayerFireSpeed")
    end

    if Input:CheckMouseButtonTriggered(RIGHT_MOUSE) and GetGlobalData("PlayerEnergy") >= 1.0 then
        SetGlobalData("PlayerEnergy", 0)
        PlayerWeaponA:Ultimate(identifier)
    end
end

function PlayerWeaponA:Exit(identifier)
end

return PlayerWeaponA