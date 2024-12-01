local SliderScript = {}

-- data map (unique for each instance)
local DataMap = {}
function SliderScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function SliderScript:Start(identifier)
	local data = SliderScript:GetData(identifier)
	local params = GetObjectData(identifier)
	data.transform = GetTransform(identifier)
	data.defaultScale = data.transform.scale * 1
	data.hoverScale = data.transform.scale * 1.1
	data.pressedScale = data.transform.scale * 0.95
	
	data.type = params.type
	data.minX = params.minX
	data.maxX = params.maxX
	data.length = data.maxX - data.minX

	if data.type == "bgm" then
		local offset = data.length * _G.bgmVolume
		data.transform.position.x = data.minX + offset
	elseif data.type == "sfx" then
		local offset = data.length * _G.sfxVolume
		data.transform.position.x = data.minX + offset
	end
end

function SliderScript:Update(identifier)
	local data = SliderScript:GetData(identifier)
	local mousePos = Input:CheckMouseWorldPosition()

	if IsPointInBox(mousePos, data.transform.position, data.transform.scale) then
		
		data.transform.scale = data.hoverScale

		if Input:CheckMouseButtonHeld(0) then
				data.transform.scale = data.pressedScale
			end

		if Input:CheckMouseButtonHeld(0) then
			data.transform.position.x = mousePos.x

			if data.transform.position.x < data.minX then
				data.transform.position.x = data.minX
			elseif data.transform.position.x > data.maxX then
				data.transform.position.x = data.maxX
			end
		
			local posDifference = data.transform.position.x - data.minX
			local delta = posDifference / data.length
			local params = {
				volume = delta
			}

			if data.type == "bgm" then
				data.bgmVolume = delta
				CallExternWithParams("BGMScript", "SetBGM", 0, params)
			elseif data.type == "sfx" then
				data.sfxVolume = delta
				CallExternWithParams("BGMScript", "SetSFX", 0, params)
			end
		end
	else
		data.transform.scale = data.defaultScale
	end
end

function SliderScript:Exit(identifier)
end

return SliderScript