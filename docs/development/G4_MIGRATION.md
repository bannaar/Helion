# G4 offline migration and matching-binary rollback

G4 candidate 0.2.6 introduces `V INDUSTRY 2`, compatibility
`persistence-industry2-inventory2-admin1` and an explicit `g4-time1` research capability.
Legacy text2/binary1 framing stays supported. The combined release identity names
the new industry capability; it does not claim wire framing changed.

Schema1 saves require explicit offline conversion. Ordinary startup refuses them;
there is no live or automatic production conversion. `--validate-state` reports
migration need without applying it. Unknown versions and malformed fields,
references, levels, snapshots or conflicting locks fail before authoritative writes.
Older G2/G3 formats must first pass their existing explicit offline migration.

Use only protected disposable copies during this authorized milestone. The following
are placeholders for a separately reviewed candidate and synthetic fixture:

```sh
G4_SERVER='/path/to/reviewed/native/helion_server'
G4_COPY='/path/to/disposable/state.db'
"$G4_SERVER" 4242 "$G4_COPY" --cert /path/to/synthetic/server.crt \
  --key /path/to/synthetic/server.key --research-migration plan
"$G4_SERVER" 4242 "$G4_COPY" --cert /path/to/synthetic/server.crt \
  --key /path/to/synthetic/server.key --research-migration apply
"$G4_SERVER" 4242 "$G4_COPY" --cert /path/to/synthetic/server.crt \
  --key /path/to/synthetic/server.key --validate-state
```

Include the fixture's existing environment/access/economy options where required.
Plan is read-only. Apply fully validates the candidate, preserves an exact protected
`.pre-g4` preimage, and uses the existing atomic writer. An existing conflicting
preimage stops conversion. Repeated application to valid schema2 is a no-op: it
cannot duplicate assets, recharge fees, reset levels/progress or replace receipts.
The preimage is a local recovery file, not an encrypted off-host backup.

Schema2 blueprint records retain all eight old fields and add level, policy revision,
source-original identity, acquisition event and three bounded research-event slots.
Job records retain all eleven old fields and add level, expected/next level, policy,
accepted fee/duration, source-original identity and blueprint acquisition fact.
Existing originals and copies become level 0; accepted jobs keep their original
duration, remaining productive time, fees, run charges and identities. Existing
origins remain intact. A vanished exhausted historical copy is not recreated;
its unavailable lineage stays explicitly unknown. No historical timestamp is invented.
Accounts, credential verifiers, balances, custom names, fitting, inventory, recipes,
jobs, operation highwater and receipts are preserved.

New clients explicitly acknowledge `INDUSTRY CAPABILITY g4-time1`. Unacknowledged
clients retain the old G3 read model and level-zero operations. Research writes,
and manufacturing/copy/claim/cancel involving researched facts, receive
`ERR research-capability-required` before entering the mutation path. Generic
text/binary transports alone do not grant G4 support. Authenticated ownership,
station, queue, lock, pending and durable replay checks remain authoritative.

Unacknowledged pages omit research-job rows, whose recipe/duration old parsers do
not support; totals and pagination count only visible rows. Use the matching G4
client to see research levels, snapshots and research jobs. Exact retained legacy
level-zero receipts remain replayable after parent research and job-history pruning;
G4 receipt markers preserve capability checks for accepted G4 intent. Offline G4
conversion preserves expired and unexpired credential records without renewing them;
normal runtime still rejects expired tokens. Other pending schema/legacy credential
conversions must be completed with the matching pre-G4 binary before G4 conversion.

For a future separately authorized cutover, retain the matching old 0.2.5 server/client,
configuration and complete pre-G4 checkpoint, including protected credentials and
recovery chains under the existing private custody policy. Independently verify a
consistent encrypted backup/restore before operational conversion. Rollback requires
the matching0.2.5 binaries **and pre-G4 state/configuration** together, stopped writes
and reconciliation of any later progress. Never load schema2 with an old binary,
remove new fields to force loading, or discard later progress. There is no automatic
downgrade. TEST recovery/snapshot and backup identities distinguish schema2 explicitly.

PROVING, operational clients/state and the original private checkout are unchanged.
This document grants no operational access, deployment, restart or publication.

## Reviewable TEST upgrade procedure — not activation

The current resumption ends at PR review. Private maintenance/installer sources
are retained separately for owner inspection; they are not an installed privilege
or a cutover receipt. Root-owned plan and cutover proof must reject absent, stale,
unpinned or mismatched identities. Resource preflight and an available privileged
owner session alone cannot satisfy those gates.

1. After a later merge authorization, verify the exact merge tree and successful
   main CI. Build clean, separate 0.2.6 TEST server/client packages; pin source,
   manifests, binaries, package hashes and runtime assets. Do not substitute STABLE.
2. Recheck host/service/unit/state and disk/memory against preserved records. Stage
   versioned binaries and copied configuration without changing the active service.
3. Establish a bounded maintenance window with the owner before stopping writes.
   Preserve matching 0.2.5 binaries, clients, configuration and all recovery chains.
   Create a fresh consistent encrypted checkpoint, retrieve it off-host, authenticate
   decryption and restore into an isolated directory. Record all identities privately.
4. Rehearse explicit migration on that disposable restored copy, compare every old
   field/record and validate new schema before creating root-owned cutover proof.
   Proof must bind the exact checkpoint, old/new state, candidate and successful CI;
   no placeholder is evidence. Do not expose credential records in the comparison.
5. Only under later live authority, stop writes and convert the quiesced staged copy.
   Validate before startup; preserve the untouched preimage and previous service.
   Abort on identity drift, backup authentication failure, conservation mismatch,
   unsafe permissions, migration error, startup/health failure or missing proof.
6. After health/login, run one normal-duration L1 graphical research/copy/assembly/
   claim journey with a designated TEST pilot and audited funding/material preparation.
   Check reconnect/restart, durable replay and final conservation. No operational
   save editing or credential-backed captures. Local accelerated evidence does not
   replace this physical gate. Levels 2/3 remain accelerated unless separately timed.
7. Activate the normal TEST client launcher only after physical acceptance. If any
   invariant fails, freeze and preserve diagnostics and newer progress. Restoring
   the old matched binary/state pair requires reconciling all post-checkpoint work;
   never overwrite it automatically. Record final health and rollback readiness.

A proposed acceptance budget is 60 minutes after startup, including at least 1344
productive seconds for research/copy/assembly plus interaction/reconnect time. This
is a planning bound, not an established maintenance window or elapsed-time result.
Authenticated fresh backup, operational rehearsal, privileged cutover proof and
normal-duration physical acceptance are all still missing. Existing installations
remain unchanged by this resumption.
