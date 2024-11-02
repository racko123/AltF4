local PlayerScript = {}

function PlayerScript:Start(identifier)
end

function PlayerScript :Update(identifier)
	local transform = GetTransform(identifier)
    local moveSpeed = 100 * DeltaTime()
    local scaleSpeed = 50 * DeltaTime()
    local rotationSpeed = 180 * DeltaTime()

	if Input:CheckKeyHeld(KEY_W) then
        transform.position.y = transform.position.y - moveSpeed
    end

    if Input:CheckKeyHeld(KEY_A) then
        transform.position.x = transform.position.x - moveSpeed
    end

    if Input:CheckKeyHeld(KEY_S) then
        transform.position.y = transform.position.y + moveSpeed
    end

    if Input:CheckKeyHeld(KEY_D) then
        transform.position.x = transform.position.x + moveSpeed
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