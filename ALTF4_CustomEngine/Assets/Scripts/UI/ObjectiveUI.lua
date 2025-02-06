

local ObjectiveUI = {}

local roomCleared = false
local roomClearedText = "Objectives: Move to next room!"

function ObjectiveUI:MoveToNextRoom(identifier)
	roomCleared = true
end

function ObjectiveUI:Start(identifier)
	roomCleared = false
	local text = GetText(identifier)
	text.color.red = 1
	text.color.green = 0
end

function ObjectiveUI:Update(identifier)

	if roomCleared == true then
		roomCleared = false
		local text = GetText(identifier)
		text.color.red = 0
		text.color.green = 1
		text.content = roomClearedText
	end
end

function ObjectiveUI:Exit(identifier)
end

return ObjectiveUI