local EnemyScript = {}
local datamap = {}
local timer = 0

function EnemyScript:Start(identifier)
datamap[identifier] = {health = 3}
end

-- Function that handles enemy health and damage logic
function EnemyScript:TakeDamage(identifier)
    local collision = GetCollision(identifier)

    timer = timer + DeltaTime()

    if collision:IsColliding() then 
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            --Log("Target: " .. collisionTargets[i])
            --Log("Target Tag: " .. targetTransform.tag)
            if targetTransform.tag == 2 then
                if datamap[identifier]["health"] > 0 and timer >= 0.5 then
                    datamap[identifier]["health"] = datamap[identifier]["health"] - 1
                    timer = 0
                end
            end
        end
    end

    if datamap[identifier]["health"] <= 0 then
        local data = DestroyObject(identifier)
        _G.currentEnemyCount = _G.currentEnemyCount - 1
    end

end

function EnemyScript:Update(identifier)
    if not (_G.currentGameState == 1) then
        return
    end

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

    EnemyScript:TakeDamage(identifier)
end

function EnemyScript:Exit(identifier)
end

return EnemyScript