using UnrealBuildTool;

public class ProjectMayah : ModuleRules
{
	public ProjectMayah(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"HeadMountedDisplay",
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"AIModule",
			"NavigationSystem",
			"Niagara",
			"AudioMixer"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"Slate",
			"SlateCore",
			"OnlineSubsystem",
			"OnlineSubsystemSteam",
			"UMG"
		});

		// Uncomment if using online features
		// DynamicallyLoadedModuleNames.Add("OnlineSubsystemSteam");
	}
}