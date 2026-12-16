# Identity contracts

The owner alone mutates live state. “Server” means the Unreal process for one
instance. Session IDs are server-issued per connection; all local IDs include
the manager-issued instance UUID and a non-reused serial. Public fields below
are scoped to relevant players in that instance; private means owning client only.
No prototype database. Future durable writes belong exclusively to Rust services.

Object | Owner | ID lifetime and cleanup | Replicated fields | Persistence
---|---|---|---|---
Account | Rust identity service | UUID until deletion; revoke sessions on closure | none | future PostgreSQL
Character | Rust character service | UUID until retired; release play lease on exit | private ID; public class and display name via player state | future PostgreSQL
Connection | Server | session and player IDs until logout or timeout; invalidate both | public player ID, private session ID | none
Party | Server | local ID until disband or last member leaves; unlink members | members see roster and party ID | none
Map template | Content build | asset path plus revision; retire after last referencing build | path and revision on join | cooked content
Running instance | Rust manager | UUID from allocation to process reap; retire routing entry | UUID and template reference | none
Encounter | Server | local ID per attempt; clear objectives on reset | ID, phase, objective progress | none
Entity | Server | local ID from spawn to destruction; clear references on removal | ID, transform, health, life state, owner player ID | none
Ability | Server | definition key plus grant serial until revocation or despawn; cancel pending casts | public cast state, private cooldown | cooked definition only
Item | Server | local ID until consumption or teardown; detach on transfer | public equipped appearance, private inventory and count | future Rust character snapshot
Effect | Server | local ID until expiry, dispel or target destruction; undo modifiers once | active type, target, stacks and end time | none
