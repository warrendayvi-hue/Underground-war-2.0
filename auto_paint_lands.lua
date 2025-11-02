-- Nations Roleplay 2 - Auto Land Painter
-- This script automatically paints lands for protection

local AutoPainter = {}

-- Configuration
local Config = {
    enabled = true,
    paintDelay = 0.1, -- Delay between painting actions (seconds)
    paintRadius = 50, -- Radius around player to paint
    autoMode = true, -- Automatically paint while walking
    paintColor = nil, -- Will use your nation's color
    maxDistance = 100, -- Maximum distance to paint from spawn point
}

-- Services
local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local ReplicatedStorage = game:GetService("ReplicatedStorage")

-- Variables
local LocalPlayer = Players.LocalPlayer
local isPainting = false
local lastPaintTime = 0

-- Get the paint remote (adjust based on actual game structure)
local function getPaintRemote()
    -- Common locations for paint remotes in Nations Roleplay 2
    local possiblePaths = {
        ReplicatedStorage:FindFirstChild("PaintLand"),
        ReplicatedStorage:FindFirstChild("Events") and ReplicatedStorage.Events:FindFirstChild("PaintLand"),
        ReplicatedStorage:FindFirstChild("Remotes") and ReplicatedStorage.Remotes:FindFirstChild("PaintLand"),
    }
    
    for _, remote in ipairs(possiblePaths) do
        if remote then
            return remote
        end
    end
    
    return nil
end

-- Get nearby land chunks to paint
local function getNearbyLandChunks(position, radius)
    local chunks = {}
    local workspace = game:GetService("Workspace")
    
    -- Look for land parts in workspace
    local landFolder = workspace:FindFirstChild("Land") or workspace:FindFirstChild("Lands") or workspace:FindFirstChild("Map")
    
    if not landFolder then
        return chunks
    end
    
    for _, part in ipairs(landFolder:GetDescendants()) do
        if part:IsA("BasePart") then
            local distance = (part.Position - position).Magnitude
            if distance <= radius then
                table.insert(chunks, part)
            end
        end
    end
    
    return chunks
end

-- Paint a specific land chunk
local function paintLandChunk(chunk)
    local paintRemote = getPaintRemote()
    
    if not paintRemote then
        warn("Paint remote not found!")
        return false
    end
    
    -- Try different remote types
    pcall(function()
        if paintRemote:IsA("RemoteEvent") then
            paintRemote:FireServer(chunk)
        elseif paintRemote:IsA("RemoteFunction") then
            paintRemote:InvokeServer(chunk)
        end
    end)
    
    return true
end

-- Main painting loop
function AutoPainter:StartPainting()
    if isPainting then
        return
    end
    
    isPainting = true
    print("[Auto Painter] Started painting lands...")
    
    RunService.Heartbeat:Connect(function()
        if not Config.enabled or not isPainting then
            return
        end
        
        local currentTime = tick()
        if currentTime - lastPaintTime < Config.paintDelay then
            return
        end
        
        local character = LocalPlayer.Character
        if not character or not character:FindFirstChild("HumanoidRootPart") then
            return
        end
        
        local position = character.HumanoidRootPart.Position
        local nearbyChunks = getNearbyLandChunks(position, Config.paintRadius)
        
        for _, chunk in ipairs(nearbyChunks) do
            paintLandChunk(chunk)
        end
        
        lastPaintTime = currentTime
    end)
end

-- Stop painting
function AutoPainter:StopPainting()
    isPainting = false
    print("[Auto Painter] Stopped painting lands.")
end

-- Toggle painting
function AutoPainter:Toggle()
    if isPainting then
        self:StopPainting()
    else
        self:StartPainting()
    end
end

-- Paint in a specific area
function AutoPainter:PaintArea(centerPosition, radius)
    local chunks = getNearbyLandChunks(centerPosition, radius or Config.paintRadius)
    
    print(string.format("[Auto Painter] Painting %d chunks...", #chunks))
    
    for i, chunk in ipairs(chunks) do
        paintLandChunk(chunk)
        wait(Config.paintDelay)
    end
    
    print("[Auto Painter] Area painting complete!")
end

-- Paint around player continuously
function AutoPainter:PaintAroundPlayer()
    if not LocalPlayer.Character or not LocalPlayer.Character:FindFirstChild("HumanoidRootPart") then
        warn("[Auto Painter] Character not found!")
        return
    end
    
    local position = LocalPlayer.Character.HumanoidRootPart.Position
    self:PaintArea(position, Config.paintRadius)
end

-- Initialize
function AutoPainter:Init()
    print("[Auto Painter] Initialized for Nations Roleplay 2")
    print("[Auto Painter] Commands:")
    print("  AutoPainter:StartPainting() - Start auto painting")
    print("  AutoPainter:StopPainting() - Stop auto painting")
    print("  AutoPainter:Toggle() - Toggle painting on/off")
    print("  AutoPainter:PaintAroundPlayer() - Paint area around player once")
    
    -- Auto-start if enabled
    if Config.autoMode then
        self:StartPainting()
    end
end

-- Initialize the script
AutoPainter:Init()

return AutoPainter
