local Room = {}

local enemyCount = 0
local initialized = false

function Room:InitializeEnemyCount(identifier, table)
    if initialized == false then
        initialized = true
    end
    enemyCount = enemyCount + table.enemyCount
end


function Room:Start(identifier)
    enemyCount = 0
    initialized = false
end


function Room:EnemyKilled(identifier)
    enemyCount = enemyCount - 1
end





function Room:Update(identifier)
    if initialized == true and enemyCount <= 0 then
        Log("Room cleared")
    end
end

function Room:Exit(identifier)

end

return Room