local Doorchain = {}
local DoorTable = {}

local time = 2
function Doorchain:Start(identifier)
    -- Initialize
    local data = GetObjectData(identifier)


    DoorTable[identifier] = 
    {
        spawnTime = 0.6,
        currentTime = 0,
        animationStopped = false,
        scene = data.scene,
        destroy = false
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

    if time > 0 then 
        time = time - DeltaTime()
    else
        animation.current = "open"
        time = -100
    end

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
            
            local doorPotalpos = position
            doorPotalpos.y = doorPotalpos.y + 100

            local params = 
            {
                scene = DoorTable[identifier].scene
            }

            CreateInstanceWithParams("DoorPortal", doorPotalpos, "2:Middleground")
            CallExternWithParams("DoorPortal", "SetScene", identifier, params)
    
            -- Destroy the chain object
            DestroyObject(identifier)
        end
 
    end
end

function Doorchain:Exit(identifier)
    Doorchain = {}
end

return Doorchain