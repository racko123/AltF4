

local ObjectiveUI = {}

local roomCleared = false

function ObjectiveUI:MoveToNextRoom(identifier)
	roomCleared = true
	local text = GetText(identifier)
	text.color = {1.0, 0.0, 0.0, 1.0}
end

function ObjectiveUI:Start(identifier)
	roomCleared = false
end

function ObjectiveUI:Update(identifier)

	if roomCleared == true then
		roomCleared = false
		local text = GetText(identifier)
		text.color = {0.0, 1.0, 0.0, 1.0}
	end
end

function ObjectiveUI:Exit(identifier)
end

return ObjectiveUI