# Development status · 2026-12-16

[Version](../version.json) · [Workflow and source revision](DEVELOPMENT.md)

**In progress: [F01](ROADMAP.md#f01--establish-a-reproducible-build--requires-fnd-02)** — Linux build and editor validation.

**[FND-02](ROADMAP.md#fnd-02--define-ownership-and-interfaces--requires-fnd-01) · documentation PASS.** Base fd0e46f. Reviewed [boundaries](ARCHITECTURE.md), [11 identity contracts](ONTOLOGY.md) and [lifecycle traces](NETWORK_ARCHITECTURE.md) for unique ownership, isolation, failed admission and cleanup. No implementation claim. Roll back by reverting the FND-02 commit.
Camera and controls, density, party and reward rules and hosting provider remain open.

**[FND-01](ROADMAP.md#fnd-01--establish-the-agent-workflow) · Linux documentation PASS.**
Base 60b94597d6b1fe10f85cf2286d42b9eee8c05138 on branch docs/fnd-01.
Scope: AGENTS.md, version.json, CHANGELOG.md, roadmap, workflow, status and
three decision records. Checked local Markdown and HTML destinations, heading
anchors, unique heading/table task IDs, version JSON and git diff --cached --check.
External URLs not qualified. Latest checked documentation commit: see
`git log -1 --format=%H --grep='^FND-01:'`. Roll back with git revert of that commit.

No tested game commit, build ID or package. Linux and Windows runtime: NOT RUN.
Linux git lfs version failed (extension absent); resolve before binary asset work.
Windows prerequisites NOT RUN.

F01 base 71e0be5: own project descriptor, Source, Config, Content, Tools,
ignore rules and build notes. Require clean Client/Server builds and editor map load.
