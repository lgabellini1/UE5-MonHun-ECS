using UnrealBuildTool;

public class MonHunECSEditorTarget : TargetRules
{
	public MonHunECSEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;

		ExtraModuleNames.Add("MonHunECS");
	}
}