using System.Diagnostics;

if (args.Length != 3 || args[0] is not ("Linux" or "Win64") ||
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

var script = Path.Combine(Path.GetFullPath(root), "Engine", "Build", "BatchFiles",
    windows ? "Build.bat" : "Linux/Build.sh");
var build = new ProcessStartInfo(windows ? "cmd.exe" : "/bin/bash");
if (windows) build.ArgumentList.Add("/c");
foreach (var value in new[] {script, "Cadentia" + args[1], args[0], args[2], "-Project=" + project, "-WaitMutex"})
    build.ArgumentList.Add(value);
using var process = Process.Start(build)!;
process.WaitForExit();
return process.ExitCode;
