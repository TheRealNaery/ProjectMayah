using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectMayahTarget : TargetRules
{
	public ProjectMayahTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ProjectMayah");
	}
}