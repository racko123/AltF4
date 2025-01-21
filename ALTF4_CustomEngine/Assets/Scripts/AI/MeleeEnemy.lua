--@file		MeleeEnemy.lua
--@author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
--@brief    AI for Melee Enemy
--@date		16/01/2024

local MeleeEnemy = {}

function MeleeEnemy:Start(identifier)
end

function MeleeEnemy:Update(identifier)
    local transform = GetTransform(identifier)
    local collision = GetCollision(identifier)

    local pursuitDistance = 50 
    local collisionflag = 0
    local target = FindObject("Player_Instance")

    if transform and target then
        local targetTransform = GetTransform(target)

        if collision:IsColliding() then
            for i ,collisiontarget in ipairs(collision:GetTargets()) do
                local targetCollision = GetTransform(collisiontarget)

                if targetCollision.tag == 1 then
                collisionflag = 1
                end
            end
        else 

            if targetTransform then
                local direction = targetTransform.position - transform.position
                local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)

                if length > pursuitDistance and collisionflag == 0 then
                    local normalisedDirection = direction / length
                    transform.position = transform.position + normalisedDirection * 100 * DeltaTime()
                elseif collisionflag == 1 then
                Log("Log")
                end
            end   
        end

    else
        Log("No target!")
    end
end

function MeleeEnemy:Exit(identifier)
end

return MeleeEnemy