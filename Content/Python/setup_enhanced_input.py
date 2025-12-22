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

    # Create IA_Move (Vector2D for WASD)
    move_action_path = f"{input_folder}/IA_Move"
    if not editor_asset_lib.does_asset_exist(move_action_path):
        move_action_factory = unreal.InputActionFactory()
        move_action = asset_tools.create_asset("IA_Move", input_folder, unreal.InputAction, move_action_factory)
        if move_action:
            move_action.set_editor_property("value_type", unreal.InputActionValueType.AXIS2D)
            unreal.EditorAssetLibrary.save_asset(move_action_path)
            print("  ✓ Created IA_Move (2D Vector for WASD)")
    else:
        print("  ✓ IA_Move already exists")

    # Create IA_Look (Vector2D for mouse)
    look_action_path = f"{input_folder}/IA_Look"
    if not editor_asset_lib.does_asset_exist(look_action_path):
        look_action_factory = unreal.InputActionFactory()
        look_action = asset_tools.create_asset("IA_Look", input_folder, unreal.InputAction, look_action_factory)
        if look_action:
            look_action.set_editor_property("value_type", unreal.InputActionValueType.AXIS2D)
            unreal.EditorAssetLibrary.save_asset(look_action_path)
            print("  ✓ Created IA_Look (2D Vector for mouse)")
    else:
        print("  ✓ IA_Look already exists")

    # Create IA_Jump (Boolean for spacebar)
    jump_action_path = f"{input_folder}/IA_Jump"
    if not editor_asset_lib.does_asset_exist(jump_action_path):
        jump_action_factory = unreal.InputActionFactory()
        jump_action = asset_tools.create_asset("IA_Jump", input_folder, unreal.InputAction, jump_action_factory)
        if jump_action:
            jump_action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
            unreal.EditorAssetLibrary.save_asset(jump_action_path)
            print("  ✓ Created IA_Jump (Boolean for spacebar)")
    else:
        print("  ✓ IA_Jump already exists")

    # Create IA_Sword (Boolean for Ctrl)
    sword_action_path = f"{input_folder}/IA_Sword"
    if not editor_asset_lib.does_asset_exist(sword_action_path):
        sword_action_factory = unreal.InputActionFactory()
        sword_action = asset_tools.create_asset("IA_Sword", input_folder, unreal.InputAction, sword_action_factory)
        if sword_action:
            sword_action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
            unreal.EditorAssetLibrary.save_asset(sword_action_path)
            print("  ✓ Created IA_Sword (Boolean for Ctrl)")
    else:
        print("  ✓ IA_Sword already exists")

    # Create IA_SuperJump (Boolean for Q)
    superjump_action_path = f"{input_folder}/IA_SuperJump"
    if not editor_asset_lib.does_asset_exist(superjump_action_path):
        superjump_action_factory = unreal.InputActionFactory()
        superjump_action = asset_tools.create_asset("IA_SuperJump", input_folder, unreal.InputAction, superjump_action_factory)
        if superjump_action:
            superjump_action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
            unreal.EditorAssetLibrary.save_asset(superjump_action_path)
            print("  ✓ Created IA_SuperJump (Boolean for Q)")
    else:
        print("  ✓ IA_SuperJump already exists")

    # Create IA_FlashBomb (Boolean for E)
    flashbomb_action_path = f"{input_folder}/IA_FlashBomb"
    if not editor_asset_lib.does_asset_exist(flashbomb_action_path):
        flashbomb_action_factory = unreal.InputActionFactory()
        flashbomb_action = asset_tools.create_asset("IA_FlashBomb", input_folder, unreal.InputAction, flashbomb_action_factory)
        if flashbomb_action:
            flashbomb_action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
            unreal.EditorAssetLibrary.save_asset(flashbomb_action_path)
            print("  ✓ Created IA_FlashBomb (Boolean for E)")
    else:
        print("  ✓ IA_FlashBomb already exists")

    print("\n[2/7] Creating Input Mapping Context...")

    # Create IMC_Default
    imc_path = f"{input_folder}/IMC_Default"
    if not editor_asset_lib.does_asset_exist(imc_path):
        imc_factory = unreal.InputMappingContextFactory()
        imc = asset_tools.create_asset("IMC_Default", input_folder, unreal.InputMappingContext, imc_factory)
        if imc:
            print("  ✓ Created IMC_Default")

            # Note: We cannot programmatically add mappings via Python in UE 5.7
            # The user will need to manually add key mappings in the editor
            unreal.EditorAssetLibrary.save_asset(imc_path)
        else:
            print("  ✗ Failed to create IMC_Default")
    else:
        print("  ✓ IMC_Default already exists")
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
    print("✓ ENHANCED INPUT SETUP COMPLETE!")
    print("=" * 60)
    print("\nMANUAL STEPS REQUIRED:")
    print("\n1. Open /Game/Input/IMC_Default in the editor")
    print("2. Add the following mappings:")
    print("   - IA_Move: W (value: 0, 1), S (value: 0, -1), A (value: -1, 0), D (value: 1, 0)")
    print("   - IA_Look: Mouse X (value: 1, 0), Mouse Y (value: 0, -1)")
    print("   - IA_Jump: Spacebar")
    print("   - IA_Sword: Left Ctrl (or Right Ctrl)")
    print("   - IA_SuperJump: Q")
    print("   - IA_FlashBomb: E")
    print("\n3. Open /Game/Blueprints/BP_Player (or the C++ class defaults)")
    print("4. In the Details panel under 'Input' category:")
    print("   - Set Default Mapping Context: IMC_Default")
    print("   - Set Move Action: IA_Move")
    print("   - Set Look Action: IA_Look")
    print("   - Set Jump Action: IA_Jump")
    print("   - Set Sword Action: IA_Sword")
    print("   - Set Super Jump Action: IA_SuperJump")
    print("   - Set Flash Bomb Action: IA_FlashBomb")
    print("\n5. Save all assets")
    print("6. Press Play to test!")
    print("=" * 60)

# Run the setup
if __name__ == "__main__":
    create_enhanced_input_assets()
