# G3 TEST upgrade — historical plan and current recovery gate

## Current disposition: accepted 0.2.5 TEST recovery · 2026-12-09 UTC

The authorized 0.2.4 upgrade and preserved frozen state were recovered using the
separately approved 0.2.5 TEST hotfix, source `bd4e249`, without another migration
or hand-edit. G3 operational acceptance is **PASS**: actual full-duration graphical
production and fitting, conservation, both transports' replay/restart checks and
authenticated encrypted off-host native recovery completed. PROVING is ready and
boot-enabled; preserve the matching 0.2.5 client and all earlier forensic/rollback
artifacts. Exact installed hashes, timings, evidence and matching-0.2.3 snapshot
rollback requirements are in the [current handoff](CURRENT_DEVELOPMENT_HANDOFF.md).

The older 0.2.4 package/install procedure and interrupted recovery gates below
are historical reference, not instructions to reinstall or downgrade. Do not
restart old controllers, repeat purchases/mining or discard newer progress.
This accepted checkpoint authorizes no further deployment or publication, G4,
graphics implementation, Commander or Production.

## Historical disposition: execution halted at G3-HOTFIX-001

The owner subsequently authorized the exact 0.2.4 packages and coordinated upgrade.
Installation, authenticated pre-upgrade restoration, offline G3 migration and
initial conservation/TLS checks passed. Final acceptance stopped at a native
numeric persistence restart failure. PROVING is intentionally stopped with its
original save and all newer progress intact; operational G3 closure is not claimed.

Follow [G3-HOTFIX-001](G3_HOTFIX_001.md) and the
[current handoff](CURRENT_DEVELOPMENT_HANDOFF.md) before further action. The local
0.2.5 TEST repair requires separate publication/activation approval. It retains
G3 save compatibility and needs no repeated migration. Do not reinstall 0.2.4,
normalize the save or start a pending controller from old private resume notes.
The exact-package installation procedure below is retained as the historical
reviewed plan, not fresh execution permission. Matching 0.2.3 rollback still
requires its snapshot/configuration and owner reconciliation before discarding
any intervening progress.

G3 is integrated on main through normal [PR #12](https://github.com/bannaar/Helion/pull/12)
merge `19dda03c239fba810304de28822e7c3f56b237d2`, with exactly the approved
`b4ba6cbf32dd770088bd6296dc2529799ae3bee6` content tree. This proposal does not
authorize installation, operational migration, service changes or credential access.
Preserve the accepted **0.2.3 TEST** environment, automatic startup and both earlier
recovery chains. Commander, Production and G4 implementation remain deferred.

## Historical 0.2.4 candidate identities

Both candidates identify clean source **`19dda03c239fba810304de28822e7c3f56b237d2`**,
source digest `b1e8d2e9aef6b5b70a1f605a3f6f44502d3bd2f0b2c885c5f5dddef798c2d108`,
GNU 13.3.0, persistence `persistence-industry1-inventory2-admin1`, TLS 1.2+,
legacy protocol 2 / binary 1. Runtime symbol requirements include GLIBC 2.38,
GLIBCXX 3.4.32 and OpenSSL 3; the client also requires SDL2/OpenGL.

| Proposed 0.2.4 TEST tarball | SHA-256 |
| --- | --- |
| `helion-server-0.2.4-TEST-Linux-x86_64.tar.gz` | `5c2c93cc1c5c7aef9f83ff354c4bd2bf915d67111c15f12edb2b41940731bbc8` |
| `helion-client-0.2.4-TEST-Linux-x86_64.tar.gz` | `45be7e24246814143dddb96108c7b8adb63b350b344225638493cb90faf9111b` |

Server executable SHA-256: `02d99580aa08c72635f0ab1f4a390989c60aea0bb44985290d8a8fbdf94b40a0`;
configuration digest: `b0882106b3d01deaac3005351cd72f836937aeecf2c6188be9b603f863962afa`.

Client executable SHA-256: `67414bd0a2ed0f143c6e13a97001824f29e5b00289275719eae0a30c906512d5`;
configuration digest: `d34cd7ccc355120060fbc25828ed91400aae9aca915c04afc703914b304eeccd`.

These are local, uninstalled **0.2.4 / TEST / Release / Linux x86-64** split
tarballs from clean merged main. Checksums identify these exact bytes; a later
documentation commit does not relabel them. Archive contents/permissions/privacy,
extracted manifest/executable identity, installed release inspection and resolved
runtime linkage are checked locally. The headless server has no SDL/GL/X11 dependency;
the client links its actual SDL2/OpenGL runtime. Existing G3 Release graphical and
functional evidence is reused; these checks are not physical TEST acceptance.
Target compatibility and installed hashes must be revalidated before activation.
Candidate packages, manifests and private custody remain outside public Git.

## Maintenance gate and protected baseline

Approve these exact package hashes, one coordinated maintenance start and the
reviewed TEST-only service/helper adaptation before execution. Reserve **up to
60 minutes**; **25–45 minutes** of interruption is an estimate, not a guarantee.
The full industrial route alone needs 890 productive seconds plus actual mining,
travel and interaction. Backups, password prompts and fault diagnosis add time.
No reboot, network handoff or general commissioning is planned.
Retain the recorded disk-health cautions and verified off-host recovery copies;
an extended disk scan is not a prerequisite for this bounded upgrade.

1. Recheck the installed 0.2.3 identities in the [current handoff](CURRENT_DEVELOPMENT_HANDOFF.md#accepted-installed-test-identities),
   existing `helion-test.service`, TEST/production-like policy, private numeric IPv4
   bind, ingress restrictions, readiness and recovery custody. Capture the actual
   current account/ship/equipment/material/balance/mission/progression/operation
   summary privately. Do not assume historical balances remain current. Coordinate
   that players have finished, then stop writes gracefully and confirm no process
   holds the state lock. Preserve USB/Tailscale access and scoped sudo.
2. Make a consistent complete pre-G3 checkpoint containing the state, TEST marker,
   colocated invitation roster and TLS identity, operation/audit/snapshot/recovery
   receipts, service/startup gate, helper and sudoers configurations with ownership
   and permissions. Preserve the old binaries and all earlier backups. Encrypt
   using the existing recovery identity, copy off-host, independently compare
   checksums, authenticate/decrypt a retrieved copy into a disposable location and
   validate it with the **matching 0.2.3 server**. Verify restored holdings against
   the captured summary. A save or native snapshot alone is not a complete host
   recovery backup. Passphrases/admin passwords are entered only at private hidden
   prompts; plaintext, verifiers and keys never enter reports or Git.
3. Stage the new packages side by side at root-owned, non-user-writable prefixes
   `/opt/helion-test-g3-19dda03` and `/opt/helion-client-test-g3-19dda03`;
   use separate `/srv/helion-test-g3` state. Retain the working G2 prefixes/state
   and original First Light installation. Verify directory traversal/execution as
   `helion-test` before cutover. New state is `helion-test:helion-test`
   0700; state, roster, certificate and private key are service-owned 0600.
   Executables/directories use root-owned 0755; packaged data use 0644 with no
   group/world write access. Copy existing TEST credentials/TLS/policy through
   the reviewed protected process; do not replace passwords or create new TLS
   identities. Only the public certificate belongs in the client trust store.

## Disposable offline migration and conservation

Follow [G3 migration/recovery](G3_MIGRATION.md#rehearse-on-disposable-copies-first).
Use the new verified TEST binary on the retrieved protected disposable copy;
run `--industry-migration plan`, inspect its private report, then `apply` and
`--validate-state` with explicit TEST/production-like arguments and colocated
credentials. These maintenance operations start no listener. Validate the old
snapshot with 0.2.3 before migration, never afterward.

Require strict inventory schema 2 and an exact protected `.pre-g3` preimage.
Reconcile every commander, ship, name, individual equipment identity/fitting,
station association, quantity, cargo/storage capacity, credit balance, XP,
reputation, mission entitlement and operation highwater against the preimage.
G3 adds empty industrial ledgers: it does not relocate spares, grant resources,
change original ownership or invent destinations. Repeated apply must be a no-op.
Invalid mappings/limits, mismatches or conservation failures stop before cutover;
never discard/truncate records or bypass validation. Older formats must first
follow the separately approved [G2 migration](G2_MIGRATION.md), not an improvised
conversion during this upgrade.

The operational 0.2.3 service stays quiesced while deriving the final migration.
If it resumes, make a fresh consistent backup/copy and repeat the affected
reconciliation; never activate a stale rehearsal image. Once rehearsal passes,
convert a distinct final staged copy and require identical conserved summaries.
Keep preimages protected and include them in the encrypted rollback chain.

## TEST-only service and client cutover

Review a minimal adaptation of the existing dedicated `helion-test.service`:
new executable/state/credential paths, `WorkingDirectory` and sandbox writable
paths only where required. Repoint the existing root-owned fixed-operation
maintenance, snapshot/recovery, identity and readiness helpers to the new binary,
hashes and `persistence-industry1-inventory2-admin1` boundary. Update only matching
digest pins in the separate sudoers drop-ins; back up every changed file, run
`visudo` validation and test permitted/denied operations from a fresh session.
No arbitrary command/shell/interpreter privilege, packaged Production service
or broad passwordless sudo is permitted. Any helper not safely adaptable blocks
cutover for review; an old helper must not operate on G3 state by accident.

Preserve the service identity, independent TEST instance/economy policy, explicit
`--environment test --test-economy production-like`, private **numeric local IPv4**
bind, port/client limit, TLS trust/identity checks, restricted ingress, approved
mount/network/address/time gates, delayed-address bounded retry/backoff, boot
enablement, graceful shutdown and restart behavior. Preserve the existing 384 MiB
high / 512 MiB maximum memory limits, logs, zram, monitoring, headless boot and
USB default route. No public binding, firewall flush, network restart or reboot.

Start the reviewed new service only after offline checks pass. From FORGE require
certificate trust **and** expected DNS/IP SAN identity with
`openssl s_client -verify_return_error` plus `-verify_hostname` or `-verify_ip`,
and the existing trusted public certificate. Never disable verification. Launch
the **matching 0.2.4 client** from its new prefix; core offers the industrial
panel and legacy retains its console. Older clients cannot represent typed
holdings safely or manage the new route; do not use them for acceptance.

## Focused operational acceptance

| Check | Required observed result |
| --- | --- |
| Existing pilots | Masked-field LOGIN, not CREATE. Names, ships, equipment IDs/fitting, quantities, balances/progression and generic ore/First Ore state match the pre-upgrade summary. Do not reset accounts. |
| One complete route | With an owner-approved dedicated invited TEST account, actually mine 2 ferrous + 3 copper + 3 silicate, store them, refine eight 10-second batches, fabricate all nine 10-second components, buy a 50 GSC single-run copy, and wait the full 720 productive seconds of assembly. Claim one identified `pulse-laser` and fit it to a valid existing hardpoint; preserve hull slots/stats and primary-only firing. No accelerated/live-state edits. |
| Conservation | Six component subrecipes expand to 8 alloy, 11 conductive metal, 2 glass, 2 ceramic, 1 silicon. Route debit is 107 GSC; retain 1 conductive metal, 2 glass, 2 ceramic and 3 silicon. Purchased copy is exhausted; a repeated claim cannot create another module/identity or debit again. No new XP/reputation/reward grant. |
| Reservations and terminal paths | Observe active/queued/output reservations through the client, cancel/refund then requeue one planned batch while it is still queued, and verify lock/output release on valid completion/claim. Account for this within the same conserved route; do not consume extra materials or fees to repeat fixtures. Reuse CI's exhaustive original/copy, foreign ownership, capacity, concurrent retry and failed-save checks; do not grant a live original, fill operational storage or induce storage faults. |
| Reconnect and restart | Reconnect during a durable job and after claim; perform a graceful service restart, then confirm stable IDs/quantities/fees/runs and once-only retained retry/claim behavior. Downtime adds no progress, queued work receives no pre-activation time and five-second checkpoints may lose uncommitted work after abrupt interruption. Use CI evidence for clock shifts and SIGKILL, not operational faults. |
| Hardware/service | Check readiness, restricted ingress/TLS, bounded logs, service memory/limits and healthy automatic-start configuration. Reuse passed First Light boot evidence; do not repeat provisioning or reboot commissioning. |

A dedicated account invitation/password is a future owner-approved upgrade step,
with private credential entry. Do not reuse another pilot's credentials or reset
an existing commander. Reusable-original/copy-production and both-transport
security/concurrency/timing/recovery evidence already passed G3 local and hosted
checks; repeat only what a new failure or changed deployment requires.

## G3 encrypted backup and isolated recovery

After acceptance, stop writes consistently, make a new complete encrypted
off-host **G3** checkpoint, verify retrieved ciphertext/checksums and authenticate
decryption with the existing recovery identity. Restart the accepted service
after the consistent copy; recovery rehearsal never overwrites its active state.
Restore into a disposable location with the matching 0.2.4 binary/TEST policy,
validate holdings, then rehearse authenticated native TEST SNAPSHOT/RESTORE on
that isolated copy and prove replay rejection. Use the actual `--validate-state`
flag. Retain separate pre-G3 and G3 custody/verification receipts.

Native RESTORE requires a matching industrial ledger. A snapshot cannot overwrite
advanced job time, consumed inputs/runs, claims or a later industrial commander
absent from it. Treat this refusal as a safety boundary, not a reason to delete
records. Full disaster recovery uses the whole matching checkpoint/binary in an
isolated location and owner reconciliation before replacing active state.
Record exact installed identities, migration/conservation report, observed
interruption, graphical results, restart, backup/recovery results and limitations
in the existing handoff only after operational acceptance passes.

## Matching-binary and snapshot rollback

Before cutover, a failure leaves the preserved working G2 installation available.
After cutover, freeze G3 writes gracefully and preserve **all** new state,
industrial ledgers, operation receipts, audit and progress independently. Verify
the retrieved pre-G3 checkpoint with the old binary in isolation first. Restore
the reviewed prior service/helper/sudoers configuration, **0.2.3 server/client**
and matching **pre-G3 snapshot/configuration** together. A binary-only rollback
is invalid; 0.2.3 rejects G3 state. Never strip records or overwrite the protected
G3 evidence. If any intervening player/industrial progress exists, obtain owner
reconciliation before reverting it; the proposal grants no authority to erase play.

| Preserved 0.2.3 TEST rollback tarball | SHA-256 |
| --- | --- |
| `helion-server-0.2.3-TEST-Linux-x86_64.tar.gz` | `136d0c0fc2875c40470f85b24b5a6a72fc4b3f16212cb3158f6bc4d770974af2` |
| `helion-client-0.2.3-TEST-Linux-x86_64.tar.gz` | `8eef07d3c9720a4806fa99b26900dc6e104d81e30e881300146ef3d92bf4dd64` |

These retain source `73181326d68800d27cd944dd2e5f38e9f37a3a9a`; later documentation
or G3 commits do not reidentify them. Keep the earlier 0.2.2 First Light rollback
chain and historical Batch 14 acceptance unchanged. Restore TLS/login and compare
saved holdings with the captured baseline before reopening TEST. No step in this
proposal has been executed on Compaq; separate exact-package authorization is
required. G4, Commander and Production remain outside scope.
