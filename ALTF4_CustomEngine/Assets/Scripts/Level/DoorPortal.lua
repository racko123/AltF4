local DoorPortal = {}
local DoorTable = {}


function DoorPortal:SetScene(identifier, params)
    Log("Second")
end


function DoorPortal:Start(identifier)

    -- Get player identifier
    Log("First")
    local player = FindObject("Player_Instance")
    if not player then
        Log("Player_Instance not found!")
        return
    end

    -- Get own transform
    local transform = GetTransform(identifier)
    local position = transform.position
    local scale = transform.scale

    -- Get min and max of portal size
    local min = { x = position.x - (scale.x / 2), y = position.y - (scale.y / 2) }
    local max = { x = position.x + (scale.x / 2), y = position.y + (scale.y / 2) }
    

    DoorTable[identifier] = 
    {
        playerIdentifier = player,
        minSize = min,
        maxSize = max,
        scene = ""
    }
    Log("Door data: " .. identifier)

end

function DoorPortal:Update(identifier)

        -- Ensure the identifier exists in DoorTable
        local doorData = DoorTable[identifier]
        if not doorData then
            Log("Door data not found for identifier: " .. identifier)
            return
        end


    -- Get the door portal size
    local minSize = doorData.minSize
    local maxSize = doorData.maxSize
    
    -- Get player transform
    local playerTransform = GetTransform(DoorTable[identifier].playerIdentifier)
    local playerPos = playerTransform.position

    -- Check if player collided with portal
    if playerPos.x > minSize.x and playerPos.y > minSize.y and 
       playerPos.x < maxSize.x and playerPos.y < maxSize.y then
        local params = 
        {
            sceneName = DoorTable[identifier].scene,
        }
        -- Call Room to load the next level with the scene from data component
        CallExternWithParams("Room", "LoadLevel", identifier, params)

    end


end

function DoorPortal:Exit(identifier)
    DoorTable[identifier] = {}
end

return DoorPortal