# One process per active map

**Context:** Copies of one template must not share live actors.

**Options:** Multiple worlds per process or one process per instance.

**Decision:** A Rust manager assigns each instance a distinct ID, process and endpoint. Reclaim it after the last player exits and cleanup finishes.

**Consequences:** Failures stay local to a map, but memory and startup costs scale with instance count.

**Revisit when:** Measured ten-map load exceeds memory or startup budgets.
