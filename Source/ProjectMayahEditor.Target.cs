using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectMayahEditorTarget : TargetRules
{
	public ProjectMayahEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ProjectMayah");
	}
}