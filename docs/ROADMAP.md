# Cadentia Umbrae Mortis
## Master development roadmap for coding agents
16 December 2026 · Revision 4 · [Current assignment and evidence](DEVELOPMENT_STATUS.md) · [Workflow](DEVELOPMENT.md)

[Foundations](#0-development-foundations) · [Build and multiplayer](#1-foundation) · [Encounter](#2-first-playable-encounter) · [Capacity](#3-multiplayer-capacity-and-hosting) · [Persistence](#4-persistent-play-and-release) · [Agent rules](#5-how-coding-agents-should-work)


**First playable milestone · v0.1.0.** On one workstation, launch a headless server and two packaged clients on the same OS. One tester controls a Paladin while automation drives the other through normal client inputs. Enter the starting map, fight the Scavenger, Swordsman and Bowyer, heal an ally, recover from defeat and complete a shared encounter. A local pass is sufficient for this milestone.

**Capacity target.** Enforce five players per map. Aim for ten simultaneous map instances and 50 connected players with enemy AI active. Verify the target under load before advertising it. Keep total hosting expenditure within **€100 per month** including taxes and ancillary services. No cloud purchase is required to begin.

**First engineering goal.** Prove that a headless server and two separate client processes can maintain a consistent world on a test level. Do this before the art pipeline, character progression or cloud provisioning becomes a dependency.

**Revision 4.** Follow the [current assignment](DEVELOPMENT_STATUS.md). Extend [The Last Crossing](#the-last-crossing) as each system lands. UX01, PERF02 and STORY01 are separate assignments outside the v0.1.0 acceptance criteria. [Research notes](#6-engineering-references) explain the changes.

### Project baseline

Follow the [repository README](https://github.com/simon-gros/Cadentia-Umbrae-Mortis/blob/main/README.md) and [Game Data Sheet](https://github.com/simon-gros/Cadentia-Umbrae-Mortis/blob/main/docs/GAME_DATA_SHEET.md). Record the exact source revisions used at kickoff. Reconcile later changes before modifying interfaces.

| Area | Responsibility |
|---|---|
| Unreal Engine 5.9.0 source build, C++ in Source/ | Client presentation, shared gameplay types, dedicated server simulation, Unreal networking and automation tests |
| C# and .NET 11 | Unreal target and module rules, build orchestration, cooking, packaging and CI entry points in Tools/ |
| Rust and Cargo in Rust/ | Standalone utilities, asset checks, process supervision, multiplayer test orchestration and log analysis. Prefer Rust for work that might otherwise become a Python script. |
| Python | Optional local work only when necessary. Document the reason and a removal path. No project dependency in CI, builds, shipped clients, servers or deployment. |
| Content/ and Config/ | Git LFS for binary assets. Version gameplay definitions, map selection and safe configuration defaults. Exclude credentials, local paths and generated output. |

Start with Linux and Windows desktop clients and local dedicated hosting on both. Use the same Linux server package for local hosting, EC2 and other Linux providers. Keep input actions, UI scaling and quality settings independent of desktop hardware for later Android and iOS, including iPhone.

## 0. Development foundations

### Lessons carried forward

| Predecessor | Change in Cadentia |
|---|---|
| [POLITIKA multiplayer acceptance](https://github.com/simon-gros/politika/blob/main/Docs/RTS_MULTIPLAYER_FOUNDATION_ACCEPTANCE.md) and [agent rules](https://github.com/simon-gros/politika/blob/main/AGENTS.md) | Give each task a stable ID. Record exactly which configurations passed. Start the interface during network development so testers can see ownership and state changes. |
| [Marburgum diagnostics](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/PLAYTESTS_DIAGNOSTICS_DEBUGGING_ROADMAP.md) and [validation policy](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/DEVELOPMENT_VALIDATION_POLICY.md) | Verify terrain before populating it. Test gameplay through observed state changes. Reserve expensive full-world runs for milestones. |
| [Marburgum II build checks](https://github.com/simon-gros/MarburgumII/blob/main/Docs/PLAYTEST_FRESHNESS.md) and [multiplayer findings](https://github.com/simon-gros/MarburgumII/blob/main/Docs/P0_PACKAGED_EVIDENCE_2026-11-20.md) | Stamp packaged builds, reject stale inputs and test the last player leaving an instance. Repeat a failed scenario on the corrected build. |

### FND-01 · Establish the agent workflow

- [x] Inspect existing instructions, project files and design documents. Reconcile this roadmap with the checkout. Preserve existing instructions and the Game Data Sheet.
- [x] Establish root `AGENTS.md`, `version.json` and `CHANGELOG.md`. Under `docs/`, maintain `ROADMAP.md`, `DEVELOPMENT_STATUS.md` and `DEVELOPMENT.md`. Use a single authoritative task list. Status entries link to it and record blockers, latest tested commit and next task.
- [x] For each architectural decision in `docs/Decisions/`, record context, options, chosen approach, consequences and a trigger for reconsideration. Start with server authority, one process per active map and provider-independent hosting.

**Pass when** a new agent can identify the current version, first unblocked task, allowed scope and evidence needed without reading chat history. Check links and duplicate task IDs. Keep this assignment documentation-only.

### FND-02 · Define ownership and interfaces — requires FND-01

- [x] In `docs/ARCHITECTURE.md`, `ONTOLOGY.md` and `NETWORK_ARCHITECTURE.md`, define account, character, connection, party, map template, running instance, encounter, entity, ability, item and effect. Specify ID lifetime, owner, replicated fields, persistence and cleanup.
- [x] Trace join, action, disconnect and last-player exit. The Rust manager allocates a process and endpoint. The Unreal server owns simulation, admission limits and replicated results. Rust services own durable writes to PostgreSQL when introduced. Clients submit requests and display outcomes. Keep credentials and database access off clients.
- [x] Plan C++ boundaries for core types, client, server, gameplay, AI, UI and tests under `Source/`. Add modules when needed. Use UMG and Blueprints for presentation, animation and configuration. Keep authoritative rules in C++.
- [x] Assign each guide to its first implementation task. F05 owns `TESTING.md`, UI01 owns `UI_HUD_ARCHITECTURE.md`, A01 owns `ASSET_PIPELINE.md`, PERF01 owns `PERFORMANCE_BUDGET.md` and H01 owns `DEPLOYMENT.md`.

**Pass when** the documents identify exactly one authority for each state transition and explain how two copies of the same map stay isolated. Record unresolved product decisions explicitly.

## 1. Foundation

Complete tasks in dependency order. Each task ends with observable evidence. A task may span several small changes. Preserve a runnable baseline after each change.

### F01 · Establish a reproducible build — requires FND-02

- [x] Inspect the actual checkout, existing targets, project files, LFS objects and repository instructions. Record missing prerequisites separately for Linux and Windows. Preserve existing work.
- [x] Pin the Unreal source revision and record the bundled compiler, .NET SDK, Rust toolchain and platform SDKs. Provide a single documented C# build entry point with platform, target and configuration arguments.
- [x] Create or verify the Unreal project and separate Editor, Client and Server targets together. Start with a minimal test level, two spawn points and distinct client and server defaults. Exclude build products and local settings from Git.

**Pass when** a clean checkout produces Client and Server artifacts on the active desktop OS and opens the test level in the editor. Record exact commands and artifact paths. Track the other OS separately as NOT RUN until the machine is booted into it. This does not block development on the active OS.

### FND-03 · Unify development commands — requires F01
**Linux Development: PASS.** [Validation evidence](DEVELOPMENT_STATUS.md).

Create a Rust CLI in `Rust/` called `cadentia`. Implement `doctor`, `status`, `build client`, `build server` and `package` first. Delegate Unreal builds to the C# entry point. Add `server` and `client` with F02, `playtest --clients 2`, `test` and `diagnose` with F05, five-client tests with MP01 and `benchmark` with PERF01. These are planned interfaces.

**Pass when** a clean checkout can identify missing prerequisites, build and package both targets, and report a failed build with a nonzero exit code. Stamp each package with revision, dirty state, engine revision, target, configuration, executable hash and cooked content manifest. Reject stale or incompatible packages before qualification.

### F02 · Separate client and server responsibilities — requires FND-03

- [x] Define shared IDs, replicated structures and versioned gameplay definitions. Keep shared code free of UI dependencies. Compile server-only logic out of client targets and exclude presentation modules from dedicated servers.
- [x] Put admission, spawning and encounter rules in server GameMode. Use GameState for shared encounter state and PlayerState for public player state. Use the owning PlayerController for player requests and private feedback. Keep camera, input, audio and HUD local.
- [x] Provide local and hosted configuration profiles for endpoint, port, map, capacity and logging. Default local tests to loopback. A local host starts a separate server process. Both clients use the same connection path.
- [x] Implement startup, readiness after map load, graceful stop and actionable errors for invalid settings or an occupied port.

**Pass when** a packaged server boots without a display or editor, reports readiness and exits cleanly. A packaged client starts disconnected, shows a join screen and handles an unreachable endpoint. Check target dependencies in the build output.

### F03 · Establish session identity and recovery — requires F02

- [x] Implement direct connection, build and content compatibility checks, server-assigned session and player IDs, possession, disconnect cleanup and rejoin. Separate session identity from any future permanent account ID.
- [x] Specify what a reconnect restores. For the prototype, release the old pawn on disconnect and issue a fresh spawn on readmission. A display name alone never grants access to prior state.
- [x] Replicate current world state for late arrivals. Keep transient effects separate so joining clients do not replay old events. Add structured logs with build, session, player and event IDs. Exclude secrets.

**Pass when** two packaged clients receive distinct pawns, one leaves and rejoins without a duplicate, and an incompatible client receives a clear rejection before spawning. The other player stays connected throughout.

**Compatibility.** Record the public version, network protocol and gameplay content identity separately. Compare the shared gameplay manifest across roles, since client and server binaries have different hashes. Introduce a separate save schema version with R01. A documentation edit alone does not break compatibility.

- [x] **Join in both orders.** Launch one packaged dedicated server and two separate clients on loopback. Run A then B, then B then A. On the server record the instance, connection, player and pawn IDs. Both clients must observe the same two players. Each controls exactly its own pawn.
- [x] **Lose a client abruptly.** Terminate B without a normal logout. During the configured disconnect timeout, A continues playing. After cleanup the server has one occupied seat and no pawn belonging to the departed connection. Rejoin using the same display name. B receives a fresh pawn and connection. Exactly two seats are occupied again. No action from the old connection can affect the new pawn.
- [x] **Refuse an incompatible join.** Use a controlled test build or fixture with a mismatched protocol, then a mismatched gameplay content manifest. Reject each before creating a pawn. Log the reason and show a useful message. A valid connection can still take the seat. Repeat with the original compatible pair.
- [x] **Release the last player.** Disconnect everyone. Verify zero connected players and zero player-owned pawns. A new join starts cleanly. Leave automatic process retirement for INST01.

**Minimum evidence.** One server log, two separate client logs, package identities, the connection timeline and a verdict for each assertion. Include a bounded timeout for every wait and the observed cleanup duration. Label a missing observation INCONCLUSIVE. F03 may use manual process control until F05 automates it.

### UI01 · Make the multiplayer state visible — requires F03

Build a main menu, endpoint selection, Paladin selection, graphics and audio settings, and a scalable HUD. Show the local player, party, connection state and actionable join errors. Use a proposed isometric camera with configurable zoom. Add health, abilities and cooldowns as P01–P02 supply real data.

**Pass when** one tester can identify each window, join, disconnect, change settings and relaunch with preferences intact. Inspect two window sizes and retain screenshots. No presentation module should load on the server.

### F04 · Prove authoritative movement and interactions — requires F03

- [ ] Bind movement and interaction to abstract input actions. Use Unreal character movement prediction and reconciliation. The server validates movement, collision and ownership. Clients interpolate remote motion.
- [ ] Add one shared test object with a single activation. Clients request interaction by ID. The server checks ownership, range, current state and request frequency, then replicates the result.
- [ ] Test simultaneous requests, repeated input, an out-of-range player and late arrival. Log accepted transitions and rejection reasons. Avoid per-frame reliable messages.

**Pass when** both players see each other move, blocked terrain holds, exactly one activation occurs and a late joiner sees the final state. A client cannot move another pawn or assign a result.

### F05 · Automate the multiplayer baseline — requires F04

- [ ] Build a Rust runner that launches one packaged server and two clients, waits for readiness, drives Unreal test scenarios, collects per-process logs and exits nonzero on failure or timeout. Clean up child processes on every exit.
- [ ] Run normal conditions and a proposed degraded profile of 120 ms round-trip latency and 1% packet loss. Record measured conditions, corrections, disconnects, server frame time, memory and bandwidth per player.
- [ ] Run all three processes on one machine. Use a common map instance ID, distinct player and connection IDs, separate client profiles, logs and window positions. Run Linux server + two Linux clients in one session and Windows server + two Windows clients in another when available. If GPU resources are limited, reduce window resolution and cap frame rates. Keep editor tests for fast iteration and packaged tests for release evidence.

**Diagnostic profiles.** For diagnosis, run reordering, duplication and a temporary interruption **separately**. First impair B alone, then reverse roles. Verify effective conditions in each run. Record whether delay is configured per direction or end to end. Avoid accidentally applying the same delay twice.

Use a separate test for repeated application requests. Duplicated network packets can be discarded before gameplay observes them. Where a symptom occurs, retain action ID, server tick, state revision and both client observations. Never subtract timestamps from different machines without a shared reference.

**Foundation gate.** Require three consecutive clean runs for each baseline profile (normal and 120 ms round-trip with 1% loss) on the active OS, with no crashes, duplicate actors, lost ownership or persistent state disagreement. Save the build IDs and machine-readable results. These are proposed initial thresholds. Measure performance before claiming capacity.

## 2. First playable encounter

Asset preparation can proceed alongside F01–F05. Integrate into the shared playable build after the foundation gate. The five supplied assets are the starting inventory. Inspect their source formats before estimating import work.

| ID | Asset | Integration and acceptance |
|---|---|---|
| A01 | Playing map | Select one connected route with safe spawns, a meeting point and encounter space. Verify scale, collision, boundaries, navigation and server cooking. Walk the route from both spawns. |
| A02 | Paladin | Verify skeleton, movement, action timing, shield and holy symbol attachments. Confirm distinct player ownership, readable ally identification and correct remote animation. |
| A03 | Goblin Scavenger | Unarmed. Approach, pursue, perform a close attack and return home if the target escapes. Verify it works without an equipped item. |
| A04 | Goblin Swordsman | Use a readable melee wind-up and recovery. Verify leaving reach before resolution prevents damage. |
| A05 | Goblin Bowyer | Use ranged behaviour with line-of-sight checks and repositioning. Verify cover blocks the attack and clients agree on the result. |

For each asset, record source, usage rights, checksum, import settings, Unreal path, dependencies and readiness. Distinguish references, meshes, rigs, animations and playable content. If only imagery is available, track conversion and cleanup explicitly. Use labelled proxies to unblock tests. Keep the final asset check open until the real content passes.

**Asset workflow.** Register the source and verify rights. Where required, generate meshes with TRELLIS.2, repair geometry, normalize pivots and scale against a reference character, inspect materials, add collision and LODs, then rig and animate moving characters. Verify both packaged visuals and server collision. Store originals separately from cooked assets. For A01, record spawn-to-encounter paths, blocked areas, fall-through checks and a navigation overlay before adding live enemies.

### AI01 · Validate one enemy on the route — requires F05 and A01

Start with a Scavenger proxy. Verify detection, pursuit around cover, loss of target, return home and recovery when the target disconnects. Log state transitions and path failures. Tune active and distant AI separately. Confirm dormant enemies wake when a player approaches.

### P01 · Shared combat model — requires F05

Implement C++ health, life state, teams, ability requests, cooldowns and server-owned effects. Use data definitions for class, enemy, ability and equipment IDs. Validate the requesting owner, target, life state, range, timing and costs before applying an effect. Replicate outcomes and drive local presentation from them.

**Pass when** two simultaneous actions cannot cause a second death, a repeated request cannot duplicate an effect and a late joiner sees current health. Test these rules without requiring finished animation.

### P02 · Paladin and HUD — requires UI01, P01, A01 and A02

Build movement, a melee action, shield defence and one holy-symbol healing spell usable on self or an ally. Show health, target, cooldowns, connection state and rejection feedback. Use temporary tuning values in data. Keep the interface usable at different resolutions.

**Pass when** both players can exchange roles, see the same health changes and recover from defeat through a server-controlled respawn. An invalid heal consumes no resources.

### P03 · Goblins and shared objective — requires AI01, P02 and A03–A05

Run perception, movement, target selection and attack decisions on the server. Share a common goblin implementation with three behaviour configurations. Add one repeatable objective to clear the encounter area. Track living enemies and completion on the server.

**Playable gate.** Two Paladins reach the encounter, defeat all three variants, see completion exactly once and reset the encounter. Repeat with a disconnect during combat, a late arrival and both players defeated. Confirm no stranded enemies, stale targets or duplicated completion. Re-run the F05 profiles.

**v0.1.0 acceptance.** Require the foundation, UI01, A01–A05, AI01 and P01–P03 on the same compatible packaged build. Retain the tester’s visual observations separately from automated assertions. Record the other desktop OS as pending when unavailable.

### The Last Crossing

See the [first playable map and numbered route key](LAST_CROSSING.md) for the proposed mill approach, courtyard layout and terrain workflow.

Start with a pair of spawn points and one shared object on the test level. Reuse its player roles and checks on the real terrain. The ferry story is a later design experiment. It does not delay v0.1.0.

| Add to | Action | Observable result |
|---|---|---|
| **UI01** | Connect, lose the server while a panel is open, retry and return to play. | Stale targets disappear, the error is readable, focus returns to the expected control and one input produces one action. |
| **F04** | Both players activate the same object. Then join after the action. | One authoritative change. The late client sees the final state without a second activation effect. |
| **F05** | Replay F03–F04 under the network profiles below. Interrupt the runner once. | Each process has its own evidence. The failed run reports the failed step, cleans up children and leaves the port reusable. |
| **A01 / AI01** | Walk both spawns to the encounter. Draw the Scavenger around cover, leave its reach and disconnect its target. | Record path failures, collisions, target change and return home. Re-run after mesh or collision changes. |
| **P01–P03** | Heal an ally as an enemy action resolves. Drop and rejoin after an enemy dies. | Server and both clients agree on health, life state and completion. No replay of earlier rewards or attack cues. |
| **MP01** | Two clients compete for seat five. Disconnect one admitted player during combat. | One acceptance, one clear refusal, then exactly one free seat after cleanup. |
| **INST01** | Run two copies of the map with matching local object IDs. Empty and reallocate one while the other continues. | Session and instance IDs distinguish all events. No state or delayed requests cross the boundary. |
| **R01 / LOOT01** | Interrupt a reward response after saving it. Retry the claim and restart the service. | One durable reward and one owner. A second player sees only permitted information. |
| **QUEST01** | Repeat a party decision after a lost response. Then re-enter the area. | The journal, shared world and reward record agree on a single decision. |

### UX01 · First encounter without coaching — requires UI01 and P02

Give a first-time tester the goal “Keep your companion alive and reach the far side.” Let the second client follow the scripted route. Show controls at first use. Check that remapped controls change the prompts. Repeat with sound muted and with colour cues removed. Pair important sounds with a shape, animation or text. Give low health an audible cue as well as a visual one.

**Evidence.** Record the first point of confusion, time to the first successful heal and whether outside help was needed. Verify the player can identify the injured ally and recover from an invalid target. If only the developer is available, mark first-time usability NOT RUN and retain the automated UI checks separately.

Track source, permission to ship and replacement status for every encounter sound. Record missing or temporary cues. Retain the muted test even after final audio arrives.

### STORY01 · Prototype a shared promise — requires P03

Use the ferryman’s handoff as a small design experiment. One player offers the tiller. The other accepts or declines. Keep the current holder until acceptance. Define what happens when either disconnects. Use an ordinary test object before investing in boat physics or a complete campaign map.

**Evidence.** Test acceptance, refusal, simultaneous offers, timeout and a late join. Both clients must agree on who holds the tiller. Never leave two holders. If nobody remains, return it to a recoverable neutral state. Ask the tester to explain whose responsibility changed. Keep voting rules, moral consequences and permanent rewards open for a separate design decision.

## 3. Multiplayer capacity and hosting

### PERF01 · Measure one map — requires AI01 and FND-03

Start with an empty map, then one and two players. Add the P03 encounter when available. Record server CPU time, resident and peak memory, tick duration percentiles, missed ticks, navigation work and outgoing bytes per client. Record client resource usage separately on the shared workstation.

| Reference budget | Initial engineering target |
|---|---|
| Host | 12 dedicated CPU cores, 32 GB RAM, Linux x86-64, headless |
| Map process | Average CPU demand within one core and memory within 2.5 GB |
| Ten maps | 10 cores and 25 GB for simulation, leaving 2 cores and 7 GB for services, OS and reserve |
| Simulation | Start at 30 Hz, approximately 33.3 ms per tick. Report p95 and p99 and investigate sustained overruns. |
| Enemy workload | Test 0, 10, 30 and 50 active NPCs per map. Report simultaneous combat separately from idle populations. |

These are proposed budgets for profiling. Do not silently lower tick rate, enemy activity or simulation quality to pass. Publish the exact workload and hardware alongside every result.

### PERF02 · Distinguish frame stalls from delayed state — requires PERF01 and P03

Replay the same route with a fixed camera, settings, build, enemy count and seed. Compare one rendered client, two rendered clients and a server with lightweight clients. Separate startup from steady play. Compare staggered enemy activation with all enemies acquiring targets together.

**Evidence.** Record server tick p95, p99 and maximum, client frame times, memory, route requests, per-client update age and actual network traffic. At 30 Hz, flag server ticks over 33.3 ms and report consecutive overruns. If rendering slows while server ticks stay stable, test a lighter client before changing server AI. If updates become stale while server ticks stay stable, inspect replication traffic. Repeat on the same route after one change.

### MP01 · Qualify five players — requires v0.1.0 and PERF01

Run one server with five distinct network clients on the same OS. Use lightweight clients through the normal protocol when rendering five windows is impractical. Verify party state, simultaneous actions, healing, defeat, late join and replacement of a disconnected player. Attempt two concurrent joins for the last slot. Exactly one succeeds. A sixth connection must never occupy the map. Record rendered and simulated coverage separately.

### INST01 · Isolate and reclaim instances — requires MP01

Implement the Rust manager incrementally. Allocate a unique instance ID, endpoint and process per active map. Admit players only after readiness. Start with two identical map copies, then exercise the ten-instance limit. Verify separate enemy, objective and party state. Crash one process and confirm the other remains playable.

On final disconnect, clear combat targets and transient ownership immediately. Start a proposed 120-second idle timer. Test re-entry before expiry, shutdown after expiry, reuse of the port, a clean replacement map and zero remaining processes at idle. Reject or queue requests for an eleventh map. Verify cleanup after interrupted startup.

### H01 · Rehearse remote hosting — requires F05 and a packaged Linux server

Keep deployment optional for local progress. Use the same versioned Linux package on EC2 or another Linux host. Compare its checksum with the local artifact. Run F05 from the single workstation. Record the provider, instance, network settings, results and actual cost. No provider commitment is assumed.

**Budget check.** Forecast the full month including compute, disks retained while stopped, IP addresses, outbound traffic, backups, logs, tax and any currency conversion. Include all existing hosting charges. Set spending alerts and enforce scheduled shutdown for temporary tests. If the total could exceed €100, shorten the test or continue locally. Alerts alone cannot enforce the limit.

### H02 · Rehearse recovery — requires H01 and P03

Repeat the encounter remotely. Restart the service, reconnect both clients and roll back to the prior compatible package. Retain latency, memory, frame-time and transfer measurements. Verify credentials and saved data survive planned replacement where applicable.

### SCALE01 · Validate production capacity — requires H02 and INST01

Increase occupancy through 1, 2, 5 and 10 maps at five players each. Run load clients separately from the measured remote host. Ensure the workstation can generate the intended load. Use real client protocol traffic and log measured input rates. Server-side bots alone cannot establish 50-client network capacity.

Proposed test duration is 15 minutes per step and one hour at peak. Exercise combat, simultaneous joins, last-player departures and instance replacement. Record p95 and p99 tick times per map, memory growth, disconnects, state divergence, bandwidth and projected monthly cost. Require stable simulation at the declared workload, no cross-map leaks, no unexplained disconnects and a verified affordable hosting plan. If any step fails, publish the highest verified workload and the limiting resource. Keep the 50-player target open.

**Workloads for SCALE01.** Compare four workloads at each affordable step.

1. **Quiet baseline.** Keep the players connected to measure basic process and memory costs.
2. **Concentrated combat.** Put all five players within range of the same active group. Compare with five dispersed players and the same enemy count.
3. **Simultaneous demand.** Trigger new enemy routes and a wave of joins across maps together. Measure the worst tick and time to recover.
4. **Turnover.** Rejoin, replace a player, finish an encounter and recycle empty maps. Once persistence exists, include actual save and reward traffic.

Use local tests to eliminate defects before renting capacity. Record the load generator’s CPU and achieved input rate. A saturated workstation makes the host result inconclusive. Keep a separate row for each map and the slowest client. Report the highest **sustained** occupancy that meets the gameplay checks and the all-in monthly budget. If only five maps pass, publish five as verified and retain ten as the target.

## 4. Persistent play and release

| Task | Depends on | Acceptance |
|---|---|---|
| R01 · Accounts and persistent characters | INST01 | Implement account ownership, character creation, authenticated admission and versioned saves. Test concurrent logins, interrupted writes, migration and restoration. Verify a returning player cannot claim another character. |
| RPG01 · Attributes and equipment | R01 | Equip an allowed Paladin item, reject an incompatible item, recalculate derived attributes and verify them after reconnect. |
| LOOT01 · Inventory and loot | RPG01 | Resolve simultaneous pickup requests once. Test full inventory, repeated requests and disconnect during reward delivery. |
| QUEST01 · First persistent objective | LOOT01 and STORY01 | Adapt the encounter to the approved lore. Save progress and verify shared completion and exactly one reward per eligible character across retries. |
| R02 · Desktop alpha | QUEST01 and SCALE01 | Re-run capacity checks with persistence enabled. Verify installer, upgrade, version rejection, backup restore and sustained play separately on Linux and Windows. Document supported capacity and known limitations. |
| R03 · Content expansion | Stable v0.1.0 and RPG01 | Add Warrior, Rogue, Mage and Bard individually using the Game Data Sheet. Add map sections incrementally. Re-run affected interaction, replication and performance tests. |
| R04 · Android and iOS, including iPhone | Stable desktop protocol and gameplay | Introduce touch controls, safe areas, scalable assets and mobile graphics profiles. Test on physical devices for heat, memory, suspend/resume and network changes. |

**Deferred cross-platform test.** When a second machine is available, connect one Linux client and one Windows client simultaneously to the same server and repeat F05 and P03. Keep this check outside the single-machine milestones. Separate OS runs establish individual platform support. Only a successful mixed session establishes cross-play.

**Hosting checklist.** Keep cloud-specific setup outside gameplay. Run the server as an unprivileged service. Limit inbound traffic to the configured game endpoint and approved testers, keep management access private, externalize secrets and collect logs with retention limits. Verify readiness, automatic recovery and shutdown. Record an instance budget and teardown procedure before provisioning. End each temporary test by checking for remaining billable resources. Require authenticated admission and protected sessions before opening access to the public.

**Open decisions.** Confirm the camera and controls during UI01, enemy density during PERF01, party and reward rules before persistent progression, and hosting provider before H01. The first encounter assumes cooperation and disposable session state.

**Persistent recovery checks.** For LOOT01 and QUEST01, store the result against a stable claim ID. Retry after a lost response and reject conflicting reuse. Check item ownership and private fields from both clients. Before R02, exercise an older client, a compatible save, a failed migration and restoration from backup.

## 5. How coding agents should work

**Routine changes** require the affected build and targeted positive and negative checks. Repeat packaged multiplayer tests when changing shared state, networking, packaging or lifecycle code. Reserve the full capacity matrix for release candidates and changes likely to affect capacity. Keep the last known working package available.

**Evidence rule.** A recording establishes what was visible. A successful process exit establishes that the runner finished. To verify an encounter, correlate client and server events by instance and entity ID. Check health before and after each action, one death transition per enemy, agreement between clients and one objective completion. Missing required observations yield INCONCLUSIVE. Keep editor, packaged, simulated, rendered and owner playtests separate.


1. Read the current repository instructions, README, design data and last test report. Select the earliest unblocked task. Record its ID, base commit, scope, files owned and acceptance checks.
2. Work in a small branch. Coordinate changes to shared types, target rules and binary assets before parallel edits. Give each Unreal map or binary asset one writer at a time.
3. Implement the smallest runnable increment. Add the failure case alongside the successful path. Keep unrelated refactors and content changes separate.
4. Run relevant checks and repeat the relevant multiplayer checks. Report PASS, FAIL, BLOCKED, INCONCLUSIVE or NOT RUN per platform. Preserve failures and identify the first reproducible step.
5. Hand off the commit, changed files, exact commands, build IDs, test artifacts, unresolved risks, rollback steps and next eligible task. Mark a task complete only when its exit test has evidence.

### Evidence per assertion

| Build / scenario | Workload | Expected | Observed | Verdict |
|---|---|---|---|---|
| Record revision, package hashes, OS and run ID | Map count, clients, active NPCs, network profile | One measurable assertion | Value, timestamp and log path | PASS, FAIL, BLOCKED, INCONCLUSIVE or NOT RUN |

### Original kickoff brief (completed)

> Historical assignment, already completed. Start FND-01 in simon-gros/Cadentia-Umbrae-Mortis. Inspect the repository and existing design documents. Establish the agent instructions, version source, change history, roadmap index and status handoff. Preserve existing work. Record the five-player map limit, ten-map target, single-workstation workflow and €100 monthly ceiling. Check document links and task IDs. Report changed files, unresolved decisions and the next assignment, FND-02. Leave implementation, asset imports and hosting untouched in this task.

## 6. Engineering references

These sources explain the design choices. Cadentia’s own acceptance criteria govern each task. Historical measurements belong to the projects that produced them.

| Evidence from the earlier projects | Specific decision for Cadentia |
|---|---|
| POLITIKA recorded separate [network profiles](https://github.com/simon-gros/politika/blob/main/Docs/RTS_MULTIPLAYER_MP2_NETWORK_CONDITIONS_ACCEPTANCE.md) and [three- and four-client results](https://github.com/simon-gros/politika/blob/main/Docs/RTS_MULTIPLAYER_MP2_MULTICLIENT_ACCEPTANCE.md). | Run more than one type of network failure. Identify which participant suffered it and keep the unaffected client as a control. |
| POLITIKA’s [unit scale report](https://github.com/simon-gros/politika/blob/main/Docs/RTS_MULTIPLAYER_MP2_UNIT_SCALE_ACCEPTANCE.md) found two different limits. Movement saturated a connection and a simultaneous batch of route requests took 56 ms against a 50 ms simulation step. | Measure both per-client update delay and the slowest server tick when goblins acquire targets together. The old RTS numbers describe that experiment only. |
| POLITIKA’s [release plan](https://github.com/simon-gros/politika/blob/main/Docs/VERSIONING_RELEASE_MANAGEMENT_ROADMAP.md) separates a public version from compatibility identities. | Record the network contract, cooked content and save format independently. A documentation edit should not invalidate player saves. |
| Marburgum’s [capacity ladder](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/MULTIPLAYER_SCALABILITY_ROADMAP.md) separates connected clients from useful activity. Its [mission plan](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/MISSIONS_ROADMAP.md) separates dialogue from authoritative mission changes. | Compare dispersed and concentrated fights at the same population. Require a recorded objective transition even when the dialogue or effects played successfully. |
| Marburgum’s [first-use plan](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/PLAYER_EXPERIENCE_PLATFORM_QUALITY_ROADMAP.md) puts guidance at the moment of need. Its [audio review](https://github.com/simon-gros/magna-raedarum-marburgum/blob/main/docs/AUDIO_ROADMAP.md) distinguishes working audio from material cleared to ship. | Teach guard and healing during the first encounter. Track the source and shipping rights of the sounds used to teach them. |
| Marburgum II’s [staged roadmap](https://github.com/simon-gros/MarburgumII/blob/main/Docs/ROADMAP.md) puts session and interface work early. Its [HUD plan](https://github.com/simon-gros/MarburgumII/blob/main/Docs/UI_HUD_ROADMAP.md) includes stale, empty and error states. | Design the reconnect screen alongside possession. Remove the departed ally’s target and disable actions until the new identity arrives. |
| Marburgum II’s [RPG import plan](https://github.com/simon-gros/MarburgumII/blob/main/Docs/LEGACY_RPG_SYSTEMS_IMPORT_ROADMAP.md) checks item custody and public versus private state. Its [graphics plan](https://github.com/simon-gros/MarburgumII/blob/main/Docs/GRAPHICS_ROADMAP.md) specifies a repeatable camera route and packaged build. | Observe the same item from two clients after recovery. Benchmark the same camera path before comparing two builds. |

### Online guidance

- [Epic · Replicated object execution order](https://dev.epicgames.com/documentation/unreal-engine/replicated-object-execution-order-in-unreal-engine?lang=en-US) explains why separate replication callbacks can arrive in an unexpected order. In Cadentia, present related health and life state coherently and verify the resulting state after rejoin.
- [Epic · Network emulation](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-network-emulation-in-unreal-engine) supports controlled network impairment. Record the applied profile alongside the observations.
- [Epic · Gauntlet](https://dev.epicgames.com/documentation/unreal-engine/gauntlet-automation-framework-overview-in-unreal-engine) provides an example of coordinating multiple Unreal processes. Keep the existing Rust runner and borrow the participant and result model. Evaluate another framework only if a measured gap justifies it.
- [Epic · Networking Insights](https://dev.epicgames.com/documentation/unreal-engine/networking-insights-in-unreal-engine?lang=en-US) supports inspection of packet contents. Pre-compression sizes are useful for diagnosis. Use network or provider counters to estimate transfer costs.
- [Microsoft · Xbox Accessibility Guideline 103](https://learn.microsoft.com/en-in/gaming/accessibility/xbox-accessibility-guidelines/103) informs the redundant visual and audio cues in UX01. No platform certification is implied.
- [AWS · Load testing the launch path](https://aws.amazon.com/blogs/gametech/launch-phase-steps-for-successful-launches-on-amazon-gamelift-servers/) informs the combined join, combat and persistence workload. The method is portable to a single Linux host.
- [AWS · Safe retries](https://aws.amazon.com/builders-library/making-retries-safe-with-idempotent-APIs/) informs reward claims. Give a logical request a stable identifier, preserve the original result and reject conflicting reuse.
