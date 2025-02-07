-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		Follow.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the parent object
--@date		27/01/2025

local Follow = {}
local Pairs = {}

function Follow:SetTarget(identifier, table)
    Pairs[identifier] = 
    {
        target = table.target,
        offset = table.offset
    }
end

function Follow:Start(identifier)
end

function Follow:Update(identifier)
    if not Pairs[identifier] then 
        return 
    end

    if IsObjectActive(Pairs[identifier].target) then
	    local transform = GetTransform(identifier)
        local targetTransform = GetTransform(Pairs[identifier].target)

        if transform and targetTransform then
            transform.position = targetTransform.position + Pairs[identifier].offset
        end
    else
        DestroyObject(identifier)
    end
end

function Follow:Exit(identifier)
    Pairs[identifier] = nil
end

return Follow