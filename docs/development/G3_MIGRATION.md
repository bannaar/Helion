# G3 offline migration and recovery

G3 implementation is accepted on main after normal [PR #12](https://github.com/bannaar/Helion/pull/12)
merge `19dda03c239fba810304de28822e7c3f56b237d2`, but **deployment is not authorized**.
Keep the accepted Compaq 0.2.3 TEST service, state, credentials, packages and recovery
chain unchanged. The [exact-package upgrade proposal](G3_TEST_UPGRADE.md) and
[current handoff](CURRENT_DEVELOPMENT_HANDOFF.md) control the next owner gate.

## Format and client boundary

G3 is native **0.2.4**, compatibility
`persistence-industry1-inventory2-admin1`, with inventory schema 2 and new
`V INDUSTRY 1` / counted `W` industrial records. Recipe revision 1 fixes each
accepted bill of materials, fee and productive duration. Future balance changes
must add a revision, not reinterpret an existing job. The protocol envelopes
remain legacy version 2 and binary version 1. G3 writes share the durable G2
inventory operation sequence and 128-receipt window. An evicted sequence returns
`operation-expired-no-replay`; it never becomes fresh intent. Claim/cancel job IDs
remain non-reusable even when bounded terminal history is pruned.

Use the matching G3 client for typed extraction, materials, blueprints and jobs.
The core renderer has the industrial panel; the legacy renderer retains its
command console. An older client cannot manage G3 holdings or safely represent
its total cargo usage. It does not bypass authoritative ownership/capacity checks.
A 0.2.3 loader must reject G3 state. Never remove records to make it load.

## Rehearse on disposable copies first

A future separately approved operational upgrade must stop writes gracefully,
retain the old matching server/client/configuration, and make a consistent,
protected, encrypted off-host pre-upgrade backup. Retrieve and authenticate that
backup, then prove restoration with the old binary in an isolated directory.
Copy credentials and TLS identities only through the reviewed private process;
never put private keys, access verifiers or state in Git or a public report.

The following are **future reference placeholders**, not an execution approval.
Use the reviewed artifact and a protected disposable copy with all required
credentials colocated according to the [TEST guide](../compaq610-server-elitebook-client.md).
Do not point this rehearsal at the active TEST directory.

```sh
G3_SERVER='/path/to/verified-0.2.4-TEST/usr/bin/helion_server'
G3_REHEARSAL='/path/to/protected-disposable-copy'
"$G3_SERVER" 4242 "$G3_REHEARSAL/state.db" --environment test --test-economy production-like \
  --access-file "$G3_REHEARSAL/access" --cert "$G3_REHEARSAL/server.crt" \
  --key "$G3_REHEARSAL/server.key" --industry-migration plan
"$G3_SERVER" 4242 "$G3_REHEARSAL/state.db" --environment test --test-economy production-like \
  --access-file "$G3_REHEARSAL/access" --cert "$G3_REHEARSAL/server.crt" \
  --key "$G3_REHEARSAL/server.key" --industry-migration apply
"$G3_SERVER" 4242 "$G3_REHEARSAL/state.db" --environment test --test-economy production-like \
  --access-file "$G3_REHEARSAL/access" --cert "$G3_REHEARSAL/server.crt" \
  --key "$G3_REHEARSAL/server.key" --validate-state
```

`plan` is read-only. `apply` requires the existing strict inventory schema and
creates an exact protected `.pre-g3` preimage before adding empty industrial
state for each commander. It preserves ship/equipment identities, locations,
custom names, quantities, balances, mission/progression and operation highwater.
There are no G3 spare relocations or invented destinations. Repeated application
must be a no-op. Startup refuses a G2 save until this explicit conversion passes.
Invalid or incompatible holdings stop conversion; there is no discard/truncation
path. The prior [G2 migration](G2_MIGRATION.md) remains necessary for older formats.

Inspect and reconcile every commander and asset against the preimage before any
future cutover. Preserve the plaintext preimage only in protected private custody
and include it in the encrypted recovery chain. The native migration backup alone
is not an encrypted off-host backup.

## Jobs, durability and rollback

One active and one queued job per commander share all G3 work. Inputs and fees
are held atomically on acceptance, along with the blueprint lock and worst-case
station/output capacity reservation. Production consumes them at start. A queued
cancellation refunds them; active cancellation forfeits them. Completion releases
the blueprint lock and retains the output reservation until explicit claim.
Claim replaces that reservation with exactly one stored output/identity. Failed
pre-commit saves roll back the candidate; post-rename durability uncertainty
freezes the service instead of acknowledging an unverified transaction.

Productive time comes only from bounded in-process monotonic samples. Jobs can
progress while their player disconnects, but server downtime and wall-clock shifts
add no work. Time is checkpointed every five productive seconds and at graceful
shutdown, rather than every frame. After an abrupt stop, uncommitted work can need
to run again; outputs, charged runs and identities cannot be duplicated. A newly
created or newly activated queued job receives no time from before its start.

Native TEST SNAPSHOT/RESTORE authenticates an invited administrator and protects
recovery receipts. Matching industrial ledgers can restore controlled ordinary
profile divergence. RESTORE rejects a checkpoint whose industrial ledger differs
from current state, including advanced job time, claims or a later industrial commander absent from
the snapshot: it must not revive
consumed inputs, blueprint runs or output IDs. This is deliberately conservative.
For full disaster recovery, restore the entire matching checkpoint and binary
into an isolated location, validate it and obtain an owner reconciliation decision
before replacing active state. Do not use recovery to erase intervening play.

Rollback across the G3 format boundary requires stopped writes, the **0.2.3
server/client plus the pre-G3 snapshot/configuration**. Keep post-cutover G3 state
and evidence independently. A binary-only rollback is invalid. Reconcile any new
player progress before reverting; never load G3 saves with 0.2.3 or overwrite an
active universe with a disposable test restoration.

## Bounded scope

Kepler-only recipes, non-transferable commander-owned blueprints, 64 blueprint
records and 32 retained jobs bound this slice. Ready work must be claimed when
history is full; only claimed/cancelled history can be pruned. Highwater counters
remain durable. Existing station capacity, 256-equipment limit, ship cargo,
physical fitting and primary-only weapon behavior remain unchanged. Later
research, rarity, trade, general industrial markets and further recipes need
separate authorization. See [G3 execution](G3_EXECUTION.md).
