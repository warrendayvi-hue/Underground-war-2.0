# Nations Roleplay 2 - Auto Paint Lands Protection Script

A Lua script for Roblox's Nations Roleplay 2 game that automatically paints lands for protection.

## Features

- **Automatic Land Detection**: Scans and finds all available lands in the game
- **Auto-Painting**: Automatically paints unpainted lands with protection color
- **Configurable Settings**: Adjust paint delay, range, and color
- **Range-Based Painting**: Only paints lands within a specified range
- **Debug Mode**: Detailed logging for troubleshooting
- **Runtime Controls**: Start/stop and configure the script while it's running

## Installation

### Method 1: Executor
1. Copy the contents of `nations_roleplay_2_auto_paint.lua`
2. Paste it into your Roblox script executor
3. Execute the script
4. The script will start automatically

### Method 2: Auto-Execute
1. Place the script in your executor's auto-execute folder
2. Launch Nations Roleplay 2
3. The script will run automatically when you join the game

## Usage

Once the script is running, it will automatically start painting lands. You can control it using these commands in the console (F9):

### Commands

```lua
-- Check the status of the script
_G.NationsAutoPaint.status()

-- Stop auto painting
_G.NationsAutoPaint.stop()

-- Start auto painting
_G.NationsAutoPaint.start()

-- Set paint delay (in seconds)
_G.NationsAutoPaint.setDelay(0.5)

-- Set maximum range for painting (in studs)
_G.NationsAutoPaint.setRange(150)

-- Set protection color (RGB values between 0 and 1)
_G.NationsAutoPaint.setColor(0, 0, 1)  -- Blue
_G.NationsAutoPaint.setColor(1, 0, 0)  -- Red
_G.NationsAutoPaint.setColor(0, 1, 0)  -- Green

-- Clear the painted lands cache (repaint all lands)
_G.NationsAutoPaint.clearPainted()
```

## Configuration

You can modify these settings at the top of the script:

```lua
local CONFIG = {
    PAINT_DELAY = 0.1,              -- Delay between each paint action (seconds)
    AUTO_PAINT_ENABLED = true,       -- Enable/disable auto painting
    PROTECTION_COLOR = Color3.new(0, 0, 1), -- Blue color for protection
    MAX_RANGE = 100,                 -- Maximum range to paint lands (studs)
    DEBUG_MODE = true                -- Enable debug messages
}
```

### Configuration Options

- **PAINT_DELAY**: Time to wait between painting each land. Increase this if you're getting kicked or if the game rate-limits you
- **AUTO_PAINT_ENABLED**: Set to `false` to prevent auto-painting on startup
- **PROTECTION_COLOR**: The color to paint lands with (RGB values)
- **MAX_RANGE**: Maximum distance from your character to paint lands
- **DEBUG_MODE**: Shows detailed messages in the console

## How It Works

1. The script searches for the land painting remote function/event in ReplicatedStorage
2. It scans the workspace for land objects (checks common locations)
3. For each land found:
   - Checks if it's already painted
   - Checks if it's within range
   - Paints it with the protection color
4. Repeats the cycle continuously while enabled

## Troubleshooting

### Script doesn't find lands
- The game structure might have changed. Check the workspace in Roblox Studio for where lands are located
- Modify the `getAllLands()` function to search in the correct location

### Script doesn't paint
- The remote event/function name might be different. Check ReplicatedStorage in the game
- Modify the `getLandRemote()` function to use the correct remote name
- Make sure you're close enough to the lands (within `MAX_RANGE`)

### Getting kicked/detected
- Increase the `PAINT_DELAY` value to make painting slower and more human-like
- Reduce the `MAX_RANGE` to paint fewer lands at once
- Consider adding random delays

## Disclaimer

This script is for educational purposes only. Using scripts in Roblox games may violate the game's Terms of Service and could result in account penalties. Use at your own risk.

## License

This project is provided as-is for educational purposes.
