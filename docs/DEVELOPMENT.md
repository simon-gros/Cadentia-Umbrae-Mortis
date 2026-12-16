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
