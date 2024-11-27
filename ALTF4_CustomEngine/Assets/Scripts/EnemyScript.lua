local EnemyScript = {}

function EnemyScript:Start(identifier)
end

function EnemyScript:Update(identifier)
    local pursuitDistance = 50
    local transform = GetTransform(identifier)
    local target = FindObject("Player_Instance")

    if transform and target then
        local targetTransform = GetTransform(target)

        if targetTransform then
            local direction = targetTransform.position - transform.position
            local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)

            if length > pursuitDistance then
                local normalisedDirection = direction / length
                transform.position = transform.position + normalisedDirection * 100 * DeltaTime()		
            end
        end
    else
        Log("No target!")
    end
end

function EnemyScript:Exit(identifier)
end

return EnemyScript