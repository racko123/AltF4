local PortalScript = {}


function PortalScript:Initialise(identifier, params)


    -- render object    
    AddObjectToLayer(identifier, params.layer)

    -- set position
    local transform = GetTransform(identifier)
    transform.position = params.position
end


function PortalScript:Start(identifier)
end

function PortalScript:Update(identifier)
    local collision = GetCollision(identifier)
    if collision:IsColliding() then
        LoadScene("SampleLevel2")
    end
end

function PortalScript:Exit(identifier)
end

return PortalScript