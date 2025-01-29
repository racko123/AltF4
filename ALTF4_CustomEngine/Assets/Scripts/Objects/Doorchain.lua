local Doorchain = {}

local open = false

function Doorchain:Start(identifier)
 
end


-- The function to open the door
function Doorchain:ChainOpen(identifier)
    open = true
end


function Doorchain:Update(identifier)

    local animation = GetAnimation(identifier)

    if open == true then
        animation.current = "open"
    end

    -- Destroy object when open animation is done
    if animation.isActive == false then
        -- Destroy the chain object
        DestroyObject(identifier)
    end
end

function Doorchain:Exit(identifier)
    open = false
end

return Doorchain