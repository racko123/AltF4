--@file		DropShadow.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the parent object
--@date		13/01/2024

local DropShadow = {}

function DropShadow:Create(identifier, table)
	local object = CreateInstanceWithParams("DropShadow", Vector2D(0, 0), "2:Middleground")
	local transform = GetTransform(object)
	transform.scale = table.scale
	CallExternWithParams("Follow", "SetTarget", object, { target = identifier, offset = table.offset })
end

function DropShadow:Start(identifier)
end

function DropShadow:Update(identifier)
end

function DropShadow:Exit(identifier)
end

return DropShadow