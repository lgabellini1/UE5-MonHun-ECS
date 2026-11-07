using UnrealBuildTool;

public class MonHunECSTarget : TargetRules
{
	public MonHunECSTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;

		ExtraModuleNames.Add("MonHunECS");
	}
}
