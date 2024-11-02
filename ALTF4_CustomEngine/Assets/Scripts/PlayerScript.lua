local PlayerScript = {}

function PlayerScript:Start(identifier)
end

function PlayerScript :Update(identifier)
	local transform = GetTransform(identifier)
	local physics = GetPhysics(identifier)
    local moveSpeed = 100
    local scaleSpeed = 50 * DeltaTime()
    local rotationSpeed = 180 * DeltaTime()

    -- reset velocity every frame
    physics.velocity = Vector2D(0, 0)

	if Input:CheckKeyHeld(KEY_W) then
        physics.velocity.y = -moveSpeed
    end

    if Input:CheckKeyHeld(KEY_A) then
		physics.velocity.x = -moveSpeed
    end

    if Input:CheckKeyHeld(KEY_S) then
		physics.velocity.y = moveSpeed
    end

    if Input:CheckKeyHeld(KEY_D) then
		physics.velocity.x = moveSpeed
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
end

function PlayerScript :Exit(identifier)
end

return PlayerScript