"""
Automated Maze Runner Level Setup Script
Run this in Unreal Editor via: Tools -> Execute Python Script
Or from the Python console in the Output Log
"""

import unreal

def setup_maze_level():
    """
    Automatically sets up the complete Maze Runner game level with:
    - Empty level creation
    - Lighting (Directional Light, Sky Light, Sky Atmosphere)
    - Floor plane
    - Player Start
    - MazeGenerator actor with hedge material
    - Project settings configuration
    """

    print("=" * 60)
    print("MAZE RUNNER - Automated Level Setup")
    print("=" * 60)

    # Get editor subsystems
    editor_actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    editor_asset_subsystem = unreal.get_editor_subsystem(unreal.EditorAssetSubsystem)
    level_editor_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)

    # 1. Create new empty level
    print("\n[1/9] Creating new empty level...")
    level_path = "/Game/Maps/MainLevel"

    # Create Maps folder if it doesn't exist
    if not editor_asset_subsystem.does_directory_exist("/Game/Maps"):
        editor_asset_subsystem.make_directory("/Game/Maps")

    # Create new level
    new_level = unreal.EditorLevelLibrary.new_level(level_path)
    if new_level:
        print(f"✓ Created level: {level_path}")
    else:
        print("✗ Failed to create level - it may already exist")
        # Load existing level
        unreal.EditorLevelLibrary.load_level(level_path)

    # 2. Add Directional Light
    print("\n[2/9] Adding Directional Light...")
    directional_light = editor_actor_subsystem.spawn_actor_from_class(
        unreal.DirectionalLight,
        location=unreal.Vector(0, 0, 500),
        rotation=unreal.Rotator(-45, 0, 0)
    )
    if directional_light:
        directional_light.set_actor_label("MainDirectionalLight")
        light_component = directional_light.get_component_by_class(unreal.DirectionalLightComponent)
        if light_component:
            light_component.set_editor_property("intensity", 4.0)
            light_component.set_editor_property("light_color", unreal.LinearColor(1.0, 0.95, 0.85, 1.0))
        print("✓ Added Directional Light")

    # 3. Add Sky Light
    print("\n[3/9] Adding Sky Light...")
    sky_light = editor_actor_subsystem.spawn_actor_from_class(
        unreal.SkyLight,
        location=unreal.Vector(0, 0, 500)
    )
    if sky_light:
        sky_light.set_actor_label("MainSkyLight")
        sky_component = sky_light.get_component_by_class(unreal.SkyLightComponent)
        if sky_component:
            sky_component.set_editor_property("intensity", 1.0)
        print("✓ Added Sky Light")

    # 4. Add Sky Atmosphere
    print("\n[4/9] Adding Sky Atmosphere...")
    sky_atmosphere = editor_actor_subsystem.spawn_actor_from_class(
        unreal.SkyAtmosphere,
        location=unreal.Vector(0, 0, 0)
    )
    if sky_atmosphere:
        sky_atmosphere.set_actor_label("SkyAtmosphere")
        print("✓ Added Sky Atmosphere")

    # 5. Create floor plane
    print("\n[5/9] Creating floor plane...")
    floor = editor_actor_subsystem.spawn_actor_from_class(
        unreal.StaticMeshActor,
        location=unreal.Vector(0, 0, -50)
    )
    if floor:
        floor.set_actor_label("Floor")
        floor.set_actor_scale3d(unreal.Vector(100, 100, 1))

        # Set cube mesh as floor
        static_mesh_component = floor.get_component_by_class(unreal.StaticMeshComponent)
        if static_mesh_component:
            cube_mesh = unreal.load_asset("/Engine/BasicShapes/Cube")
            if cube_mesh:
                static_mesh_component.set_static_mesh(cube_mesh)
                print("✓ Created floor plane")

    # 6. Add Player Start
    print("\n[6/9] Adding Player Start...")
    player_start = editor_actor_subsystem.spawn_actor_from_class(
        unreal.PlayerStart,
        location=unreal.Vector(0, 0, 200)
    )
    if player_start:
        player_start.set_actor_label("PlayerStart")
        print("✓ Added Player Start")

    # 7. Create green hedge material
    print("\n[7/9] Creating green hedge material...")
    material_path = "/Game/Materials/M_Hedge"

    # Create Materials folder if it doesn't exist
    if not editor_asset_subsystem.does_directory_exist("/Game/Materials"):
        editor_asset_subsystem.make_directory("/Game/Materials")

    # Check if material already exists
    hedge_material = unreal.load_asset(material_path)
    if not hedge_material:
        # Create new material
        asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
        material_factory = unreal.MaterialFactoryNew()

        hedge_material = asset_tools.create_asset(
            "M_Hedge",
            "/Game/Materials",
            unreal.Material,
            material_factory
        )

        if hedge_material:
            # Set material to green color
            # Note: We'll set a simple green base color
            # For full material graph editing, you'd need to use Material Expression nodes
            print("✓ Created hedge material (configure green color manually in Material Editor)")
            print("  Double-click /Game/Materials/M_Hedge and set Base Color to green (0, 0.5, 0)")
    else:
        print("✓ Hedge material already exists")

    # 8. Add and configure MazeGenerator
    print("\n[8/9] Adding MazeGenerator actor...")

    # Try to find the MazeGenerator class
    maze_generator_class = unreal.load_class(None, "/Script/MazeRunner.MazeGenerator")

    if maze_generator_class:
        maze_generator = editor_actor_subsystem.spawn_actor_from_class(
            maze_generator_class,
            location=unreal.Vector(0, 0, 0)
        )

        if maze_generator:
            maze_generator.set_actor_label("MazeGenerator")

            # Configure maze properties
            maze_generator.set_editor_property("maze_width", 21)
            maze_generator.set_editor_property("maze_height", 21)
            maze_generator.set_editor_property("cell_size", 400.0)
            maze_generator.set_editor_property("wall_height", 300.0)
            maze_generator.set_editor_property("wall_thickness", 50.0)

            # Assign cube mesh for hedges
            cube_mesh = unreal.load_asset("/Engine/BasicShapes/Cube")
            if cube_mesh:
                maze_generator.set_editor_property("hedge_mesh", cube_mesh)
                print("  ✓ Assigned cube mesh to hedge walls")

            # Assign hedge material
            if hedge_material:
                maze_generator.set_editor_property("hedge_material", hedge_material)
                print("  ✓ Assigned hedge material")

            print("✓ Added and configured MazeGenerator")
            print("  Note: Maze will generate automatically when you press Play")
    else:
        print("✗ Could not find MazeGenerator class")
        print("  Make sure the C++ project has been compiled successfully")

    # 9. Configure project settings
    print("\n[9/9] Configuring project settings...")
    try:
        # Set default maps
        game_maps_settings = unreal.get_default_object(unreal.GameMapsSettings)
        game_maps_settings.set_editor_property("game_default_map", level_path)
        game_maps_settings.set_editor_property("editor_startup_map", level_path)

        # Set game mode
        game_mode_path = "/Script/MazeRunner.MazeRunnerGameMode"
        game_maps_settings.set_editor_property("global_default_game_mode", game_mode_path)

        print("✓ Set default maps and game mode")
    except Exception as e:
        print(f"⚠ Could not configure project settings: {e}")
        print("  You may need to set these manually in Edit -> Project Settings -> Maps & Modes")

    # Save all assets
    print("\n[10/9] Saving all assets...")
    editor_asset_subsystem.save_directory("/Game/")

    # Save the level
    unreal.EditorLevelLibrary.save_current_level()

    print("\n" + "=" * 60)
    print("✓ SETUP COMPLETE!")
    print("=" * 60)
    print("\nNext steps:")
    print("1. Double-click /Game/Materials/M_Hedge in Content Browser")
    print("2. Set Base Color to green: RGB(0, 0.5, 0)")
    print("3. Click Apply and Save")
    print("4. Press the Play button to see your maze!")
    print("\nControls:")
    print("  WASD - Move")
    print("  Mouse - Look around")
    print("  Spacebar - Jump")
    print("  Ctrl - Swing sword")
    print("  Q - Use Super Jump (when available)")
    print("  E - Use Flash Bomb (when available)")
    print("=" * 60)

# Run the setup
if __name__ == "__main__":
    setup_maze_level()
