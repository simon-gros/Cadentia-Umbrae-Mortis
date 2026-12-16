# Server authority

**Context:** Two clients may request incompatible outcomes.

**Options:** Peer agreement, client authority or server arbitration.

**Decision:** Clients request actions; the dedicated Unreal server validates and resolves them, then replicates results.

**Consequences:** Clients must tolerate latency and reconcile presentation. Local play still needs a server.

**Revisit when:** Offline play becomes a supported requirement.
