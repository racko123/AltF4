local LuaTest = {}

function LuaTest:Start(identifier)
	Log("Lua Test Start: " .. identifier)
end

function LuaTest:Update(identifier)
end

function LuaTest:Exit(identifier)
	Log("Lua Test Exit: " .. identifier)
end

return LuaTest