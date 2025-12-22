using UnrealBuildTool;
using System.Collections.Generic;

public class MazeRunnerEditorTarget : TargetRules
{
	public MazeRunnerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MazeRunner");
	}
}
