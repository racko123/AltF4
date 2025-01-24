local DoorExit = {}
DoorTable = {}


function DoorExit:Start(identifier)

    local player = FindObject("Player_Instance")
    DoorTable[identifier] = 
    {
        playerIdentifier = player
    }
end

function DoorExit:Update(identifier)
    local transform = GetTransform(identifier)
    
end

function DoorExit:Exit(identifier)

end

return DoorExit