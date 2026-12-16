# Provider-independent hosting

**Context:** Local testing must not require a cloud account.

**Options:** Provider SDK in gameplay or external deployment adapters.

**Decision:** Run the same Linux server package locally and on any provider. Inject endpoints and operational settings externally.

**Consequences:** Adapters handle supervision and logs; changing hosts requires no gameplay rebuild.

**Revisit when:** Measured cost or latency rules out portable hosting within the monthly ceiling.
