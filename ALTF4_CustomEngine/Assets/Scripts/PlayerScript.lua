local PlayerScript = {}

function PlayerScript:Start(identifier)
    local force = GetForces(identifier)
    local moveSpeed = 100
    force:AddForce(Vector2D(0, -1), moveSpeed, -1, false)
    force:AddForce(Vector2D(-1, 0), moveSpeed, -1, false)
    force:AddForce(Vector2D(0, 1), moveSpeed, -1, false)
    force:AddForce(Vector2D(1, 0), moveSpeed, -1, false)
end

function PlayerScript :Update(identifier)
	local transform = GetTransform(identifier)
    local scaleSpeed = 50 * DeltaTime()
    local rotationSpeed = 180 * DeltaTime()
	local audio = GetAudio(identifier)
	local physics = GetPhysics(identifier)
	local force = GetForces(identifier)

	if Input:CheckKeyHeld(KEY_W) then
        force:SetForce(0, true)
    else
        force:SetForce(0, false)
	end

    if Input:CheckKeyHeld(KEY_A) then
        force:SetForce(1, true)
    else
        force:SetForce(1, false)
	end

    if Input:CheckKeyHeld(KEY_S) then
        force:SetForce(2, true)
    else
        force:SetForce(2, false)
	end

    if Input:CheckKeyHeld(KEY_D) then
        force:SetForce(3, true)
    else
        force:SetForce(3, false)
	end

    if Input:CheckKeyHeld(KEY_UP) then
        transform.scale.y = transform.scale.y + scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_DOWN) then
        transform.scale.y = transform.scale.y - scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_LEFT) then
        transform.scale.x = transform.scale.x - scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_RIGHT) then
        transform.scale.x = transform.scale.x + scaleSpeed
    end

    if Input:CheckKeyHeld(KEY_R) then
        transform.rotation = transform.rotation + rotationSpeed
    end

	if physics.velocity.x == 0 and physics.velocity.y == 0 then
		audio:Pause()
	else
		audio:Resume()
	end
	
	-- play sounds
	if Input:CheckMouseButtonTriggered(0) then
		PlayAudioOneShot("Unlock", 0.3)
	end
end

function PlayerScript :Exit(identifier)
end

return PlayerScript