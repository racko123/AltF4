local Doorchain = {}
local DoorTable = {}

function Doorchain:Start(identifier)
    -- Initialize
    DoorTable[identifier] = 
    {
        spawnTime = 0.6,
        currentTime = 0,
        animationStopped = false
    }

end


-- The function to open the door
function Doorchain:OpenDoor(identifier)
    local animation = GetAnimation(identifier)
    animation.current = "open"
end


function Doorchain:Update(identifier)
    local animation = GetAnimation(identifier)
    local transform = GetTransform(identifier)

    if animation.isActive == false then
        -- Empty Door Spawn Timer
        if DoorTable[identifier].animationStopped == false then
            RemoveFromAllLayers(identifier)
            DoorTable[identifier].animationStopped = true
        end
        
        if DoorTable[identifier].currentTime < DoorTable[identifier].spawnTime then
            DoorTable[identifier].currentTime = DoorTable[identifier].currentTime + DeltaTime()
        end

        -- Spawn when time is up
        if DoorTable[identifier].currentTime > DoorTable[identifier].spawnTime then

            -- Get pos of chain and spawn the empty door
            local position = transform.position
            local emptyDoorPos = position
            emptyDoorPos.y = emptyDoorPos.y - 30
            CreateInstanceWithParams("EmptyDoor", emptyDoorPos, "2:Middleground")
    
            -- Destroy the chain object
            DestroyObject(identifier)
        end
 
    end
end

function Doorchain:Exit(identifier)
    DoorTable[identifier] = {}
end

return Doorchain