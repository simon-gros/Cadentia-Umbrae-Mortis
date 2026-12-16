# Development workflow

[Current state](DEVELOPMENT_STATUS.md) · [Task definitions](ROADMAP.md) · [Version source](../version.json)

## Baseline

Kickoff: simon-gros/Cadentia-Umbrae-Mortis at 60b94597d6b1fe10f85cf2286d42b9eee8c05138
for the [README](../README.md), [Game Data Sheet](GAME_DATA_SHEET.md),
[design book](Cadentia_Umbrae_Mortis.pdf) and roadmap revision 3.
Only design and presentation files existed. The book's two-to-four party premise
does not override the five-player admission limit. The Paladin's melee, shield
and healing roles fit the first encounter; campaign ferry mechanics come later.

## Local qualification

First prove a consistent test world with a headless server and two separate clients.
For v0.1.0 use packaged processes on one workstation and one OS, one human and
one automated Paladin using normal inputs. Record Linux and Windows independently;
separate passes do not establish cross-play. Ten concurrent maps with five players
each and AI active is an unverified target. Hosting ceiling: €100/month including
tax and ancillary services.

## Decisions

- [Who resolves actions?](Decisions/001-authority.md)
- [What isolates a map?](Decisions/002-instances.md)
- [Where can the server run?](Decisions/003-hosting.md)

## Handoff

Record task, revision and dirty state, files, platform, configuration, commands,
build IDs, artifact paths, first failure, rollback and next task. Use PASS, FAIL,
BLOCKED, INCONCLUSIVE or NOT RUN. Distinguish editor, packaged, simulated,
rendered and owner tests. For shared state, networking, packaging or lifecycle
changes rerun packaged multiplayer; correlate server and client observations
by instance and entity. Missing observations are INCONCLUSIVE, not a pass.
Retain the last working package. Reserve capacity runs for releases or capacity changes.

## Building from source (F01)

Run from the repository root with UE_ROOT pointing to the Unreal 5.9.0
Git checkout pinned in [engine-revision.txt](../Tools/engine-revision.txt).
The wrapper checks HEAD, not local engine edits. Use .NET SDK 11.0.101.
Linux x86_64 uses Unreal's v26_clang-20.1.8-rockylinux8 SDK, not system Clang.
Rust and Cargo 1.100.1 are available for later tools. Git LFS is needed for
project assets; this bootstrap uses only engine content.

```sh
dotnet run --file Tools/Build.cs -- Linux Editor Development
dotnet run --file Tools/Build.cs -- Linux Client Development
dotnet run --file Tools/Build.cs -- Linux Server Development
"$UE_ROOT/Engine/Binaries/Linux/UnrealEditor" "$PWD/Cadentia.uproject" /Engine/Maps/Templates/Template_Default -unattended -nullrhi -nosound -NoSplash -ExecCmds="QUIT_EDITOR"
```

Look for Binaries/Linux/CadentiaClient and Binaries/Linux/CadentiaServer.
The editor and server use the engine test floor; server GameMode adds two
runtime starts. Client startup uses Entry instead of joining automatically.
On Windows use Win64 instead of Linux for builds; Windows SDK and toolset
remain unverified. Shipping Editor is invalid and should return 2.

## Cadentia CLI

From the repository root with UE_ROOT set as above:

```sh
cargo build --locked --manifest-path Rust/Cargo.toml
c=Rust/target/debug/cadentia
$c doctor
$c status
$c build client
$c build server
$c package client
$c package server
$c verify client
$c verify server
```

Doctor checks tool availability, .NET major version and the engine pin.
Install Git LFS before importing assets. For a Linux source build missing UnrealPak:
`bash "$UE_ROOT/Engine/Build/BatchFiles/Linux/Build.sh" UnrealPak Linux Development`.
Build and package use host Development targets via Tools/Build.cs. Package also
builds the editor, then cooks, stages and archives with RunUAT. Keep the checkout
clean. A failed archive is not reused: move that target directory aside before retrying.

Verify both targets at the same clean Git HEAD before testing. Each archive lives
in Saved/Packages/<revision>/<target>/ with stamp.json. Verification recomputes
SHA-256 for the game executable and cooked Paks directory and compares the build
identity. A commit, even docs-only, requires fresh archives. This checks freshness,
not authenticity; use trusted local archives and an unmodified pinned engine.

## Local launch (F02)

With matching verified archives, run `Rust/target/debug/cadentia server` in
one terminal and `Rust/target/debug/cadentia client` in each of two others.
The launcher starts separate processes, never a listen server. Default profile:
local 127.0.0.1:7777 5. Clients start disconnected on Entry. Press Enter to
join or retry after failure. The server loads Template_Default and reports
CADENTIA_READY after StartPlay with its bound address. Stop the Linux server
with SIGTERM and check CADENTIA_STOP before reusing the endpoint.

Override either command with three positional arguments: profile, IPv4:port
and capacity (1–5). For example: `cadentia server local 127.0.0.1:18771 3`.
Use the same address for clients. Capacity is enforced only by the server.
Local requires loopback. Hosted requires an explicit unicast address and reduces
LogNet to warnings. Bind the server to its own interface; clients use the
reachable endpoint. Use private test networks only: no authentication yet.

## Session recovery (F03)

Use the F02 launcher. Each successful admission gets a new connection number,
owner-only session ID, public player ID and pawn. Rejoining restores only the
current replicated encounter and roster, not the departed pawn, account or
inventory. Names are labels. Session IDs are correlation values, not credentials.
The encounter ID scopes this single-encounter test instance. No retirement yet.

Both roles compile version.json, protocol 1 and SHA-256 of the trimmed UTF-8
Config/Gameplay.manifest. Maintain that declaration when shared gameplay changes;
it does not scan assets or authenticate clients. Bump protocol for incompatible
wire changes. Package freshness still requires matching Git HEAD independently.

For Linux Development tests, launch the verified server with
`cadentia server local 127.0.0.1:18803 2`. Run each packaged CadentiaClient
with a separate -UserDir and stdout log, using
`-nullrhi -unattended -nosound -NoSplash -stdout -FullStdOutLogOutput -TraceRoster -Endpoint=127.0.0.1:18803 -ExecCmds=JoinMap`.
Add -BadProtocol or -BadContent separately for rejection fixtures. Compare CAD_VIEW
sorted player:pawn pairs and owner IDs against CAD_JOIN. SIGKILL B and wait for
CAD_LEAVE before restarting; use SIGTERM for normal exits. Bound each observation
to 150 checks at 200 ms. Run both orders; check actual login names, not -name
(the platform may override it). Keep separate logs and both package stamps.
