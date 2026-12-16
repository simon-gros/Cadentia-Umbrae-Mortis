# Development status · 2026-12-16

[Version](../version.json) · [Workflow and source revision](DEVELOPMENT.md)

**Next: [FND-03](ROADMAP.md#fnd-03--unify-development-commands--requires-f01)** — Rust CLI and package validation.

**[FND-02](ROADMAP.md#fnd-02--define-ownership-and-interfaces--requires-fnd-01) · documentation PASS.** Base fd0e46f. Reviewed [boundaries](ARCHITECTURE.md), [11 identity contracts](ONTOLOGY.md) and [lifecycle traces](NETWORK_ARCHITECTURE.md) for unique ownership, isolation, failed admission and cleanup. No implementation claim. Roll back by reverting the FND-02 commit.
Camera and controls, density, party and reward rules and hosting provider remain open.

**[FND-01](ROADMAP.md#fnd-01--establish-the-agent-workflow) · Linux documentation PASS.**
Base 60b94597d6b1fe10f85cf2286d42b9eee8c05138 on branch docs/fnd-01.
Scope: AGENTS.md, version.json, CHANGELOG.md, roadmap, workflow, status and
three decision records. Checked local Markdown and HTML destinations, heading
anchors, unique heading/table task IDs, version JSON and git diff --cached --check.
External URLs not qualified. Latest checked documentation commit: see
`git log -1 --format=%H --grep='^FND-01:'`. Roll back with git revert of that commit.

**[F01](ROADMAP.md#f01--establish-a-reproducible-build--requires-fnd-02) · Linux Development PASS.**
Base 71e0be5; tested 4128caf2d2153cd627cf0a06c315764463519907 in a fresh
detached worktree with an existing source engine (local engine changes present).
Project descriptor, Source, Config, Content placeholder, Tools and ignore rules.
[Commands and output locations](DEVELOPMENT.md#building-from-source-f01).
Editor, Client and Server succeeded; both executables verified. NullRHI editor
loaded Template_Default with 0 map errors and 0 warnings. Shipping Editor rejected
with exit 2. Evidence: Saved/Checks/{Editor,Client,Server}.log and Saved/Logs/Cadentia.log
in the validation tree. Discard editor-generated Android settings and input defaults;
never stage generated tokens. Rollback: revert F01 evidence then 4128caf.

Windows SDK and builds, rendered play, runtime spawns and multiplayer NOT RUN.
No package yet. Linux Git LFS missing; no project LFS objects required for this test.

FND-03 in progress from 9797646: Rust/, Tools/Build.cs, ignore rules and
workflow notes. Check clean builds and packaging, invalid prerequisites,
failed builds and stale or changed artifact rejection.
