# Development status · 2026-12-16

[Version](../version.json) · [Workflow and source revision](DEVELOPMENT.md)

**Next: [FND-02](ROADMAP.md#fnd-02--define-ownership-and-interfaces--requires-fnd-01)** — unblocked.
Own docs/ARCHITECTURE.md, docs/ONTOLOGY.md and docs/NETWORK_ARCHITECTURE.md.
Trace authority, isolation and cleanup before adding runtime code.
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
