-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		ObjectiveUI.lua
--@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
--@brief    The UI that shows the current object to the player
--@date		06/02/2025

local ObjectiveUI = {}

function ObjectiveUI:Start(identifier)
end

function ObjectiveUI:Update(identifier)
	local text = GetText(identifier)
	local enemyCount = GetGlobalData("CurrentEnemyCount")

	if enemyCount > 0 then
		if enemyCount > 1 then
			local str = string.format("Objective: Defeat %d enemies!", enemyCount)
			text.content = str
		else
			local str = string.format("Objective: Defeat the last enemy!")
			text.content = str
		end
	else
		local str = string.format("Objective: Move to next room!")
		text.content = str
	end
end

function ObjectiveUI:Exit(identifier)
end

return ObjectiveUI