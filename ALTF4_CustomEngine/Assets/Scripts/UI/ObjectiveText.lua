

local ObjectiveText = {}

local roomCleared = false
local roomClearedText = "Move to next room!"


function ObjectiveText:MoveToNextRoom(identifier)
	roomCleared = true
end

function ObjectiveText:Start(identifier)
	roomCleared = false
end

function ObjectiveText:Update(identifier)

	if roomCleared == true then
		roomCleared = false
		local text = GetText(identifier)
		text.content = roomClearedText
	end
end

function ObjectiveText:Exit(identifier)
end

return ObjectiveText