

local ObjectiveUI = {}

function ObjectiveUI:Start(identifier)
end

function ObjectiveUI:Update(identifier)
	local text = GetText(identifier)
	local enemyCount = GetGlobalData("CurrentEnemyCount")

	if enemyCount > 0 then
		local str = string.format("Objective: Defeat %d Enemies!", enemyCount)
		text.content = str
	else
		local str = string.format("Objective: Move to next room!")
		text.content = str
	end
end

function ObjectiveUI:Exit(identifier)
end

return ObjectiveUI