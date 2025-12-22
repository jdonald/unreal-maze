"""
Enhanced Input Setup Script for Maze Runner
Creates Input Actions and Input Mapping Context for the game

Run this after the level setup script to configure Enhanced Input system
"""

import unreal

def create_enhanced_input_assets():
    """
    Creates Enhanced Input assets:
    - Input Actions for Move, Look, Jump, Sword, SuperJump, FlashBomb
    - Input Mapping Context with all key bindings
    """

    print("=" * 60)
    print("MAZE RUNNER - Enhanced Input Setup")
    print("=" * 60)

    # Get asset tools
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    editor_asset_lib = unreal.EditorAssetLibrary()

    # Create Input folder if it doesn't exist
    input_folder = "/Game/Input"
    if not editor_asset_lib.does_directory_exist(input_folder):
        editor_asset_lib.make_directory(input_folder)

    print("\n[1/7] Creating Input Actions...")

    # Helper function to create an input action
    def create_input_action(name, value_type, description):
        action_path = f"{input_folder}/{name}"
        if not editor_asset_lib.does_asset_exist(action_path):
            # In UE5, pass None as factory - engine infers correct factory from asset class
            action = asset_tools.create_asset(name, input_folder, unreal.InputAction, None)
            if action:
                action.set_editor_property("value_type", value_type)
                unreal.EditorAssetLibrary.save_asset(action_path)
                print(f"  + Created {name} ({description})")
                return action
            else:
                print(f"  ! Failed to create {name}")
                return None
        else:
            print(f"  - {name} already exists")
            return unreal.load_asset(action_path)

    # Create all input actions
    # Movement uses separate 1D axes for simpler IMC configuration (no complex modifiers needed)
    create_input_action("IA_MoveForward", unreal.InputActionValueType.AXIS1D, "1D Axis for W/S")
    create_input_action("IA_MoveRight", unreal.InputActionValueType.AXIS1D, "1D Axis for A/D")
    create_input_action("IA_Look", unreal.InputActionValueType.AXIS2D, "2D Vector for mouse")
    create_input_action("IA_Jump", unreal.InputActionValueType.BOOLEAN, "Boolean for spacebar")
    create_input_action("IA_Sword", unreal.InputActionValueType.BOOLEAN, "Boolean for Ctrl")
    create_input_action("IA_SuperJump", unreal.InputActionValueType.BOOLEAN, "Boolean for Q")
    create_input_action("IA_FlashBomb", unreal.InputActionValueType.BOOLEAN, "Boolean for E")

    print("\n[2/7] Creating Input Mapping Context...")

    # Create IMC_Default
    imc_path = f"{input_folder}/IMC_Default"
    if not editor_asset_lib.does_asset_exist(imc_path):
        # In UE5, pass None as factory - engine infers correct factory from asset class
        imc = asset_tools.create_asset("IMC_Default", input_folder, unreal.InputMappingContext, None)
        if imc:
            print("  + Created IMC_Default")

            # Note: We cannot programmatically add mappings via Python in UE 5.7
            # The user will need to manually add key mappings in the editor
            unreal.EditorAssetLibrary.save_asset(imc_path)
        else:
            print("  ! Failed to create IMC_Default")
    else:
        print("  - IMC_Default already exists")
        imc = unreal.load_asset(imc_path)

    print("\n[3/7] Configuring Player Character Blueprint...")

    # Try to find or create BP_Player
    bp_player_path = "/Game/Blueprints/BP_Player"
    if not editor_asset_lib.does_asset_exist(bp_player_path):
        print("  Creating BP_Player blueprint...")

        # Get the C++ class
        player_class = unreal.load_class(None, "/Script/MazeRunner.MazePlayerCharacter")

        if player_class:
            # Create blueprint
            bp_factory = unreal.BlueprintFactory()
            bp_factory.set_editor_property("parent_class", player_class)

            bp_player = asset_tools.create_asset("BP_Player", "/Game/Blueprints", unreal.Blueprint, bp_factory)

            if bp_player:
                print("  ✓ Created BP_Player")

                # Note: Cannot set properties on blueprint via Python easily
                # The user will need to assign Input Actions in the editor
                unreal.EditorAssetLibrary.save_asset(bp_player_path)
            else:
                print("  ✗ Failed to create BP_Player")
        else:
            print("  ✗ Could not find MazePlayerCharacter C++ class")
    else:
        print("  ✓ BP_Player already exists")

    print("\n" + "=" * 60)
    print("ENHANCED INPUT SETUP COMPLETE!")
    print("=" * 60)
    print("\nMANUAL STEPS REQUIRED:")
    print("\n1. Open /Game/Input/IMC_Default in the editor")
    print("2. Add the following mappings:")
    print("   IA_MoveForward:")
    print("     - W key (no modifiers)")
    print("     - S key with 'Negate' modifier")
    print("   IA_MoveRight:")
    print("     - D key (no modifiers)")
    print("     - A key with 'Negate' modifier")
    print("   IA_Look:")
    print("     - Mouse XY 2D-Axis (no modifiers needed)")
    print("   IA_Jump: Spacebar")
    print("   IA_Sword: Left Ctrl")
    print("   IA_SuperJump: Q")
    print("   IA_FlashBomb: E")
    print("\n3. Open /Game/Blueprints/BP_Player")
    print("4. In Class Defaults, under 'Input' category:")
    print("   - Default Mapping Context: IMC_Default")
    print("   - Move Forward Action: IA_MoveForward")
    print("   - Move Right Action: IA_MoveRight")
    print("   - Look Action: IA_Look")
    print("   - Jump Action: IA_Jump")
    print("   - Sword Action: IA_Sword")
    print("   - Super Jump Action: IA_SuperJump")
    print("   - Flash Bomb Action: IA_FlashBomb")
    print("\n5. Save all assets")
    print("6. Press Play to test!")
    print("=" * 60)

# Run the setup
if __name__ == "__main__":
    create_enhanced_input_assets()
