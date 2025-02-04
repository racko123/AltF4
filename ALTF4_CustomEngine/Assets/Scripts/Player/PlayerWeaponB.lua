-- @file		PlayerWeaponB.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       
-- @date		24/01/2024

local PlayerWeaponB = {}

-- Shoot Function
function PlayerWeaponB:Shoot()
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)
    
    -- set position
    local mousePos = Input:CheckMouseWorldPosition()
    local direction = NormaliseVector(mousePos - transform.position)

    -- create bullet
    local bulletInstance = CreateInstanceWithParams("WeaponBBullet", transform.position + direction * 100, "3:Foreground")
    CallExternWithParams("WeaponBBullet", "Initialise", bulletInstance, { velocity = direction * 500, duration = 5, scale = 1 })
end

function PlayerWeaponB:Ultimate()
    local player = FindObject("Player_Instance")
    local transform = GetTransform(player)
    
    -- set position
    local mousePos = Input:CheckMouseWorldPosition()
    local direction = NormaliseVector(mousePos - transform.position)

    -- create bullet
    local bulletInstance = CreateInstanceWithParams("WeaponBBullet", transform.position + direction * 150, "3:Foreground")
    CallExternWithParams("WeaponBBullet", "Initialise", bulletInstance, { velocity = direction * 200, duration = 10, scale = 3 })
end

function PlayerWeaponB:Start(identifier)
    SetGlobalData("PlayerEnergy", 1.0)
    SetGlobalData("PlayerDamage",1.0)
end

function PlayerWeaponB:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    -- regenerate ultimate energy
    local currentEnergy = GetGlobalData("PlayerEnergy")
    if currentEnergy < 1.0 then
        currentEnergy = currentEnergy + DeltaTime() / 10.0
        if currentEnergy > 1.0 then
            currentEnergy = 1.0
        end
        SetGlobalData("PlayerEnergy", currentEnergy)
    end 

    if Input:CheckMouseButtonTriggered(LEFT_MOUSE) then
        PlayerWeaponB:Shoot()
    end

    if Input:CheckMouseButtonTriggered(RIGHT_MOUSE) and GetGlobalData("PlayerEnergy") >= 1.0 then
        SetGlobalData("PlayerEnergy", 0)
        PlayerWeaponB:Ultimate()
    end
end

function PlayerWeaponB:Exit(identifier)
end

return PlayerWeaponB