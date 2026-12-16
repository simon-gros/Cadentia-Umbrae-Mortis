using UnrealBuildTool;

public class CadentiaEditorTarget : TargetRules
{
    public CadentiaEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Cadentia");
    }
}
