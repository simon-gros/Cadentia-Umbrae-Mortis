using UnrealBuildTool;

public class CadentiaClientTarget : TargetRules
{
    public CadentiaClientTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Client;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Cadentia");
    }
}
