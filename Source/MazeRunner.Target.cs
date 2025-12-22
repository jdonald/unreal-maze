using UnrealBuildTool;
using System.Collections.Generic;

public class MazeRunnerTarget : TargetRules
{
	public MazeRunnerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MazeRunner");
	}
}
