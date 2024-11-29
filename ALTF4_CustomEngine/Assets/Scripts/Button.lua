local Button = {}

function Button:Start(identifier)
end

function Button:Update(identifier)
	local mousePos = Input:CheckMouseWorldPosition()
	local transform = GetTransform(identifier)

	if IsPointInBox(mousePos, transform.position, transform.scale) then
		if Input:CheckMouseButtonTriggered(0) then
			PlayAudioOneShot("PickUpSound", _G.sfxVolume)
			-- Get Data from DataComponent
			local paramTable = GetObjectData(identifier)
            
            if paramTable["setGameState"] then
                currentGameState = paramTable["setGameState"]
            end

			if paramTable["scriptName"] and paramTable["functionName"] then
				CallExternWithParams(paramTable["scriptName"], paramTable["functionName"], identifier, paramTable)
			end
		end
	end
end

function Button:Exit(identifier)
end

return Button