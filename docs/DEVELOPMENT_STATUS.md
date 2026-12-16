# Development status · 2026-12-16

[Version](../version.json) · [Workflow and source revision](DEVELOPMENT.md)

**Next: [F02](ROADMAP.md#f02--separate-client-and-server-responsibilities--requires-fnd-03)** — startup, admission and connection handling.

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

**[FND-03](ROADMAP.md#fnd-03--unify-development-commands--requires-f01) · Linux Development PASS.**
Base 9797646. Tested a57f315eb0b2a948e0b1b933f45987acfe9c195d in a clean
validation worktree with existing engine and incremental build caches.
[CLI commands](DEVELOPMENT.md#cadentia-cli) built, cooked, archived and verified
Client and Server. See Saved/Checks/{build,package,verify}-{client,server}.log
and Saved/Packages/<tested SHA>/{Client,Server}/stamp.json in that worktree.
193ff77 correctly rejected the first client archive after Android configuration
and file-order logs changed Git status. Disabled AndroidFileServer for this desktop
baseline and ignored only generated file-order logs. Both targets passed on retry.
Rust tests and Clippy passed. Simulated driver exit 42 produced CLI exit 1.
Doctor flagged missing Git LFS; built missing UnrealPak from pinned source.
Windows and packaged gameplay NOT RUN. Repackage for any newer revision,
including this handoff. Roll back by reverting FND-03 commits newest first.

F02 base 8b12f47: Source, Config, Rust launcher and guides. Require headless
readiness, graceful exit, invalid/occupied port rejection, rendered disconnected
client and unreachable endpoint recovery; inspect target dependencies.
