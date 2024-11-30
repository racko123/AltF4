local Button = {}

-- data map (unique for each instance)
local DataMap = {}
function Button:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function Button:Start(identifier)
	local data = Button:GetData(identifier)
	data.transform = GetTransform(identifier)
	data.defaultScale = data.transform.scale * 1
	data.hoverScale = data.transform.scale * 1.1
	data.pressedScale = data.transform.scale * 0.95
end

function Button:Update(identifier)
	local data = Button:GetData(identifier)
	local mousePos = Input:CheckMouseWorldPosition()

	if IsPointInBox(mousePos, data.transform.position, data.transform.scale) then		
		data.transform.scale = data.hoverScale

		if Input:CheckMouseButtonHeld(0) then
			data.transform.scale = data.pressedScale
		end

		if Input:CheckMouseButtonReleased(0) then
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
	else
		data.transform.scale = data.defaultScale
	end
end

function Button:Exit(identifier)
end

return Button