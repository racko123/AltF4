local HUDScript = {}

-- data map (unique for each instance)
local DataMap = {}
function HUDScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function HUDScript:Start(identifier)
	local data = HUDScript:GetData(identifier)
	data.transform = GetTransform(identifier)
	local cameraPos = GetCameraPosition()
	data.offset = Vector2D(data.transform.position.x - 800, data.transform.position.y - 450) 
end

function HUDScript:Update(identifier)
	local data = HUDScript:GetData(identifier)
	local cameraPos = GetCameraPosition()
	data.transform.position = cameraPos + data.offset
end

function HUDScript:Exit(identifier)
end

return HUDScript