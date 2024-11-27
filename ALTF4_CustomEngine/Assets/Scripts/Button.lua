local Button = {}

-- data map
local DataMap = {}
function Button:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function Button:Start(identifier)
	local data = Button:GetData(identifier)
	local transform = GetTransform(identifier)
	data.defaultScale = transform.scale * 1
	data.defaultPosition = transform.position * 1
	data.hoverScale = transform.scale * 1.2
	data.hoverPosition = Vector2D(transform.position.x + transform.scale.x * 0.1, transform.position.y)
end

function Button:Update(identifier)
	local data = Button:GetData(identifier)
	local mousePos = Input:CheckMousePos()
	local transform = GetTransform(identifier)

	if IsPointInBox(mousePos, transform.position, transform.scale) then
		if Input:CheckMouseButtonTriggered(0) then
			-- Get Data from DataComponent
			local paramTable = GetObjectData(identifier)
			if paramTable["scriptName"] and paramTable["functionName"] then
				CallExternWithParams(paramTable["scriptName"], paramTable["functionName"], identifier, paramTable)
			end
		end

		transform.position = data.hoverPosition
		transform.scale = data.hoverScale
	else
		transform.position = data.defaultPosition
		transform.scale = data.defaultScale
	end
end

function Button:Exit(identifier)
end

return Button