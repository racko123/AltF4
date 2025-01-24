local DoorPortal = {}
local DoorTable = {}


function DoorPortal:Start(identifier)

    -- Get player identifier
    local player = FindObject("Player_Instance")
    
    -- Get own data
    local data = GetObjectData(identifier)

    -- Get own transform
    local transform = GetTransform(identifier)
    local position = transform.position
    local scale = transform.scale

    -- Get min and max of portal size
    local min = { position.x - (scale.x / 2), position.y - {scale.y / 2} }
    local max = { position.x + (scale.x / 2), position.y + {scale.y / 2} }

    DoorTable[identifier] = 
    {
        playerIdentifier = player,
        minSize = min,
        maxSize = max,
        scene = data.scene
    }

end

function DoorPortal:Update(identifier)


    -- Get the door portal size
    local minSize = DoorTable[identifier].minSize
    local maxSize = DoorTable[identifier].maxSize
    
    -- Get player transform
    local playerTransform = GetTransform(DoorTable[identifier].playerIdentifier)
    local playerPos = playerTransform.position

    -- Check if player collided with portal
    if playerPos.x > minRoomSize.x and playerPos.y > minRoomSize.y and 
       playerPos.x < maxRoomSize.x and playerPos.y < maxRoomSize.y then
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