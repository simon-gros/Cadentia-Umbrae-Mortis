# Session transitions

[Owners and visibility](ONTOLOGY.md) · [Module boundaries](ARCHITECTURE.md)

1. Allocate: the local launcher initially, then the Rust manager at INST01,
   reserves a fresh UUID and exclusive endpoint for one process. Publish only
   after the server loads the selected template and signals ready. On failed
   startup reap the child before releasing its endpoint.
2. Join: both clients use the same endpoint protocol. GameMode checks instance,
   compatible build/content and admission on the game thread. Count reserved
   and connected slots together; if two race for slot five, reject the loser.
   Release reservations on failure or timeout. On acceptance assign session
   and player IDs, spawn and possess. Replicate current GameState, PlayerState
   and relevant actors, not past cosmetic events.
3. Act: send instance, sequence, ability and target via the owning PlayerController.
   Derive actor from possession. Reject stale session, duplicate sequence,
   foreign target, invalid range or cooldown before mutation. Return a private
   rejection or apply once and replicate the resulting state. AI uses the same
   rules. Later, Rust alone commits versioned durable changes to PostgreSQL
   with idempotent request IDs. No database access or service secrets on clients.
4. Disconnect: GameMode invalidates the session, drops queued requests, detaches
   party and AI references, destroys the pawn and releases one slot exactly once.
   Rejoin is a new admission with fresh pawn and IDs, never a display-name lookup.
5. Empty: on transition to zero clear transient ownership and combat targets.
   Server starts a provisional 120-second idle timer. A valid new admission
   cancels it. At expiry recheck occupancy including pending joins, then atomically
   close admission and signal draining. Manager withdraws routing, stops and
   reaps the process, then frees the port. On crash withdraw routing immediately.

## Isolation check

Launch template T as A and B. Each has a separate world, roster, encounter,
endpoint and timers. A:7 and B:7 are distinct even if both serials are 7.
A request on A referencing B:7 fails before lookup. Completing A or reaping
its process cannot change B. A replacement on A's old port has a new UUID;
reject late traffic for A. This is a design trace, not a packaged test result.
