local DoorPortal = {}
local DoorTable = {}

local open = false

function DoorPortal:OpenDoor(identifier)
    open = true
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

    -- Get own collision
    local collision = GetCollision(identifier)
    local collisionScale = collision.scale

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
    
    DoorTable[identifier] = 
    {
        playerIdentifier = player,
        minSize = min,
        maxSize = max,
        scene = data.scene,
        texture = data.texture,
        id = data.id,
        openTime = 0.3,
        hasOpen = false
    }

end

function DoorPortal:Update(identifier)

    -- Ensure the identifier exists in DoorTable
    local doorData = DoorTable[identifier]
    if not doorData then
        Log("Door data not found for identifier: " .. identifier)
        return
    end

    if open == true then
        if doorData.openTime > 0 then
            doorData.openTime = doorData.openTime - DeltaTime()
        end

        if doorData.openTime <= 0 and doorData.hasOpen == false then
            doorData.hasOpen = true
            SetTexture(identifier, DoorTable[identifier].texture)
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
            spawnID = doorData.id

            -- params table
            local params = { sceneName = DoorTable[identifier].scene }
            -- Call Room to load the next level with the scene from data component
            CallExternWithParams("Room", "LoadLevel", identifier, params)

        end
    end




end

function DoorPortal:Exit(identifier)
    DoorTable[identifier] = {}
    open = false
end

return DoorPortal