using UnrealBuildTool;

public class Cadentia : ModuleRules
{
    public Cadentia(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
        if (target.Type != TargetType.Server)
        {
            PrivateDependencyModuleNames.Add("InputCore");
        }
    }
}
