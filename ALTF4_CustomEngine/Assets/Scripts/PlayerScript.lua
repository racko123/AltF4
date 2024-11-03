local PlayerScript = {}

function PlayerScript:Start(identifier)
end

function PlayerScript :Update(identifier)
	local transform = GetTransform(identifier)
    local moveSpeed = 100
    local scaleSpeed = 50 * DeltaTime()
    local rotationSpeed = 180 * DeltaTime()
	local audio = GetAudio(identifier)
	local physics = GetPhysics(identifier)
	local force = GetForces(identifier)

	if Input:CheckKeyHeld(KEY_W) then
		force:AddForce(Vector2D(0, -1), moveSpeed, 0, true)
	end

    if Input:CheckKeyHeld(KEY_A) then
		force:AddForce(Vector2D(-1, 0), moveSpeed, 0, true)
    end

    if Input:CheckKeyHeld(KEY_S) then
		force:AddForce(Vector2D(0, 1), moveSpeed, 0, true)
    end

    if Input:CheckKeyHeld(KEY_D) then
		force:AddForce(Vector2D(1, 0), moveSpeed, 0, true)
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
end

function PlayerScript :Exit(identifier)
end

return PlayerScript