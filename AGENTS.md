# Cadentia contributor instructions

Read [status](docs/DEVELOPMENT_STATUS.md), [version](version.json), [README](README.md),
[design data](docs/GAME_DATA_SHEET.md) and [workflow](docs/DEVELOPMENT.md) before editing.
Use only the [roadmap](docs/ROADMAP.md) for task definitions and completion.
Start the earliest unblocked task on a small branch. Record base SHA, owned paths,
scope and exit checks before changes. Preserve unrelated work and reconcile design
changes before touching interfaces. Coordinate shared rules and types; one writer per binary asset.

Keep gameplay authority in Unreal C++, build orchestration in C# and standalone
tools in Rust. No Python dependency in builds, CI or deployments. Use Git LFS for
new binary assets. Never commit secrets, machine paths or generated products.
Do not provision hosting as part of local development.

Test both success and failure. Update status and [history](CHANGELOG.md);
mark complete only with evidence for the roadmap exit condition.

After each completed roadmap task, sync with origin/main, merge into main,
push and verify the remote SHA. Never force-push or merge failing work.
