# G3-HOTFIX-001 — finite numeric persistence round trips

## Operational recovery and incident closure PASS · 2026-12-09 UTC

Subsequent owner approvals published and normally merged the exact repair through
PR #14; main is `2f4da5cf5d00f2811626952cc8ff9e67e004c3ee`. The separately
identified **0.2.5 TEST** packages from `bd4e249` are installed and operational.
Authenticated byte-exact frozen-state preservation, matching-binary validation
and conservation were completed without normalizing or hand-editing the save.
No repeated migration was required. The original forensic and rollback chains remain.

Final actual graphical mining/refining/component production, purchased-copy
exhaustion, queued cancellation/refund, full 720 productive laser seconds, single
claim and fitting passed. Elapsed assembly was 851.069 seconds, with bounded-clock
stalls and a graceful restart; no acceleration or source/economic changes.
Final 1,243 GSC/eight surplus units and all other commanders are conserved.
Captured ignored automation clicks during loading remain failed attempts, not
native client passes; continuation required captured responses and exact unchanged
ledger checks before retries. A native START defect was not reproduced.

Actual reconnect/restart and both transports' retry/duplicate protections passed.
Authenticated restart history preserves exactly 686,505 remaining ms across reload.
Encrypted off-host native snapshot, disposable 0.2.5 RESTORE, tamper/replay rejection
and exact restored holdings passed; temporary plaintext was removed. Operational
G3 is closed and TEST remains ready/enabled. See the
[current handoff](CURRENT_DEVELOPMENT_HANDOFF.md) for package identities, evidence
classes and rollback constraints. Earlier local-only/stopped boundaries below
are historical; G4, graphics implementation, Commander and Production remain deferred.

## Historical authorized scope and operational boundary

The owner authorized forensic preservation, a bounded local persistence repair,
permanent regressions, validation, separately identified packages and a local
commit. Publication, merge and activation require separate approval. PROVING
remains intentionally stopped on the preserved 0.2.4 TEST installation. G3
operational acceptance is incomplete; G4, Commander and Production stay deferred.

The hotfix branch starts at verified synchronized main
`df29fdcaa6a5888df74094f789e6edafe40e3e3c`, the normal PR #13 documentation merge.
Its native implementation comes from G3 main `19dda03c239fba810304de28822e7c3f56b237d2`.
Historical release `0.2.2` at `3a517042` and all earlier acceptance evidence retain
their original identities. This repair is a **0.2.5 TEST candidate**, not a new
accepted operational baseline.

## Observed defect

Ordinary flight damping can leave finite, nonzero subnormal velocities. The
snapshot writer retains them with 17 significant decimal digits, including the
observed `2.9643938750474793e-323`. Both the legacy commander (`H`) reader and the
owned-ship (`S`) reader called `std::stod`. On the verified toolchain, this throws
`std::out_of_range` for representable subnormals. Startup consequently fails with
`unable to load or securely migrate persistence: stod` after a successful save.
The same conversion pattern exists in the earlier 0.2.3 implementation.

The initial industrial ship loss was normal NPC combat following private
controller navigation errors. That interruption and authentication failures are
not passing acceptance, and are separate from this independently reproduced
persistence defect. No manufacturing, NPC, movement or economic rule is changed.

## Preservation

Before source changes, a root-owned, fixed-path, one-shot capture preserved the
stopped state, TLS material, invitation credentials, configuration and incident
evidence using CMS AES-256-GCM. No save record was edited or normalized. No sudo
policy was expanded, and the native-valid-backup gate was not weakened.

The archive is explicitly **forensic preservation of a known unloadable state**,
not a claim of native recovery success. Off-host ciphertext length/hash, authenticated
decryption, tamper rejection, every file hash and archive ownership/mode metadata
were verified. The disposable restored save is byte-exact; the original 0.2.4
binary reproduces its failure. Existing commanders, equipment, credentials,
inventories, progression and the dedicated industrial tester are preserved.

Owner-held `FORENSIC_CAPTURE_RECEIPT.json`, `FORENSIC_RESTORATION_RECEIPT.json` and
`ACTUAL_STATE_HOTFIX_RECEIPT.json` retain the exact custody and conservation proof.
Private paths, player records, verifiers, keys and ciphertext are excluded from
Git and packages. Preserve the complete matching 0.2.3 rollback chain.

## Narrow repair and compatibility

Both floating persistence readers share a full-consumption decimal
`std::from_chars` conversion. Representable finite subnormals and signed zero
retain their values; no range error is blindly suppressed and no valid subnormal
is replaced with zero. Reject malformed/partial strings, whitespace, hexadecimal
syntax, NaN, infinity, overflow and nonzero values that underflow to zero.
An optional single leading plus remains accepted. Legacy empty-field defaults
remain limited to their original `H` reader; required `S` numbers stay required.

The snapshot stream explicitly uses the classic locale and `max_digits10`.
For the supported IEEE double this remains the existing 17-digit representation.
Contextual ownership, ranges, capacities, framing, file permissions, locking,
atomic write/fsync, environment separation and authenticated recovery checks are
unchanged. Both affected persistence readers were inspected. Other server/shared
`stod` sites are bounded fixed-decimal wire readers; the client's acceptance-duration
parser is bounded to 1..3600 seconds. None reads these snapshots. Integer
inventory/industry persistence uses checked integer conversion.

No save schema or protocol change, migration or gameplay content is introduced.
The industrial persistence contract remains
`persistence-industry1-inventory2-admin1`. The `native-0.2.4` backup-envelope tag is
a retained compatibility discriminator, not the candidate package version;
renaming it would unnecessarily break existing G3 recovery checkpoints.
Server and matching client packages identify **0.2.5 TEST** with their own source
revision, manifests and hashes. Existing 0.2.4 artifacts are retained unchanged.

## Verification

The new native integration test first fails against the unchanged approved
0.2.4 binary on its first valid subnormal case, with the expected `stod` failure.
Focused repaired checks pass. Permanent coverage includes:

- Exact observed value, both subnormal signs, minimum nonzero double, signed
  zeros, ordinary finite values and independently sampled finite bit patterns.
- Bit-exact serialization/parsing, repeated cycles, locale independence,
  malformed/trailing data, non-finite values, overflow and unrepresentable underflow.
- Both `H` and `S` readers, unchanged-save rejection, actual server save/restart
  cycles over both transports, ordinary flight damping into subnormal values,
  native TEST snapshot/restore and replay rejection on disposable fixtures.
- The byte-exact actual failing state: repaired offline validation and three
  TLS-verified, ready/durable startup/save/reload cycles, with every original
  persistence record exact, including credentials and economic data.

Fresh coverage passed **59 distinct registered native checks**: 54 passed in the
TEST-channel run; five existing Production-policy fixtures correctly refused that
channel and passed after the harness was rebuilt with canonical STABLE settings.
This is combined coverage, not one uninterrupted 59-pass invocation. No restriction
was relaxed and the original failed attempt is retained. Canonical STABLE
ASan/UBSan with `ASAN_OPTIONS=detect_leaks=1` passed **40/40** checks.

The real SDL/core industry regression passed in **1,050.23 seconds**, enforcing the
unchanged 720 productive assembly seconds, mining/refining/components, purchased
copy exhaustion, one claim/fitting, 107 GSC debit and retained surplus. Both renderers
passed. Original/copy near-completion fixtures remain explicitly accelerated.
These are disposable local results, not completed PROVING acceptance.

Delivery also requires clean-source 0.2.5 TEST TGZ/DEB server/client packages,
manifest/binary identity, strict archive privacy/permissions, actual linkage,
disposable installation and final packaged runtime checks. Owner-held
`TEST_CANDIDATES.json` and `TEST_SHA256SUMS` seal their exact source and results;
do not substitute a rebuilt artifact or describe these candidates as activated.

## Historical publication and TEST recovery proposal

After validation, review the exact local commit, object/file publication manifest
and package identities. A future publication approval may publish only that
reviewed source/documentation branch through a PR. It does not upload forensic
evidence, ciphertext, runtime data or generated packages. Merge and activation
retain their own owner approval boundary.

For a separately approved TEST recovery window:

1. Verify TEST is stopped and all preservation receipts and matching rollback
   artifacts remain available. Compare the frozen active save with its forensic
   identity; obtain reconciliation if anything has changed.
2. Rehearse the approved corrected binary on a freshly authenticated disposable
   restoration. Require complete conservation and successful native validation,
   startup, graceful shutdown and reload. Do not edit the save or repeat G3 migration.
3. Stage exact approved server/client packages side by side. Review only the
   required TEST service/helper identity and digest updates; preserve TLS, private
   ingress, USB/Tailscale management, permissions and service limits.
4. Activate only under that approval. Validate the unchanged active G3 save with
   the corrected binary, reconnect the matching graphical client, and finish the
   outstanding full-duration industrial route, restart/replay and encrypted native
   backup/recovery acceptance. Account for existing tester progress explicitly.

A binary-only downgrade to 0.2.4 does **not** recover the failing save. Do not
normalize values or delete records to make it load. Pre-G3 rollback requires the
matching 0.2.3 binary/client and authenticated pre-G3 snapshot/configuration
together, while preserving all newer state and obtaining owner reconciliation
before discarding progress. See [G3 upgrade/recovery](G3_TEST_UPGRADE.md) and
[the shared handoff](CURRENT_DEVELOPMENT_HANDOFF.md).
