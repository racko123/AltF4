-- @file		VFX.lua
-- @author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
-- @brief       Visual effect that last for its duration
-- @date		04/02/2024

local VFX = {}

function VFX:Start(identifier)
    local animation = GetAnimation(identifier)
    animation.setToStop = true
end

function VFX:Update(identifier)
    local animation = GetAnimation(identifier)
    if not animation.isActive then  
        DestroyObject(identifier) 
    end
end

function VFX:Exit(identifier)
end

return VFX