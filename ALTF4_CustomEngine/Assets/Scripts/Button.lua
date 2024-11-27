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
			local params = GetData(identifier).value

			local paramTable = {}

			for part in string.gmatch(params, "[^,]+") do
				table.insert(paramTable, part:match("^%s*(.-)%s*$"))
			end

			if #paramTable == 4 then
				local otherParams = {}
				otherParams[paramTable[3]] = paramTable[4]
				CallExternWithParams(paramTable[1], paramTable[2], identifier, otherParams)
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