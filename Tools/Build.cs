using System.Diagnostics;

var package = args.Length == 5 && args[3] == "package" && args[1] != "Editor";
if ((!package && args.Length != 3) || args[0] is not ("Linux" or "Win64") ||
    args[1] is not ("Editor" or "Client" or "Server") ||
    args[2] is not ("Development" or "DebugGame" or "Shipping") ||
    (args[1] == "Editor" && args[2] == "Shipping"))
{
    Console.Error.WriteLine("Expected: Linux|Win64 Editor|Client|Server Development|DebugGame|Shipping (no Shipping editor)");
    return 2;
}

var root = Environment.GetEnvironmentVariable("UE_ROOT");
var project = Path.GetFullPath("Cadentia.uproject");
var windows = OperatingSystem.IsWindows();
if (string.IsNullOrEmpty(root) || !Directory.Exists(root) || !File.Exists(project) ||
    args[0] != (windows ? "Win64" : "Linux"))
{
    Console.Error.WriteLine("Set UE_ROOT to the source checkout and run from the project root on the target OS.");
    return 2;
}

var git = new ProcessStartInfo("git") {
    ArgumentList = { "-C", root, "rev-parse", "HEAD" }, RedirectStandardOutput = true
};
using var check = Process.Start(git)!;
var revision = check.StandardOutput.ReadToEnd().Trim();
check.WaitForExit();
if (check.ExitCode != 0 || revision != File.ReadAllText("Tools/engine-revision.txt").Trim())
{
    Console.Error.WriteLine("Unreal source revision mismatch: " + revision);
    return 2;
}

int Run(string relativeScript, params string[] arguments)
{
    var script = Path.Combine(Path.GetFullPath(root), "Engine", "Build", "BatchFiles", relativeScript);
    var build = new ProcessStartInfo(windows ? "cmd.exe" : "/bin/bash");
    if (windows) build.ArgumentList.Add("/c");
    build.ArgumentList.Add(script);
    foreach (var value in arguments) build.ArgumentList.Add(value);
    using var process = Process.Start(build)!;
    process.WaitForExit();
    return process.ExitCode;
}

int Compile(string target, string config) =>
    Run(windows ? "Build.bat" : "Linux/Build.sh", "Cadentia" + target,
        args[0], config, "-Project=" + project, "-WaitMutex");

if (package)
{
    var editor = Compile("Editor", "Development");
    if (editor != 0) return editor;
}

var result = Compile(args[1], args[2]);
if (!package || result != 0) return result;

var flags = new List<string> {
    "BuildCookRun", "-project=" + project, "-noP4", "-unattended", "-utf8output",
    "-platform=" + args[0], "-serverplatform=" + args[0],
    "-clientconfig=" + args[2], "-serverconfig=" + args[2],
    "-cook", "-map=/Engine/Maps/Entry+/Engine/Maps/Templates/Template_Default",
    "-stage", "-pak", "-package", "-archive", "-archivedirectory=" + Path.GetFullPath(args[4])
};
if (args[1] == "Server") flags.AddRange(new[] { "-server", "-noclient" });
else flags.Add("-client");
return Run(windows ? "RunUAT.bat" : "RunUAT.sh", flags.ToArray());
