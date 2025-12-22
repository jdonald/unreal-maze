# Maze Runner - 3D FPS Maze Game

A 3D first-person maze-running game built with Unreal Engine 5, featuring procedurally generated mazes, enemy AI, power-ups, and a scoring system.

![sample screenshot](screenshot.png)

## Game Features

### Core Gameplay
- **Procedurally Generated Mazes**: Each level features a unique maze layout generated using recursive backtracking algorithm
- **Green Hedge Aesthetics**: Maze walls styled as green hedges creating a classic maze-running atmosphere
- **FPS Controls**: Smooth first-person movement with WASD, mouse look, and jump mechanics
- **Unlimited Lives**: Focus on improving your score without game-over penalties

### Combat System
- **Sword Combat**: Press Ctrl to swing your sword and knock out enemies
- **Enemy AI**: Intelligent enemies patrol the maze and chase the player when detected
- **Contact Damage**: Enemies deal damage on contact, so stay alert!

### Movement & Exploration
- **WASD Movement**: Standard FPS movement controls
- **Jump Mechanic**: Spacebar to jump - doesn't clear hedge height but provides better view ahead
- **Mouse Look**: Free camera control for full 360-degree awareness
- **Super Jump Power-up**: Single-use ability to leap over hedge walls as shortcuts (Press Q)

### Power-Ups
Enemies drop power-ups on death:
- **Super Jump** (20% drop chance): Jump high enough to clear one hedge wall - perfect for shortcuts!
- **Flash Bomb** (15% drop chance): Eliminate all enemies in a wide radius (Press E)

### Scoring System
Earn points through multiple ways:
- **Enemy Kills**: 100 points per enemy defeated
- **Level Completion**: 500 bonus points for reaching the exit
- **Time Bonus**: Faster completion = higher score! (10 points per second under target time)
- **Progressive Difficulty**: More enemies spawn each level for greater challenge

## Controls

| Action | Key/Input |
|--------|-----------|
| Move Forward | W |
| Move Backward | S |
| Strafe Left | A |
| Strafe Right | D |
| Jump | Spacebar |
| Look Around | Mouse |
| Swing Sword | Left/Right Ctrl |
| Use Super Jump | Q |
| Use Flash Bomb | E |

## Game Systems

### Procedural Maze Generation
- Mazes are generated using recursive backtracking algorithm
- Configurable maze size (default: 21x21 grid)
- Guaranteed solvable paths from start to exit
- Random enemy spawn points throughout the maze

### Enemy AI System
- **Patrol Behavior**: Enemies wander the maze when player is out of range
- **Chase Behavior**: Enemies pursue player when detected (within 800 units)
- **Navigation**: Uses Unreal's navigation system for intelligent pathfinding
- **Contact Damage**: 50 damage per hit with 1-second cooldown

### Level Progression
- Levels increase in difficulty automatically
- Base: 5 enemies per level
- Each new level adds 2 more enemies
- Faster completion times yield higher time bonuses
- Target time: 120 seconds for maximum bonus

### Health System
- Starting health: 100 HP
- Visual health bar on HUD
- Respawn on death (unlimited lives)
- Respawn at level start location

## Technical Implementation

### C++ Classes

#### Core Systems
- **AMazeGenerator**: Procedural maze generation and wall creation
- **AMazeRunnerGameMode**: Game state management, scoring, and level progression
- **AMazeRunnerHUD**: On-screen display of score, health, time, and power-ups

#### Characters
- **AMazePlayerCharacter**: Player controller with FPS movement, jump, and combat
- **AEnemyCharacter**: AI-controlled enemy with patrol/chase behavior and contact damage

#### Gameplay Elements
- **APowerUpBase**: Collectible power-up system with rotating visual effects
- **ALevelExitTrigger**: Level completion trigger at maze exit

### Key Features Implemented
- Recursive backtracking maze generation algorithm
- AI navigation with patrol and chase states
- Sword combat with line-trace hit detection
- Power-up drop system with probability-based spawning
- Time-based scoring with completion bonuses
- HUD rendering with Canvas-based UI
- Unlimited respawn system

## Project Setup

### Requirements
- Unreal Engine 5.3 or higher
- C++17 compiler support
- **Windows**: Visual Studio 2022
- **macOS**: Xcode 14.1 or higher

### Building the Project

1. **Clone the repository**
   ```bash
   git clone <repository-url>
   cd unreal-maze
   ```

#### For Windows (Visual Studio)

2. **Generate project files**
   - Right-click `MazeRunner.uproject`
   - Select "Generate Visual Studio project files"

3. **Open in Visual Studio**
   - Open `MazeRunner.sln`
   - Build the solution (Ctrl+Shift+B)

4. **Open in Unreal Editor**
   - Double-click `MazeRunner.uproject`
   - Wait for initial compilation

#### For macOS (Xcode)

2. **Generate project files**
   - Right-click `MazeRunner.uproject`
   - Select "Services" > "Generate Xcode Project"
   - Or from Terminal:
     ```bash
     /path/to/UnrealEngine/Engine/Build/BatchFiles/Mac/GenerateProjectFiles.sh -project="$(pwd)/MazeRunner.uproject" -game
     ```

3. **Open in Xcode**
   - Open `MazeRunner.xcworkspace`
   - Select the "MazeRunner - Mac" scheme
   - Build the project (Cmd+B)

4. **Open in Unreal Editor**
   - Double-click `MazeRunner.uproject`
   - Wait for initial compilation
   - If prompted, select "Yes" to rebuild modules

### Setting Up the Level

#### Option A: Automated Setup (Recommended - 2 minutes)

Use the provided Python script to automatically set up everything:

1. **Enable Python Plugin** (one-time setup):
   - Go to **Edit → Plugins**
   - Search for "Python Editor Script Plugin"
   - Check the box to enable it
   - Restart editor if prompted

2. **Run the setup script**:
   - Open **Window → Developer Tools → Output Log**
   - Switch to **Python** console (dropdown at bottom)
   - Run these commands (update the path to match your system):
     ```python
     import sys
     sys.path.append('/Users/jdonald/unreal-maze/Content/Python')  # Update this path
     import setup_maze_level
     setup_maze_level.setup_maze_level()
     ```
   - **OR** use **Tools → Execute Python Script** and select `Content/Python/setup_maze_level.py`

3. **Finish the material** (the script can't automate this part):
   - Open `Content/Materials/M_Hedge` in the Material Editor
   - Hold **3** and click to create a `Constant3Vector` node
   - Set it to green RGB(0, 0.5, 0)
   - Connect to Base Color input
   - Click **Apply** and **Save**

4. **Press Play!** The maze should now be visible and playable.

See `Content/Python/README_SETUP.md` for detailed instructions and troubleshooting.

#### Option B: Manual Setup (15-20 minutes)

If the automated script doesn't work, follow these steps:

1. **Create the Main Level**
   - File → New Level → Empty Level
   - Save as `Content/Maps/MainLevel`
   - Edit → Project Settings → Maps & Modes → Set as default map

2. **Add Lighting**
   - Add **Directional Light** (intensity: 4.0, rotation: -45° pitch)
   - Add **Sky Light** (intensity: 1.0)
   - Add **Sky Atmosphere**

3. **Add Floor** (optional)
   - Add a **Cube** static mesh actor
   - Scale to (100, 100, 1)
   - Position at Z = -50

4. **Add Player Start**
   - Place **Player Start** actor at (0, 0, 200)

5. **Create Hedge Material**
   - Content Browser → Right-click → Material
   - Name it `M_Hedge`
   - Set Base Color to green RGB(0, 0.5, 0)

6. **Add Maze Generator**
   - Find `MazeGenerator` in C++ Classes/MazeRunner
   - Drag into level at (0, 0, 0)
   - In Details panel:
     - **Hedge Mesh**: /Engine/BasicShapes/Cube
     - **Hedge Material**: M_Hedge you just created
     - Maze Width/Height: 21
     - Cell Size: 400
     - Wall Height: 300

7. **Press Play!**

### Blueprint Extensions (Optional)

While the game is fully functional in C++, you can extend it with Blueprints:

- **BP_MazeGenerator**: Blueprint child of MazeGenerator for visual maze customization
- **BP_Player**: Blueprint child of MazePlayerCharacter for VFX and animations
- **BP_Enemy**: Blueprint child of EnemyCharacter for unique enemy types
- **BP_PowerUp**: Blueprint child of PowerUpBase for visual effects

## Game Design Notes

### Balance Considerations
- Jump height deliberately set to NOT clear hedge walls (500 velocity)
- Super Jump provides strategic shortcut opportunities (1200 velocity)
- Enemy detection range balanced for fair chase sequences (800 units)
- Power-up drop rates tuned for challenging but rewarding gameplay
- Time bonus encourages speed-running while maintaining challenge

### Future Enhancement Ideas
- Multiple enemy types with different behaviors
- Additional power-up varieties (speed boost, shield, etc.)
- Procedural texture variation for maze walls
- Particle effects for combat and power-ups
- Sound effects and background music
- Minimap or fog-of-war system
- Online leaderboards
- Daily challenge mazes with fixed seeds

## Code Architecture

### Module Structure
```
Source/MazeRunner/
├── MazeRunner.h/cpp           # Module definition
├── MazeRunnerGameMode.h/cpp   # Game mode and scoring
├── MazePlayerCharacter.h/cpp  # Player controller
├── EnemyCharacter.h/cpp       # Enemy AI
├── MazeGenerator.h/cpp        # Procedural generation
├── PowerUpBase.h/cpp          # Power-up system
├── LevelExitTrigger.h/cpp     # Level completion
└── MazeRunnerHUD.h/cpp        # UI rendering
```

### Key Algorithms

#### Maze Generation (Recursive Backtracking)
1. Initialize grid with all walls
2. Start at random position
3. Mark current cell as path
4. Randomly select unvisited neighbor
5. Carve path to neighbor
6. Recursively continue from neighbor
7. Backtrack when no unvisited neighbors remain

#### Enemy AI State Machine
1. **Patrol State**: Navigate to random waypoints
2. **Detection Check**: Distance check to player each frame
3. **Chase State**: Use AI navigation to pursue player
4. **Return to Patrol**: When player exits detection range

## License

See LICENSE file for details.

## Credits

Built with Unreal Engine 5
Procedural generation using recursive backtracking algorithm
AI powered by Unreal's Navigation System

---

**Have fun running the maze! Try to beat your high score! 🏃‍♂️🌿⚔️**
