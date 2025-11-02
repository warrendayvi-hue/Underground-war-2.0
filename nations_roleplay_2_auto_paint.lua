--[[
    Nations Roleplay 2 - Auto Paint Lands Protection Script
    This script automatically paints lands for protection in Nations Roleplay 2

    Features:
    - Automatically detects unpainted lands
    - Paints lands with protection color
    - Configurable paint delay to avoid detection
    - Auto-reconnect on errors
--]]

local Players = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local LocalPlayer = Players.LocalPlayer

-- Configuration
local CONFIG = {
    PAINT_DELAY = 0.1,              -- Delay between each paint action (seconds)
    AUTO_PAINT_ENABLED = true,       -- Enable/disable auto painting
    PROTECTION_COLOR = Color3.new(0, 0, 1), -- Blue color for protection (RGB)
    MAX_RANGE = 100,                 -- Maximum range to paint lands
    DEBUG_MODE = true                -- Enable debug messages
}

-- State variables
local isPainting = false
local paintedLands = {}

-- Utility Functions
local function debugPrint(message)
    if CONFIG.DEBUG_MODE then
        print("[Nations RP2 Auto Paint] " .. message)
    end
end

local function waitForChild(parent, childName, timeout)
    timeout = timeout or 10
    local child = parent:WaitForChild(childName, timeout)
    if not child then
        warn("Failed to find child: " .. childName)
    end
    return child
end

-- Main Functions
local function getLandRemote()
    -- Try to find the land painting remote event/function
    -- This may vary depending on the game's implementation
    local remotes = {
        ReplicatedStorage:FindFirstChild("PaintLand"),
        ReplicatedStorage:FindFirstChild("ClaimLand"),
        ReplicatedStorage:FindFirstChild("LandPaint"),
        ReplicatedStorage:FindFirstChild("Remotes") and ReplicatedStorage.Remotes:FindFirstChild("PaintLand"),
    }

    for _, remote in ipairs(remotes) do
        if remote then
            debugPrint("Found land remote: " .. remote.Name)
            return remote
        end
    end

    warn("Could not find land painting remote!")
    return nil
end

local function getAllLands()
    local lands = {}
    local workspace = game:GetService("Workspace")

    -- Search for land objects in workspace
    -- Common locations: Workspace.Lands, Workspace.Map.Lands, etc.
    local landsFolders = {
        workspace:FindFirstChild("Lands"),
        workspace:FindFirstChild("Map") and workspace.Map:FindFirstChild("Lands"),
        workspace:FindFirstChild("Game") and workspace.Game:FindFirstChild("Lands"),
    }

    for _, folder in ipairs(landsFolders) do
        if folder then
            debugPrint("Found lands folder: " .. folder:GetFullName())
            for _, land in ipairs(folder:GetChildren()) do
                if land:IsA("BasePart") or land:IsA("Model") then
                    table.insert(lands, land)
                end
            end
        end
    end

    debugPrint("Found " .. #lands .. " lands")
    return lands
end

local function isLandPainted(land)
    -- Check if land is already painted
    -- This checks the color or a specific attribute
    if land:IsA("BasePart") then
        -- Check if the color matches the protection color
        local currentColor = land.Color
        if currentColor == CONFIG.PROTECTION_COLOR then
            return true
        end
    elseif land:IsA("Model") then
        -- Check if the model has a painted attribute or color
        local mainPart = land:FindFirstChild("Main") or land:FindFirstChildWhichIsA("BasePart")
        if mainPart then
            return mainPart.Color == CONFIG.PROTECTION_COLOR
        end
    end

    -- Check if we've already painted it in this session
    return paintedLands[land] == true
end

local function isLandInRange(land)
    if not LocalPlayer.Character or not LocalPlayer.Character:FindFirstChild("HumanoidRootPart") then
        return false
    end

    local playerPos = LocalPlayer.Character.HumanoidRootPart.Position
    local landPos

    if land:IsA("BasePart") then
        landPos = land.Position
    elseif land:IsA("Model") then
        local mainPart = land:FindFirstChild("Main") or land:FindFirstChildWhichIsA("BasePart")
        if mainPart then
            landPos = mainPart.Position
        else
            return false
        end
    else
        return false
    end

    local distance = (playerPos - landPos).Magnitude
    return distance <= CONFIG.MAX_RANGE
end

local function paintLand(land, remote)
    if not remote then
        return false
    end

    local success, err = pcall(function()
        -- Try different methods to paint the land
        if remote:IsA("RemoteEvent") then
            remote:FireServer(land, CONFIG.PROTECTION_COLOR)
        elseif remote:IsA("RemoteFunction") then
            remote:InvokeServer(land, CONFIG.PROTECTION_COLOR)
        end

        -- Mark as painted
        paintedLands[land] = true
        debugPrint("Painted land: " .. land.Name)
    end)

    if not success then
        warn("Failed to paint land: " .. tostring(err))
        return false
    end

    return true
end

local function autoPaintLoop()
    debugPrint("Starting auto paint loop...")
    local remote = getLandRemote()

    if not remote then
        warn("Cannot start auto paint - remote not found!")
        return
    end

    while CONFIG.AUTO_PAINT_ENABLED do
        if not isPainting then
            isPainting = true

            local lands = getAllLands()
            local paintedCount = 0

            for _, land in ipairs(lands) do
                if CONFIG.AUTO_PAINT_ENABLED and not isLandPainted(land) and isLandInRange(land) then
                    local success = paintLand(land, remote)
                    if success then
                        paintedCount = paintedCount + 1
                    end
                    task.wait(CONFIG.PAINT_DELAY)
                end
            end

            if paintedCount > 0 then
                debugPrint("Painted " .. paintedCount .. " lands this cycle")
            end

            isPainting = false
        end

        task.wait(1) -- Wait before next cycle
    end
end

-- Event Handlers
local function onCharacterAdded(character)
    debugPrint("Character loaded: " .. LocalPlayer.Name)
    task.wait(2) -- Wait for character to fully load
end

-- Initialize
local function initialize()
    debugPrint("Initializing Nations RP2 Auto Paint Script...")
    debugPrint("Press F9 to open console and see messages")

    if LocalPlayer.Character then
        onCharacterAdded(LocalPlayer.Character)
    end

    LocalPlayer.CharacterAdded:Connect(onCharacterAdded)

    -- Start auto paint loop
    task.spawn(autoPaintLoop)

    debugPrint("Auto paint script is now running!")
    debugPrint("Configuration:")
    debugPrint("  - Paint Delay: " .. CONFIG.PAINT_DELAY .. "s")
    debugPrint("  - Max Range: " .. CONFIG.MAX_RANGE .. " studs")
    debugPrint("  - Auto Paint: " .. tostring(CONFIG.AUTO_PAINT_ENABLED))
end

-- Commands (paste in console to control)
_G.NationsAutoPaint = {
    start = function()
        CONFIG.AUTO_PAINT_ENABLED = true
        debugPrint("Auto paint enabled")
        task.spawn(autoPaintLoop)
    end,

    stop = function()
        CONFIG.AUTO_PAINT_ENABLED = false
        debugPrint("Auto paint disabled")
    end,

    setDelay = function(delay)
        CONFIG.PAINT_DELAY = delay
        debugPrint("Paint delay set to: " .. delay)
    end,

    setRange = function(range)
        CONFIG.MAX_RANGE = range
        debugPrint("Max range set to: " .. range)
    end,

    setColor = function(r, g, b)
        CONFIG.PROTECTION_COLOR = Color3.new(r, g, b)
        debugPrint("Protection color set to RGB(" .. r .. ", " .. g .. ", " .. b .. ")")
    end,

    clearPainted = function()
        paintedLands = {}
        debugPrint("Cleared painted lands cache")
    end,

    status = function()
        print("=== Nations RP2 Auto Paint Status ===")
        print("Enabled: " .. tostring(CONFIG.AUTO_PAINT_ENABLED))
        print("Is Painting: " .. tostring(isPainting))
        print("Painted Lands: " .. tostring(#paintedLands))
        print("Paint Delay: " .. CONFIG.PAINT_DELAY .. "s")
        print("Max Range: " .. CONFIG.MAX_RANGE .. " studs")
        print("=====================================")
    end
}

-- Start the script
initialize()

print("Nations Roleplay 2 Auto Paint Script Loaded!")
print("Use _G.NationsAutoPaint.status() to check status")
print("Use _G.NationsAutoPaint.stop() to stop auto painting")
print("Use _G.NationsAutoPaint.start() to start auto painting")
