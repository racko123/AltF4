--@file		DropShadow.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the parent object
--@date		27/01/2025

local DropShadow = {}

function DropShadow:Create(identifier, table)
	local object = CreateInstanceWithParams("DropShadow", Vector2D(0, 0), "1:Background")
	local transform = GetTransform(object)
	transform.scale = table.scale
	if table.follow then
		CallExternWithParams("Follow", "SetTarget", object, { target = identifier, offset = table.offset })
	else
		local targetTransform = GetTransform(identifier)
		transform.position = targetTransform.position + table.offset
	end
end

function DropShadow:Start(identifier)
end

function DropShadow:Update(identifier)
end

function DropShadow:Exit(identifier)
end

return DropShadow