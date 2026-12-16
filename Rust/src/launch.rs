use super::*;
use std::net::{Ipv4Addr, SocketAddrV4, UdpSocket};

struct Profile {
    endpoint: SocketAddrV4,
    capacity: u8,
    hosted: bool,
}

fn profile(args: &[String]) -> Result<Profile> {
    let (hosted, address, capacity) = match args {
        [] => (false, "127.0.0.1:7777", "5"),
        [mode, addr, limit] if mode == "local" || mode == "hosted" => {
            (mode == "hosted", addr.as_str(), limit.as_str())
        }
        _ => return Err("expected [local|hosted IPv4:port capacity]".into()),
    };
    let endpoint: SocketAddrV4 = address.parse().map_err(|_| "expected IPv4:port")?;
    let capacity: u8 = capacity.parse().map_err(|_| "expected capacity 1..5")?;
    if !(1..=5).contains(&capacity) || endpoint.port() == 0 {
        return Err("expected capacity 1..5 and a nonzero UDP port".into());
    }
    let ip = *endpoint.ip();
    if (!hosted && !ip.is_loopback())
        || ip == Ipv4Addr::UNSPECIFIED
        || ip.is_multicast()
        || ip.is_broadcast()
    {
        return Err("local requires loopback; hosted requires an explicit unicast address".into());
    }
    Ok(Profile {
        endpoint,
        capacity,
        hosted,
    })
}

pub fn launch(server: bool, args: &[String]) -> Result<()> {
    let p = profile(args)?;
    let target = if server { "Server" } else { "Client" };
    let state = source()?;
    let dir = Path::new("Saved/Packages")
        .join(state["revision"].as_str().unwrap())
        .join(target);
    let stamp: Value = serde_json::from_slice(
        &fs::read(dir.join("stamp.json"))
            .map_err(|_| format!("package {target} for this revision first"))?,
    )?;
    verify(&dir, target, state)?;
    let mut cmd = Command::new(
        dir.join(
            stamp["executable"]["path"]
                .as_str()
                .ok_or("missing executable")?,
        )
        .canonicalize()?,
    );
    cmd.args(["-stdout", "-FullStdOutLogOutput", "-NoSplash"]);
    if p.hosted {
        cmd.arg("-LogCmds=LogNet Warning");
    }
    if server {
        drop(
            UdpSocket::bind(p.endpoint)
                .map_err(|e| format!("cannot bind UDP {}: {e}", p.endpoint))?,
        );
        cmd.args([
            "/Engine/Maps/Templates/Template_Default",
            "-unattended",
            "-nosound",
        ])
        .arg(format!("-MULTIHOME={}", p.endpoint.ip()))
        .arg(format!("-port={}", p.endpoint.port()))
        .arg(format!("-Capacity={}", p.capacity));
    } else {
        cmd.arg(format!("-Endpoint={}", p.endpoint));
    }
    #[cfg(unix)]
    {
        use std::os::unix::process::CommandExt;
        Err(cmd.exec().into())
    }
    #[cfg(not(unix))]
    {
        if cmd.status()?.success() {
            Ok(())
        } else {
            Err("game process failed".into())
        }
    }
}

#[test]
fn validate_profiles() {
    assert_eq!(profile(&[]).unwrap().endpoint.to_string(), "127.0.0.1:7777");
    for (mode, addr, cap, ok) in [
        ("local", "192.0.2.1:7777", "5", false),
        ("hosted", "192.0.2.1:7777", "5", true),
        ("local", "127.0.0.1:0", "1", false),
        ("local", "127.0.0.1:7777", "6", false),
    ] {
        assert_eq!(profile(&[mode.into(), addr.into(), cap.into()]).is_ok(), ok);
    }
}
