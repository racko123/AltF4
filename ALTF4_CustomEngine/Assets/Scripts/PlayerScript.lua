local PlayerScript = {}

-- data map
local DataMap = {}
function PlayerScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function PlayerScript:Shoot(identifier)
    local transform = GetTransform(identifier)
    
    -- create bullet
    local bulletInstance = CreateInstance("Bullet")
    local bulletTransform = GetTransform(bulletInstance)
    bulletTransform.position = transform.position
    AddObjectToLayer(bulletInstance, "Foreground")

    -- set trajectory
    local mousePos = Input:CheckMousePos()
    local direction = mousePos - transform.position
    local normaliseVector = NormaliseVector(direction)
    local bulletForce = GetForces(bulletInstance)
    bulletForce:AddForce(normaliseVector, 300, 3, true)
end

function PlayerScript:Test(identifier)
    Log("Called by an external source for ID" .. identifier)
end

function PlayerScript:Start(identifier)
    -- retrieve data
    local data = PlayerScript:GetData(identifier)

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
    data.force:AddForce(Vector2D(-1, 0), data.moveSpeed, -1, false)
    data.force:AddForce(Vector2D(0, 1), data.moveSpeed, -1, false)
    data.force:AddForce(Vector2D(1, 0), data.moveSpeed, -1, false)
end

function PlayerScript:Update(identifier)
    -- retrieve data
    local data = PlayerScript:GetData(identifier)

    if Input:CheckKeyHeld(KEY_W) then
        data.force:SetForce(0, true)
    else
        data.force:SetForce(0, false)
	end

    if Input:CheckKeyHeld(KEY_A) then
        data.force:SetForce(1, true)
    else
        data.force:SetForce(1, false)
	end

    if Input:CheckKeyHeld(KEY_S) then
        data.force:SetForce(2, true)
    else
        data.force:SetForce(2, false)
	end

    if Input:CheckKeyHeld(KEY_D) then
        data.force:SetForce(3, true)
    else
        data.force:SetForce(3, false)
	end

    if Input:CheckKeyHeld(KEY_UP) then
        data.transform.scale.y = data.transform.scale.y + data.scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_DOWN) then
        data.transform.scale.y = data.transform.scale.y - data.scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_LEFT) then
        data.transform.scale.x = data.transform.scale.x - data.scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_RIGHT) then
        data.transform.scale.x = data.transform.scale.x + data.scaleSpeed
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
	PlayerScript:Shoot(identifier)
	end
end

function PlayerScript:Exit(identifier)
    -- clean up
    local data = GetData(identifier)
    data = nil
end

return PlayerScript