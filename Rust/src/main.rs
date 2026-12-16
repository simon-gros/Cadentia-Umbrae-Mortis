mod launch;
use serde_json::{Value, json};
use sha2::{Digest, Sha256};
use std::{
    env, fs, io,
    path::{Path, PathBuf},
    process::Command,
};

type Result<T> = std::result::Result<T, Box<dyn std::error::Error>>;
const PLATFORM: &str = if cfg!(windows) { "Win64" } else { "Linux" };

fn output(tool: &str, args: &[&str], dir: &Path) -> Result<String> {
    let out = Command::new(tool).args(args).current_dir(dir).output()?;
    if !out.status.success() {
        return Err(format!("{tool} failed: {}", String::from_utf8_lossy(&out.stderr)).into());
    }
    Ok(String::from_utf8(out.stdout)?.trim().to_owned())
}

fn source() -> Result<Value> {
    let here = Path::new(".");
    let root =
        PathBuf::from(env::var("UE_ROOT").map_err(|_| "set UE_ROOT to the engine checkout")?);
    let engine = output("git", &["rev-parse", "HEAD"], &root)?;
    if engine != fs::read_to_string("Tools/engine-revision.txt")?.trim() {
        return Err("engine revision mismatch".into());
    }
    Ok(json!({
        "revision":output("git",&["rev-parse","HEAD"],here)?,
        "dirty":!output("git",&["status","--porcelain","--untracked-files=all"],here)?.is_empty(),
        "engine":engine,"platform":PLATFORM,"configuration":"Development"
    }))
}

fn doctor() -> Result<()> {
    let mut missing = false;
    for (name, args) in [
        ("dotnet", &["--version"][..]),
        ("cargo", &["--version"]),
        ("rustc", &["--version"]),
        ("git", &["--version"]),
        ("git", &["lfs", "version"]),
    ] {
        match output(name, args, Path::new(".")) {
            Ok(v) if name != "dotnet" || v.starts_with("11.") => println!("{v}"),
            _ => {
                eprintln!("missing or incompatible: {name} {}", args.join(" "));
                missing = true
            }
        }
    }
    let state = source()?;
    println!("{state}");
    let engine = PathBuf::from(env::var("UE_ROOT")?).join("Engine");
    for tool in ["UnrealEditor-Cmd", "ShaderCompileWorker", "UnrealPak"] {
        let file = engine
            .join("Binaries")
            .join(PLATFORM)
            .join(format!("{tool}{}", env::consts::EXE_SUFFIX));
        if !file.is_file() {
            eprintln!("missing {}", file.display());
            missing = true
        }
    }
    if missing {
        return Err("prerequisites incomplete".into());
    }
    Ok(())
}

fn hash(path: &Path) -> Result<String> {
    let mut h = Sha256::new();
    io::copy(&mut fs::File::open(path)?, &mut h)?;
    Ok(format!("{:x}", h.finalize()))
}

fn visit(dir: &Path, files: &mut Vec<PathBuf>) -> Result<()> {
    for entry in fs::read_dir(dir)? {
        let e = entry?;
        if e.file_type()?.is_dir() {
            visit(&e.path(), files)?
        } else if e.file_type()?.is_file() {
            files.push(e.path())
        }
    }
    Ok(())
}

fn manifest(dir: &Path, target: &str, mut state: Value) -> Result<Value> {
    let mut files = vec![];
    visit(dir, &mut files)?;
    let exe = format!("Cadentia{target}{}", env::consts::EXE_SUFFIX);
    let mut binary = None;
    let mut cooked = serde_json::Map::new();
    for file in files {
        let relative = file
            .strip_prefix(dir)?
            .to_str()
            .ok_or("invalid path")?
            .replace('\\', "/");
        if relative.ends_with(&format!("Cadentia/Binaries/{PLATFORM}/{exe}")) {
            if binary.is_some() {
                return Err("ambiguous game executable".into());
            }
            binary = Some(json!({"path":relative,"sha256":hash(&file)?}));
        } else if relative.contains("/Content/Paks/") {
            cooked.insert(relative, Value::String(hash(&file)?));
        }
    }
    if !cooked.keys().any(|k| k.ends_with(".pak")) {
        return Err("missing cooked pak".into());
    }
    state["target"] = json!(target);
    state["executable"] = binary.ok_or("missing game executable")?;
    state["cooked"] = Value::Object(cooked);
    Ok(state)
}

fn verify(dir: &Path, target: &str, state: Value) -> Result<()> {
    let saved: Value = serde_json::from_slice(&fs::read(dir.join("stamp.json"))?)?;
    if state["dirty"] != false || saved != manifest(dir, target, state)? {
        return Err("dirty, stale, incompatible or modified package".into());
    }
    println!("verified {}", dir.display());
    Ok(())
}

fn run() -> Result<()> {
    if !Path::new("Cadentia.uproject").is_file() {
        return Err("run from project root".into());
    }
    let args: Vec<_> = env::args().skip(1).collect();
    let (action, name) = match args.as_slice() {
        [a, rest @ ..] if a == "server" || a == "client" => {
            return launch::launch(a == "server", rest);
        }
        [a] if a == "doctor" => return doctor(),
        [a] if a == "status" => {
            println!("{}", source()?);
            return Ok(());
        }
        [a, n] if matches!(a.as_str(), "build" | "package" | "verify") => (a, n),
        _ => {
            return Err(
                "usage: cadentia doctor | status | client | server | (build|package|verify) (client|server)".into(),
            );
        }
    };
    let target = match name.as_str() {
        "client" => "Client",
        "server" => "Server",
        _ => return Err("unknown target".into()),
    };
    let state = source()?;
    let dir = Path::new("Saved/Packages")
        .join(state["revision"].as_str().unwrap())
        .join(target);
    if action == "verify" {
        return verify(&dir, target, state);
    }
    let mut cmd = Command::new("dotnet");
    cmd.args([
        "run",
        "--file",
        "Tools/Build.cs",
        "--",
        PLATFORM,
        target,
        "Development",
    ]);
    if action == "package" {
        if state["dirty"] != false {
            return Err("commit changes before packaging".into());
        }
        fs::create_dir_all(dir.parent().unwrap())?;
        fs::create_dir(&dir).map_err(|e| format!("{}: {e}; use a fresh archive", dir.display()))?;
        cmd.arg("package").arg(&dir);
    }
    let status = cmd.status()?;
    if !status.success() {
        return Err(format!("build driver failed: {status}").into());
    }
    if action == "package" {
        let stamp = manifest(&dir, target, state.clone())?;
        if source()? != state {
            return Err("source changed during packaging".into());
        }
        fs::write(dir.join("stamp.json"), serde_json::to_vec_pretty(&stamp)?)?;
        verify(&dir, target, state)?;
    }
    Ok(())
}

fn main() {
    if let Err(e) = run() {
        eprintln!("cadentia: {e}");
        std::process::exit(1)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn qualification_checks_inputs_and_artifacts() -> Result<()> {
        let dir = env::temp_dir().join(format!("cadentia-{}", std::process::id()));
        fs::create_dir(&dir)?;
        let platform = dir.join("LinuxClient/Cadentia");
        let game = platform
            .join("Binaries")
            .join(PLATFORM)
            .join(format!("CadentiaClient{}", env::consts::EXE_SUFFIX));
        let pak = platform.join("Content/Paks/test.pak");
        fs::create_dir_all(game.parent().unwrap())?;
        fs::create_dir_all(pak.parent().unwrap())?;
        let state = json!({"dirty":false,"engine":"abc","revision":"123","configuration":"Development","platform":PLATFORM});
        fs::write(&game, b"client")?;
        assert!(manifest(&dir, "Client", state.clone()).is_err());
        fs::write(&pak, b"content")?;
        let stamp = manifest(&dir, "Client", state.clone())?;
        fs::write(dir.join("stamp.json"), serde_json::to_vec(&stamp)?)?;
        verify(&dir, "Client", state.clone())?;
        assert!(verify(&dir, "Server", state.clone()).is_err());
        for key in ["revision", "engine", "configuration", "platform", "dirty"] {
            let mut other = state.clone();
            other[key] = json!("changed");
            assert!(verify(&dir, "Client", other).is_err());
        }
        fs::write(&game, b"changed")?;
        assert!(verify(&dir, "Client", state.clone()).is_err());
        fs::write(&game, b"client")?;
        fs::write(&pak, b"changed")?;
        assert!(verify(&dir, "Client", state).is_err());
        fs::remove_dir_all(dir)?;
        Ok(())
    }
}
