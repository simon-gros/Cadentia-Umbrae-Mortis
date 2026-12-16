using UnrealBuildTool;

public class CadentiaServerTarget : TargetRules
{
    public CadentiaServerTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Cadentia");
    }
}
