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
        string release = EpicGames.Core.JsonObject.Read(new EpicGames.Core.FileReference(version)).GetStringField("version");
        using var sha = System.Security.Cryptography.SHA256.Create();
        string hash = System.BitConverter.ToString(sha.ComputeHash(
            System.Text.Encoding.UTF8.GetBytes(System.IO.File.ReadAllText(manifest).Trim()))).Replace("-", "");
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
