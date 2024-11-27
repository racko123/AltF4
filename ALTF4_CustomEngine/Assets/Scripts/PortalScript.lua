local PortalScript = {}

-- data map
local DataMap = {}
function GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function PortalScript:Test(identifier)
    Log("Called by an external source for ID" .. identifier)
end

function PortalScript:Start(identifier)
    -- retrieve data
    local data = GetData(identifier)

    -- set data and references
    data.moveSpeed = 100
    data.force = GetForces(identifier)
    data.transform = GetTransform(identifier)
    data.scaleSpeed = 50 * DeltaTime()
    data.rotationSpeed = 180 * DeltaTime()
    data.audio = GetAudio(identifier)
    data.physics = GetPhysics(identifier)
    
    -- init
    data.force:AddForce(Vector2D(0, -1), data.moveSpeed, -1, false)
end

function PortalScript:Update(identifier)
    -- retrieve data
    local data = GetData(identifier)

    if Input:CheckKeyHeld(KEY_W) then
        data.force:SetForce(0, true)
    else
        data.force:SetForce(0, false)
	end

    if Input:CheckKeyHeld(KEY_R) then
        data.transform.rotation = data.transform.rotation + data.rotationSpeed
    end

	if data.physics.velocity.x == 0 and data.physics.velocity.y == 0 then
		data.audio:Pause()
	else
		data.audio:Resume()
	end
	
	-- play sounds
	if Input:CheckMouseButtonTriggered(0) then
        PlayAudioOneShot("Unlock", 0.3)
	end
end

function PortalScript:Exit(identifier)
    -- clean up
    local data = GetData(identifier)
    data = nil
end

return PortalScript