# Nations Roleplay 2 - Auto Land Painter

A Lua script for automatically painting lands in Nations Roleplay 2 (Roblox) for territory protection.

## Features

- ✅ Automatically paints lands around your character
- ✅ Configurable paint radius and delay
- ✅ Continuous auto-painting mode
- ✅ Manual area painting option
- ✅ Easy toggle on/off functionality
- ✅ Safe delay system to prevent spam

## Installation

### Method 1: Executor (Recommended)
1. Copy the contents of `auto_paint_lands.lua`
2. Open your Roblox executor (e.g., Synapse X, KRNL, Fluxus, etc.)
3. Paste the script into the executor
4. Execute the script while in Nations Roleplay 2

### Method 2: Auto-Execute
1. Place `auto_paint_lands.lua` in your executor's autoexec folder
2. The script will run automatically when you join the game

## Usage

### Auto Mode (Default)
The script starts automatically when loaded and continuously paints lands around you as you move.

### Manual Commands

```lua
-- Start automatic painting
AutoPainter:StartPainting()

-- Stop automatic painting
AutoPainter:StopPainting()

-- Toggle painting on/off
AutoPainter:Toggle()

-- Paint area around player once
AutoPainter:PaintAroundPlayer()

-- Paint specific area with custom radius
AutoPainter:PaintArea(Vector3.new(x, y, z), radius)
```

## Configuration

Edit these values at the top of the script to customize behavior:

```lua
local Config = {
    enabled = true,           -- Enable/disable the script
    paintDelay = 0.1,        -- Delay between painting (seconds)
    paintRadius = 50,        -- Radius around player to paint
    autoMode = true,         -- Auto-start painting when loaded
    paintColor = nil,        -- Uses your nation's color
    maxDistance = 100,       -- Maximum distance from spawn
}
```

### Configuration Options Explained

- **enabled**: Set to `false` to disable the script temporarily
- **paintDelay**: Lower values = faster painting (but may cause lag)
- **paintRadius**: How far around you to paint (in studs)
- **autoMode**: If `true`, starts painting immediately when script loads
- **maxDistance**: Maximum distance from your spawn point to paint

## Tips

1. **Optimal Settings**: Use `paintDelay = 0.1` and `paintRadius = 50` for balanced performance
2. **Large Areas**: Increase `paintRadius` to 100+ for faster territory claiming
3. **Avoid Detection**: Increase `paintDelay` to 0.5+ for more natural-looking painting
4. **Performance**: Lower `paintRadius` if you experience lag

## How It Works

1. The script detects land chunks near your character
2. It automatically sends paint requests to the game server
3. Lands are painted with your nation's color for protection
4. The script continuously monitors your position and paints new areas

## Troubleshooting

### Script not working?
- Make sure you're in Nations Roleplay 2
- Verify you have a nation and can paint manually
- Check if the game has been updated (remote names may change)

### Lands not painting?
- Ensure you have enough resources to paint
- Check if the area is already claimed by another nation
- Try increasing `paintDelay` to avoid rate limiting

### Getting kicked?
- Increase `paintDelay` to reduce server requests
- Lower `paintRadius` to paint fewer chunks at once
- Use manual mode instead of auto mode

## Compatibility

- ✅ Works with most Roblox executors
- ✅ Compatible with Nations Roleplay 2 (as of 2025)
- ⚠️ May need updates if game mechanics change

## Disclaimer

This script is for educational purposes. Use at your own risk. The author is not responsible for any consequences of using this script, including but not limited to game bans or account restrictions.

## Support

If the script stops working after a game update, the remote event names or game structure may have changed. You may need to:
1. Inspect the game's ReplicatedStorage for new remote names
2. Update the `getPaintRemote()` function accordingly
3. Check for changes in the land/map structure

## License

Free to use and modify. No attribution required.
