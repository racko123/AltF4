local Cursor = {}

function Cursor:Start(identifier)
end

function Cursor:Update(identifier)
	local mousePos = Input:CheckMouseWorldPosition()
	local transform = GetTransform(identifier)
	transform.position = mousePos
end

function Cursor:Exit(identifier)
end

return Cursor