local PortalSpawnPoint = {}



function PortalSpawnPoint:Start(identifier)


    
end



function PortalSpawnPoint:Update(identifier)

end

function PortalSpawnPoint:Exit(identifier)
    local data = GetObjectData(identifier)
    if data.id == -1 then 
        Log("Please set portal spawn point id for object: " .. identifier)
    end

    -- Set the next spawn position 
    if spawnID == data.id then
        local position = GetTransform(identifier).position
        spawnPosition = position
    end
end

return PortalSpawnPoint