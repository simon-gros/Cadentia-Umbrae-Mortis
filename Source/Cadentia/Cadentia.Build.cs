using UnrealBuildTool;

public class Cadentia : ModuleRules
{
    public Cadentia(ReadOnlyTargetRules target) : base(target)
    {
        string root = System.IO.Path.GetFullPath(System.IO.Path.Combine(ModuleDirectory, "../.."));
        string version = System.IO.Path.Combine(root, "version.json");
        string manifest = System.IO.Path.Combine(root, "Config/Gameplay.manifest");
        ExternalDependencies.Add(version);
        ExternalDependencies.Add(manifest);
        using var metadata = System.Text.Json.JsonDocument.Parse(System.IO.File.ReadAllText(version));
        string release = metadata.RootElement.GetProperty("version").GetString()!;
        string hash = System.Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(
            System.Text.Encoding.UTF8.GetBytes(System.IO.File.ReadAllText(manifest).Trim())));
        PrivateDefinitions.Add($"CAD_RELEASE=\"{release}\"");
        PrivateDefinitions.Add($"CAD_CONTENT=\"{hash}\"");
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
        if (target.Type != TargetType.Server)
        {
            PrivateDependencyModuleNames.Add("InputCore");
        }
    }
}
