# Development status · 2026-12-16

[Version](../version.json) · [Workflow and source revision](DEVELOPMENT.md)

**Next: [F03](ROADMAP.md#f03--establish-session-identity-and-recovery--requires-f02)** — connection, possession and rejoin. Include both join orders, abrupt loss and fresh rejoin, incompatible protocol and content checks, and last-player cleanup. Manual process control is sufficient until F05.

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

**[F02](ROADMAP.md#f02--separate-client-and-server-responsibilities--requires-fnd-03) · Linux Development PASS.**
Base 8b12f47, tested d6ee36284308ecd607caa03190e68b8eb11f1e2b.
[Launch instructions](DEVELOPMENT.md#local-launch-f02). Source, Config, Rust and docs.
Both packages verified. With DISPLAY and WAYLAND_DISPLAY unset, server local
127.0.0.1:18771 5 logged CADENTIA_READY for Template_Default and ss confirmed
loopback UDP. Capacity 6 and duplicate bind rejected. SIGTERM returned 143
after driver shutdown, CADENTIA_STOP, engine teardown and port release;
-ExecCmds=Quit on 18772 exited 0 after readiness and stop.
Client -RenderOffscreen -ResX=960 -ResY=540 -ExecCmds=Shot showed disconnected
address and Enter prompt. Separate -nullrhi -Endpoint=127.0.0.1:18771
-ExecCmds=JoinMap after shutdown logged CADENTIA_JOIN_FAILED at 20 seconds.
Validation tree: Saved/F02/{server,conflict,invalid,quit,client,retry}.log;
client package Cadentia/Saved/Screenshots/LinuxClient/ScreenShot00000.png.
Client WITH_SERVER_CODE=0, server UE_SERVER=1; strings -el found readiness only
in server and disconnected/failure markers only in client. Rust tests and Clippy passed.
Successful multiplayer, hosted networking and Windows NOT RUN. Revert F02
handoff then d6ee362 to roll back. Repackage for a new revision.

**README refresh · documentation only.** Base 02cbcad. Checked the story and design links, local previews at desktop and mobile widths, and the distinction between F02 tests and planned gameplay. No change to F03 or runtime behavior.

**Roadmap revision 4 · planning only.** Base 44e34af on `docs/roadmap-r4-44e34af`. Scope includes ROADMAP.md, DEVELOPMENT_STATUS.md and the root changelog. Check task identifiers, dependencies, links, preserved evidence and the final diff. [The Last Crossing](ROADMAP.md#the-last-crossing) ties the playtests together. UX01, PERF02 and STORY01 are planned. No new runtime results or hosting changes. Revert this documentation commit to restore revision 3.
