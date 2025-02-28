-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		DoorPortal.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Handles the door and portal to the next room
-- @date		05/02/2025

local DoorPortal = {}
local DoorTable = {}
local DoorReward = {}

local open = false
local openSoundPlayed = false

local CloseDoorTop = "Closedoor_up"             -- scale (192, 290)
local CloseDoorBottom = "Closedoor_down"        -- scale (192, 90)
local CloseDoorRight = "Closedoor_right"        -- scale (65, 150)
local CloseDoorLeft = "Closedoor_left"          -- scale (65, 150)

local OpenDoorTop = "Opendoor_up"
local OpenDoorBottom = "Opendoor_down"
local OpenDoorRight = "Opendoor_right"
local OpenDoorLeft = "Opendoor_left"

local weapon = 
{
    "HUD_WeaponA",
    "HUD_WeaponB"
}


function table.find(tbl, value)
    for i, v in ipairs(tbl) do
        if v == value then
            return i -- Return the index if found
        end
    end
    return nil -- Return nil if not found
end


function DoorPortal:OpenDoor(identifier)
    open = true
    openSoundPlayed = false
end


function DoorPortal:Start(identifier)

    -- Get player identifier
    local player = FindObject("Player_Instance")
    if not player then
        Log("Player_Instance not found!")
        return
    end

    -- Get own transform
    local transform = GetTransform(identifier)
    local position = transform.position
    local scale = transform.scale

    -- Get own data
    local data = GetObjectData(identifier)
    if data.id == -1 then
        Log("Please set door spawn point id for object: " .. identifier)
    end

    -- Get own collision
    local collision = GetCollision(identifier)
    local collisionScale = collision.scale

    -- Texture for Open door
    local openDoorTexture = ""

    -- Set texture for open door and collision scale for player collision
    local texture = GetTexture(identifier)
    if GetTextureName(identifier) == CloseDoorTop then
        openDoorTexture = OpenDoorTop
        collisionScale.x = 1
        collisionScale.y = 1
    elseif GetTextureName(identifier) == CloseDoorBottom then
        openDoorTexture = OpenDoorBottom
        collisionScale.x = 1
        collisionScale.y = 2.75
    elseif GetTextureName(identifier) == CloseDoorRight then
        openDoorTexture = OpenDoorRight
        collisionScale.x = 2.2
        collisionScale.y = 1
    elseif GetTextureName(identifier) == CloseDoorLeft then
        openDoorTexture = OpenDoorLeft
        collisionScale.x = 2.2
        collisionScale.y = 1
    else
        Log("Please set valid close door texture")
    end

    -- Get min and max of portal size
    local min = 
    { 
        x = position.x - (scale.x * collisionScale.x / 2), 
        y = position.y - (scale.y * collisionScale.y / 2) 
    }
    local max = 
    { 
        x = position.x + (scale.x * collisionScale.x / 2), 
        y = position.y + (scale.y * collisionScale.y / 2) 
    }

    local weaponIndex
    repeat
        weaponIndex = RandomInt(1, #weapon) -- Generate a random weapon index
    until not table.find(DoorReward, weaponIndex)

    table.insert(DoorReward, weaponIndex)

    DoorTable[identifier] = 
    {
        playerIdentifier = player,
        minSize = min,
        maxSize = max,
        scene = data.scene,
        texture = openDoorTexture,
        id = data.id,
        openTime = 0.3,
        hasOpen = false,
        weapon = weaponIndex
    }





end

function DoorPortal:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    -- Ensure the identifier exists in DoorTable
    local doorData = DoorTable[identifier]
    if not doorData then
        Log("Door Data not found for " .. identifier)
        return
    end

    if open == true then
        if doorData.openTime > 0 then
            doorData.openTime = doorData.openTime - DeltaTime()
        end

        if doorData.openTime <= 0 and doorData.hasOpen == false then
            doorData.hasOpen = true

            -- Set door texture to open
            SetTexture(identifier, DoorTable[identifier].texture)
            -- Play door opening sound
            if openSoundPlayed == false then
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Door_Unlock" })
                openSoundPlayed = true
            end

            -- Show the reward if not last room
            if (doorData.scene ~= "Victory") then
                local transform = GetTransform(identifier)
                local position = transform.position
                local weaponIconID = CreateInstanceWithParams("WeaponIcon", position, "2:Middleground")
                local params = 
                {
                    iconIdentifier = weaponIconID,
                    weapon = weapon[doorData.weapon]
                }
                CallExternWithParams("DoorRewardIcon", "Initialize", identifier, params)
            end

        end
    end

    -- Process collision with player when door has opened
    if doorData.hasOpen == true then
        -- Get the door portal size
        local minSize = doorData.minSize
        local maxSize = doorData.maxSize
        
        -- Get player transform
        local playerTransform = GetTransform(DoorTable[identifier].playerIdentifier)
        local playerPos = playerTransform.position

        -- Check if player collided with portal
        if playerPos.x > minSize.x and playerPos.y > minSize.y and 
        playerPos.x < maxSize.x and playerPos.y < maxSize.y then

            -- Set the portal ID that was used
            SetGlobalData("SpawnID", doorData.id)

            -- Set the portal ID that was used
            local weaponIndex = weapon[doorData.weapon]
            local extracted = weaponIndex:gsub("HUD_", "") -- Remove "HUD_"
            local weaponName = "Player" .. extracted
            SetGlobalData("StartingWeapon", weaponName)

            -- Call Room to load the next level with the scene from data component
            CallExternWithParams("SceneManager", "LoadScene", identifier, { sceneName = DoorTable[identifier].scene, duration = 0.2 })
            SetGlobalData("GameState", "Loading")
        end
    end




end

function DoorPortal:Exit(identifier)
    DoorTable[identifier] = {}
    open = false
    DoorReward = {}
end

return DoorPortal