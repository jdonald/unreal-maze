# Automated Maze Runner Level Setup

This directory contains Python scripts to automatically set up your Maze Runner game level in Unreal Engine.

## Quick Start

### Option 1: Run from Python Console (Recommended)

1. **Open Unreal Editor** with the MazeRunner project
2. **Enable Python Plugin** (if not already enabled):
   - Go to **Edit → Plugins**
   - Search for "Python Editor Script Plugin"
   - Check the box to enable it
   - Restart the editor if prompted

3. **Open Python Console**:
   - Go to **Window → Developer Tools → Output Log**
   - Click the **Cmd** dropdown at the bottom
   - Select **Python**

4. **Run the setup script**:
   ```python
   import sys
   sys.path.append('/Users/jdonald/unreal-maze/Content/Python')  # Update path as needed
   import setup_maze_level
   setup_maze_level.setup_maze_level()
   ```

### Option 2: Run from Menu

1. **Enable Python Plugin** (see above)
2. Go to **Tools → Execute Python Script**
3. Browse to `Content/Python/setup_maze_level.py`
4. Click **Execute**

### Option 3: Run from Content Browser

1. **Enable Python Plugin** (see above)
2. In **Content Browser**, navigate to `Content/Python/`
3. Right-click on `setup_maze_level.py`
4. Select **Execute Python Script**

## What the Script Does

The `setup_maze_level.py` script automatically:

1. ✅ Creates a new empty level at `/Game/Maps/MainLevel`
2. ✅ Adds Directional Light for main scene lighting
3. ✅ Adds Sky Light for ambient lighting
4. ✅ Adds Sky Atmosphere for realistic sky
5. ✅ Creates a floor plane using a scaled cube
6. ✅ Adds Player Start actor
7. ✅ Creates green hedge material (`/Game/Materials/M_Hedge`)
8. ✅ Spawns and configures MazeGenerator actor with proper settings
9. ✅ Sets project default maps and game mode

## After Running the Script

### Finish Material Setup (1 minute)

The script creates the hedge material but you need to set the color:

1. In **Content Browser**, navigate to **Content → Materials**
2. **Double-click** `M_Hedge` to open Material Editor
3. In the material graph:
   - Hold **3** key and **left-click** to create a `Constant3Vector` node
   - In the Details panel, set RGB to: **R=0, G=0.5, B=0** (green)
   - Drag from the node's output to **Base Color** input
4. Click **Apply** and **Save**
5. Close the Material Editor

### Alternative: Quick Material Color

If the above doesn't work, try this simpler approach:

1. Double-click `M_Hedge`
2. In the **Details** panel on the left, find **Physical Material**
3. Look for any color/tint properties
4. Or simply: Hold **V** and click to create a Vector Parameter, set it to green, connect to Base Color

### Play the Game!

1. Make sure the level `MainLevel` is open
2. Press the **Play** button (or Alt+P)
3. You should see:
   - A procedurally generated maze with green hedges
   - First-person camera view
   - HUD showing Score, Health, Level, etc.
   - 5 enemies patrolling the maze

## Troubleshooting

### "Could not find MazeGenerator class"

- Make sure the C++ project compiled successfully
- Try closing and reopening Unreal Editor
- Rebuild the project from your IDE (Xcode/Visual Studio)

### "Python is not enabled"

- Go to **Edit → Plugins**
- Enable "Python Editor Script Plugin"
- Restart Unreal Editor

### Script fails to run

- Check the **Output Log** for detailed error messages
- Make sure you're running UE 5.7.1 or compatible version
- Try running the script line-by-line in the Python console

### Black screen when playing

- Make sure the script completed successfully (check Output Log)
- Verify lights were added (check World Outliner)
- Check that MazeGenerator has HedgeMesh and HedgeMaterial assigned
- Make sure you set the material to green (see "Finish Material Setup" above)

### Can't find Python console

- **Window → Developer Tools → Output Log**
- At the bottom, change dropdown from **Cmd** to **Python**

## Manual Setup (If Script Fails)

If the automated script doesn't work, follow the manual setup guide in the main README.md file.

## Advanced: Customizing the Script

You can edit `setup_maze_level.py` to customize:

- Maze dimensions (`maze_width`, `maze_height`)
- Cell size and wall height
- Light intensity and colors
- Floor size and position
- Material properties

Simply open the file in any text editor and modify the values in the script.
