# Source boundaries

[Identity contracts](ONTOLOGY.md) · [Message flow](NETWORK_ARCHITECTURE.md)

Start with one runtime module under Source/Cadentia. Split modules only when
target dependencies require it. These are responsibilities, not empty modules:

- Core: stable IDs, versioned definitions and wire types, no presentation dependencies.
- Gameplay: replicated GameState, PlayerState and actor views. Compile rule evaluation
  only with WITH_SERVER_CODE; clients never own outcomes.
- Server: GameMode handles admission, possession and encounter transitions.
  AI selects targets and requests actions through the same gameplay validator.
- Client: local controller input, camera and audio. Keep RPC declarations shared.
  UI consumes read models; UMG and Blueprints handle presentation, animation and
  configuration, never validation. Exclude both presentation layers from Server.
- Tests: development-only Unreal automation for rules and replication;
  Rust drives packaged processes and correlates logs. C# owns build and cook.

## Guide ownership

Create guides in docs/ with their first working examples: F05 → TESTING.md,
UI01 → UI_HUD_ARCHITECTURE.md, A01 → ASSET_PIPELINE.md,
PERF01 → PERFORMANCE_BUDGET.md, H01 → DEPLOYMENT.md.

Camera/input, enemy density, durable party membership and reward eligibility,
and hosting provider remain undecided. None is needed for the local build.
