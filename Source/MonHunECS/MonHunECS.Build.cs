using UnrealBuildTool;

public class MonHunECS : ModuleRules
{
	public MonHunECS(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"ECS",
				"EnhancedInput",
				"DeveloperSettings",
				"UMG",
				"Slate",
				"SlateCore"
			}
		);
	}
}