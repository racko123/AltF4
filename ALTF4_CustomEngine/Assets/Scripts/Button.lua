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

	-- Get Data from DataComponent
	data.paramTable = GetObjectData(identifier)
end

function Button:Update(identifier)
	local data = Button:GetData(identifier)

	if _G.isLoading == true then
		return
	end

	if data.paramTable["priority"] then
		-- quit buttons should have a minimum priority of 10
		if data.paramTable["priority"] < 10 and _G.isQuitting == true then
			return
		end
	else
		return
	end

	local mousePos = Input:CheckMouseWorldPosition()
	
	if IsPointInBox(mousePos, data.transform.position, data.transform.scale) then		
		data.transform.scale = data.hoverScale

		if Input:CheckMouseButtonHeld(0) then
			data.transform.scale = data.pressedScale
		end

		if Input:CheckMouseButtonReleased(0) then
			PlayAudioOneShot("PickUpSound", _G.sfxVolume)
			
            if data.paramTable["setGameState"] then
                currentGameState = data.paramTable["setGameState"]
            end

			if data.paramTable["scriptName"] and data.paramTable["functionName"] then
				CallExternWithParams(data.paramTable["scriptName"], data.paramTable["functionName"], identifier, data.paramTable)
			end
		end	
	else
		data.transform.scale = data.defaultScale
	end
end

function Button:Exit(identifier)
end

return Button