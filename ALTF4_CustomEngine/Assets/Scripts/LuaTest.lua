-- LuaTest class
local LuaTest = {}

-- Start Function
function LuaTest:Start(identifier)
	Log("Lua Test STARTO: " .. identifier)
end

-- Update Function
function LuaTest:Update(identifier)
	-- I DONT WANT MY CONSOLE TO GET SPAMMED
end

-- Exit Function
function LuaTest:Exit(identifier)
	Log("Lua Test ENDO: " .. identifier)
end

-- End of LuaTest class
return LuaTest