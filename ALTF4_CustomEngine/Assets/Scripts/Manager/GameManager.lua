local GameManager = {}

function GameManager:Start(identifier)
	if not GlobalDataExist("GameState") then
		SetGlobalData("GameState", "Initialising")
	endif
end

function GameManager:Update(identifier)
end

function GameManager:Exit(identifier)
end

return GameManager