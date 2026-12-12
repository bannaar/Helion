# HELION current development handoff

## Current checkpoint: G4 candidate / one review PR — 2026-12-12

Latest owner authorization: finish the existing bounded G4 candidate, regressions,
documentation and one review PR. No merge or live TEST cutover in this resumption.
Preserve PROVING, operational clients, credentials, saves and the original private
checkout. Baseline verified remotely at resumption: `203a44517e9f3e25d6f66e849c34cc0fa6c419ee`;
branch `g4/pulse-laser-time-research`. No G4 publication existed at recovery.
Read [execution](G4_EXECUTION.md), [design](../design/G4_PULSE_LASER_RESEARCH.md)
and [migration](G4_MIGRATION.md) for candidate behavior, evidence and remaining gates.

Batch 14 is **NOT VERIFIED COMPLETE**. Earlier M9/closure reports are retained as
historical evidence and have not been independently reconciled into a current full
completion verdict. The Industrial Age overlay maps G4 research to Batch 16
prerequisites; G4 is a separately scoped slice, not Batch 14 completion. Batch 15
is **NOT AUTHORIZED** and has not been started here. No G5, Commander or Production.

The recovered missing-client runner completed 8/8 with exit 0. Earlier client and
server sanitizer invocations ended with SIGTERM/143; their successful segments
are retained, not described as uninterrupted passes. Revalidate final-source
required suites and inspect hosted results before calling the PR verified.
Local/hosted G4 graphical fixtures are explicitly accelerated. Normal-duration
first-level physical TEST acceptance remains pending for a later authorized upgrade.

Prepare private TEST maintenance tooling and exact-source packages for owner review;
never fabricate CI, authenticated backup/restore, migration rehearsal or root-owned
cutover receipts. Existing privileged owner-session availability is not a completed
cutover gate. Credential-backed screenshots stay disabled. Full client sanitizer
coverage remains inconclusive; existing art remains proposed prototype presentation.

## Historical checkpoint: Kepler scene/interface local visual review · 2026-12-10 UTC

Active continuation branch: `visual/kepler-scene-interface`. Sole starting point:
unpublished Driftjack prototype `d26cd19883259db9c7902e9587d88b0c56d349b1`, preserved
on `visual/driftjack-art-prototype`. Verified remote main remains `a5bece6` at
preflight. This milestone includes that unpublished dependency; no standalone
publication against main is implied.

Read [scene execution/results/limits](KEPLER_SCENE_PRESENTATION.md) and
[new asset provenance](../../art/prototypes/kepler-scene/README.md). One original
station and three asteroid masters came from separate text-only image generation;
no reference/archive image was supplied. The retained Driftjack and new art are
proposed prototypes, not canon/production admission. Existing bounded sprite
loading/fallback/cleanup is reused. B toggles grid in core flight, default off.
GSC/industry/module/slot/connection/activity labels are clearer; raw technical
IDs/diagnostics remain secondary. Outfitting has a larger unchanged ship preview.
No server/shared, wire/save/ID, geometry or industrial/economic change.

Final checks: 31/31 client regressions and 29 genuine before/after pairs PASS;
legacy text/binary SDL/TLS TEST transactions, six intentionally GSC-only legacy
fixture differences, private staged lookup and asset reproduction PASS. Independent
TEST server build PASS; its general suite 35/40 has five documented channel
assumptions, while STABLE server-only sanitizers 40 unique checks PASS across
retained segments. See the execution record for interrupted attempts and limits.
Fresh matching 305.041/305.037-second flights give p50 both 16.71ms, p95
18.77/17.01ms, p99 20.34/17.94ms and sampled peak RSS 97.69/93.39MiB. Candidate
texture storage is 530KiB nominal. Baseline completed before reconnection and only
the unfinished candidate ran afterward; source/binary hashes were unchanged.
Background process conditions may differ: no causal speedup/memory-reduction claim.
Validation records separate genuine min/native SDL/TLS gameplay from offline
fixtures and art previews. Paired 305-second flights are one comparison, not proof
of speedup. Client ASan/UBSan remains inconclusive; server-only checks do not
establish SDL client sanitizer coverage. Owner-held continuation contains exact
binary/source/diff/gallery/test/timing receipts and retained failed attempts.
Private locators/runtime keys/verifiers/saves do not belong in Git or exports.

**Stop for owner visual review after validated local commits.** No push/PR/merge,
deployment, installed-client/PROVING change, compiler/system upgrade, G4, Commander
or Production. Preserve accepted operational 0.2.5 TEST source `bd4e249`, original
private checkout, credentials/state/startup and every rollback/forensic chain.
Credential-backed screenshots remain disabled; all fresh worlds/accounts are
synthetic and local. Codex primary, Gemini priority fallback; no provider-specific
handoff or competing authority is introduced.

## Historical checkpoint: first in-game Driftjack art / local-only review · 2026-12-10 UTC

Main `a5bece6b98cdd175f76e54cab03be939a644d02b` normally merged compact-HUD PR #16,
with approved parent/head/tree verified and main run 122 PASS 60 native/40 configured
sanitizer checks/TGZ+DEB. These are baseline results, not prototype CI.
The active prototype branch is `visual/driftjack-art-prototype`.

The owner authorized one local Driftjack graphics prototype and related checks/
source/asset documentation, ending at a reviewed local commit. Read
[execution and results](DRIFTJACK_ART_PROTOTYPE.md) and
[asset provenance/authoring](../../art/prototypes/driftjack/README.md). One new
text-only generated source is proposed art, not canon or production approval.
Archive sheets were inspected privately but never copied/traced/supplied to
generation/admitted into Git. Runtime is an optional 128px BMP V4; old core geometry
is the missing/corrupt/oversized fallback. Other hulls and legacy keep their art.
No server/shared gameplay, collision, targeting, protocol/save, equipment or
monetary rule changed. The 37×37 visual quad preserves square pixels; this is not
a change to collision geometry. Existing input drives cosmetic thrust only.

Fresh evidence: eleven focused unit checks; five client/render regressions
including 60 core fixtures; actual TLS/SDL route with normal NPC damage and thrust/
turning; min/native captures; independent client/server builds; private staged
asset lookup; six identical legacy and two identical missing-core-art image pairs.
Paired 305s flights at 1366×768/core/IntelHD3000 passed; p95 17.40→17.39ms and peak
sampled RSS 92.06→92.58MiB. The baseline had a 210.6ms gap; causation is unverified.
Do not claim a robust speedup, a resolved legacy 118.5ms gap, GPU latency or client
ASan/UBSan coverage. Prior local compiler failures remain inconclusive; no new
compiler installation or client-sanitizer retry is part of this task.

**Next stop:** owner visual review of the bounded local commit/diff and genuine
before/after gallery. No push, PR, merge, deployment, installed-client or PROVING
access/restart/state changes. Keep accepted 0.2.5 TEST source `bd4e249`, matching
operational clients, credentials and rollback/forensic chains unchanged. Original
private checkout and sealed evidence are untouched. All new worlds/identities are
synthetic local TEST; credential-backed captures/export exclusions stay intact.
G4 and other art integration require separate authorization; Commander/Production
remain deferred. Recommend a bounded Kepler station study next, not implementation.
Codex primary; Gemini priority fallback. Owner-held continuation retains exact
binary/source/asset hashes, failed attempts, receipts and gallery; no private
locators, runtime keys/verifiers/saves or archive art belong in tracked documents.

## Historical checkpoint: compact core HUD / local-only review · 2026-12-09 UTC

G3 closure PR #15 merged normally at `ec9506b8c5b9607d24719524adb7cc29f58334ba`
from approved base `2f4da5c` and head `b2b95be`. Its tree equals the reviewed seven
files. Hosted main run 119 passed build, native tests, sanitizers and packaging.
The active feature branch `visual/compact-core-flight-hud` starts at this merge.

The owner authorized only the compact core flight HUD, relevant tests/docs and one
local commit. [HUD execution](COMPACT_CORE_HUD.md) is the bounded scope/evidence
record. H or DETAILS opens secondary information; H/CLOSE/Escape closes it. Primary
commands/shortcuts, station/inventory/fitting/industry access and legacy behavior
are retained. The new HUD is not deployed or an accepted operational release.

Fresh validation: ten affected unit checks, four client/renderer regressions,
60 corrected core fixtures and six identical legacy fixture pairs pass. Matching
305-second native-resolution flights passed; selected-target coverage fell from
69.39% to 23.34%, with final p95 18.64 ms and peak sampled RSS 92.14 MiB.
Optional local ASan/UBSan compilation is inconclusive because GCC 13 crashed in
unchanged shared files; no local sanitizer pass is claimed. Full method and
remaining timing limitations are in the HUD execution record.

**Next stop:** owner review of the final local HUD commit/diff and publication
proposal. Do not push/open a HUD PR, deploy or restart operational TEST. Keep the
accepted source `bd4e249` / 0.2.5 TEST, matching client, credentials, state, startup,
forensic evidence and all earlier rollback chains unchanged. G4 research values
remain proposed, with no G4, renderer replacement, artwork integration, Commander
or Production scope. Codex remains primary, Gemini priority fallback.

The original private checkout and sealed evidence were not modified. All fresh
HUD graphical work uses new synthetic loopback TEST worlds. Owner-held receipts
retain binary fingerprints, complete before/after captures, timings, interrupted
attempts and continuation details; private locators/keys/verifiers/runtime state
remain excluded from Git. Earlier G3 commissioning was reused, not repeated.

## Historical checkpoint: G3 closed PASS / operational 0.2.5 TEST · 2026-12-09 UTC

The owner-approved recovery and final physical acceptance passed at **15:38:15 UTC**,
57.58 minutes into the renewed 60-minute window. Main is
`2f4da5cf5d00f2811626952cc8ff9e67e004c3ee`; the installed binaries retain exact
source `bd4e2495243a7b725c261f54acc709ce85e83027`, **0.2.5 / TEST**. The original
0.2.4 migration, installed package/TLS checks, mining and single-copy purchase
were reused rather than repeated. No save hand-edit, new migration, resource grant,
recipe/timer/NPC change or further native code modification was made during recovery.

Actual graphical acceptance claimed eight refining batches and nine components,
then completed all **720 productive assembly seconds** and claimed exactly one
identified Pulse Laser, fitted to the existing `hardpoint.1`. The purchased copy
is exhausted. Final balance is **1,243 GSC**: 150 GSC normal repair plus 107 GSC
industrial expenditure from the original 1,500 GSC. Queued cancellation refunded
its exact fee/materials. Surplus remains **1 conductive metal, 2 glass, 2 ceramic,
3 silicon**; hull 92 and XP/reputation unchanged. Other commanders, names, ships,
equipment, holdings and progression match exactly. Assembly took **851.069 seconds
elapsed**, including a graceful restart and conservative bounded-clock stalls;
this is full-duration operational evidence, not an accelerated fixture.

During that restart, authenticated backup history records **686,505 ms before and
after reload**, proving no downtime credit. Actual graphical reconnect passed.
Text 2 and binary 1 checks before/after another graceful restart passed retained
claim/cancel retries, mismatched-ID rejection and fresh-ID duplicate-claim rejection,
with every redacted authoritative row unchanged. Ignored automation clicks during
UI refresh are preserved as failed attempts; bounded continuation captured the UI
and reconciled an unchanged ledger before retrying. No native START defect was
reproduced. Earlier disposable/hosted regressions remain separately identified
historical evidence and were not rerun.

Installed matching TEST tarballs (not the earlier 0.2.4 artifacts):

| Package | SHA-256 |
| --- | --- |
| `helion-server-0.2.5-TEST-Linux-x86_64.tar.gz` | `29b7d83e7c9677cb843c342fb40fe1fe50d66f5776a48455fc58d74a29a24eab` |
| `helion-client-0.2.5-TEST-Linux-x86_64.tar.gz` | `3e7aac3554609c01bee4936bde81ef8a8a5acb3f6348dc4e72d877c09df5f07a` |

Persistence remains `persistence-industry1-inventory2-admin1`, legacy 2 / binary 1.
Use the matching 0.2.5 client for typed holdings/industry; do not use an old client
for this route. `helion-test.service` is ready and boot-enabled with unchanged
TEST isolation, TLS identity verification, restricted ingress and 384/512 MiB
memory limits. The final recorded service peak was about 34 MiB. Use the existing
owner-held client launcher and verified Tailscale SSH route; no new connection,
credential or service configuration is needed.

The post-route encrypted off-host native snapshot and isolated matching-0.2.5
RESTORE passed authenticated decryption, manifest/checksum matching, tamper
rejection, exact restored holdings and restore replay rejection. Disposable
plaintext was removed. Private receipts `G3_CLOSURE_RECEIPT.json`,
`after-RESTORATION_RECEIPT.json`, `DOWNTIME_NO_CREDIT.json` and the owner-held
continuity checkpoint retain exact custody/configuration references; no private
locators, keys, verifiers or runtime records belong in tracked documentation.
Preserve the original frozen forensic capture and complete earlier rollback chain.
A pre-G3 rollback still needs **matching 0.2.3 binaries, snapshot and configuration**
together, stopped writes and owner reconciliation of newer progress; never load
G3 saves with an old binary or discard records to force compatibility.

**Next stop:** owner review of the local closure checkpoint for publication and G4
research/optimization/provenance proposals, alongside graphics/art planning.
Neither implementation is authorized. Preserve operational TEST; no automatic
upgrade/deployment or publication. Commander and Production remain deferred.
Codex primary, Gemini priority fallback; other agent provisioning deferred.
Earlier recovery-blocked and pre-publication sections below retain historical
meaning and are superseded for current status by this accepted checkpoint.

## Historical checkpoint: G3-HOTFIX-001 local hotfix / TEST intentionally stopped

The owner authorized a bounded persistence repair after G3 operational restart
failed on a saved finite subnormal velocity. The dedicated local branch
`hotfix/g3-persistence-numeric-roundtrip` starts at verified synchronized main
`df29fdcaa6a5888df74094f789e6edafe40e3e3c` (normal PR #13 documentation merge).
G3 implementation source remains `19dda03`; no later gameplay is authorized.

Read [G3-HOTFIX-001](G3_HOTFIX_001.md) for the incident, conservation, strict numeric
contract, tests and proposed recovery sequence. Authenticated encrypted off-host
forensic preservation passed before source edits; every restored file matches
its captured identity. The original 0.2.4 failure is reproduced on that disposable
restoration. Repaired validation and three TLS-verified native restart cycles
preserve every original persistence record, including credentials and economy.

Fresh verification covers 59 distinct native checks (54 TEST plus five corrected
canonical-STABLE policy reruns), 40/40 canonical ASan/UBSan checks, both renderers
and the full normal-duration industry regression in 1,050.23 seconds. The first
channel-mismatched attempt is retained separately. No operational G3 route is
claimed. Final clean-source package/installation/runtime receipts and exact hashes
are owner-held in `TEST_CANDIDATES.json` and `TEST_SHA256SUMS`.

The repair and matching client identify **0.2.5 TEST candidates**. The industrial
save/protocol formats and native recovery envelope compatibility are unchanged;
no offline migration or hand-edit of the frozen save is needed. Exact candidate
commit/package identities and private recovery references are owner-held.

**Stop boundary:** local validated commit and publication/TEST recovery proposals
only. Do not publish, merge or activate corrected packages without owner approval.
PROVING remains stopped on its preserved 0.2.4 installation/state; the last accepted
operational chain is 0.2.3. Preserve all commanders and both earlier rollback chains.
The actual G3 mining/manufacturing route, fitting, replay and post-G3 native recovery
are still outstanding on PROVING; disposable automated results do not close it.
A 0.2.4 binary cannot load the failing state. Any pre-G3 rollback requires matching
0.2.3 binaries plus snapshot/configuration and owner reconciliation of newer progress.

Private `FORENSIC_CAPTURE_RECEIPT.json`, `FORENSIC_RESTORATION_RECEIPT.json` and
`ACTUAL_STATE_HOTFIX_RECEIPT.json` record custody/conservation without exposing private
locators here. No credentials, runtime records, forensic material or generated
packages belong in Git. Codex primary, Gemini priority fallback; other agent
provisioning deferred. G4, Commander and Production remain deferred.

## Historical checkpoint: G3 accepted on main / TEST upgrade decision · 2026-12-08 UTC

The owner authorized normal merge of [PR #12](https://github.com/bannaar/Helion/pull/12).
Main is **`19dda03c239fba810304de28822e7c3f56b237d2`**, parents `86475d6` and exact
approved `b4ba6cbf32dd770088bd6296dc2529799ae3bee6`; tree
`1ddeeeebfc7d31a4214e8313ea093d1686cc0cf9` equals the reviewed G3 candidate.
The core checkout synchronized safely on `docs/g3-acceptance-test-upgrade`, with
original private checkout, G3 branch, other refs/stashes and recovery preserved.

Push [run 108](https://github.com/bannaar/Helion/actions/runs/48010190591) and PR
[run 109](https://github.com/bannaar/Helion/actions/runs/48010451008) each passed
**57/57 native**, **38/38 sanitizer** checks and TGZ/DEB packaging. Full logs were
inspected. Main [run 110](https://github.com/bannaar/Helion/actions/runs/48034146803) passed
57/57 native checks, 38/38 sanitizer checks and TGZ/DEB packaging on the exact merge.
No unaffected local tests or commissioning runs were repeated.

The final frozen-source hardware SDL route used normal extraction/refining/component
and all 720 productive assembly seconds, claimed/fitted one identified laser,
exhausted a purchased copy, debited 107 GSC and retained eight surplus units.
Its first ready observation was after 736.217 elapsed seconds; the full command
including client build took about 1,038 seconds. Hosted graphical runs also used
normal durations under software GL. Original/copy near-completion fixtures remain
accelerated, and the earlier interrupted wrapper remains an interruption, not a
pass. [G3 execution](G3_EXECUTION.md) preserves the evidence classes, corrected
SDL dependency-validator assumption, conservation, timing and recovery limits.

**Next stop: owner review of the local documentation checkpoint and exact-package
[G3 TEST upgrade proposal](G3_TEST_UPGRADE.md).** Local 0.2.4 TEST server/client
candidates identify merged main above; hashes and compatibility are in that plan.
They are not installed or accepted for operation. Explicit offline G3 migration,
matching 0.2.4 client, encrypted pre/post backups and isolated recovery precede
operational acceptance. Rollback requires the **0.2.3 binary/client and pre-G3
snapshot/configuration together**, with new progress preserved and reconciled.
See [migration/recovery](G3_MIGRATION.md).

Preserve the commissioned **0.2.3 TEST** service/state/TLS/startup and all G2
acceptance/rollback references below. No operational host was accessed for this
integration follow-up. No follow-up push/PR, G3 TEST upgrade, G4, Commander or
Production work is authorized. Codex primary; Gemini priority fallback;
Antigravity/OpenCode provisioning remains deferred. Earlier dated records retain
historical meaning.

## Historical accepted operational checkpoint: G2 TEST PASS · 2026-12-08 UTC

The owner accepted the recorded G2 TEST upgrade as **PASS**. Commissioning and
acceptance are complete; preserve the working 0.2.3 TEST environment and both
recovery chains. This section supersedes older proposed-upgrade/publication gates
below and dated status summaries elsewhere. No new operational checks were run
to record this acceptance.

Core main is `86475d67421e22c3037326474ff82595b22bbac9` after normal merge of
[PR #11](https://github.com/bannaar/Helion/pull/11); its seven-document tree matches
the approved checkpoint. Previously inspected main
[run 107](https://github.com/bannaar/Helion/actions/runs/47942012382) passed
50 native checks, 34 sanitizer checks and TGZ/DEB packaging. Those results are
reused, not newly executed. The installed binaries identify the G2 implementation
source below, not this later documentation revision.

### Accepted installed TEST identities

Both portable packages are **0.2.3 / TEST / Release / GNU 13.3 / Linux x86-64**,
clean source `73181326d68800d27cd944dd2e5f38e9f37a3a9a`, source digest
`6f944b9604565e175fc5e221fc8c542951ed9669ff02259676ecfaeede338d46`.

| Installed component | Approved tarball SHA-256 | Installed executable SHA-256 |
| --- | --- | --- |
| `helion-server-0.2.3-TEST-Linux-x86_64.tar.gz` | `136d0c0fc2875c40470f85b24b5a6a72fc4b3f16212cb3158f6bc4d770974af2` | `8e6871001d80f6e2533714447918bcddd412a009760c62587c40ad4509da68e4` |
| `helion-client-0.2.3-TEST-Linux-x86_64.tar.gz` | `8eef07d3c9720a4806fa99b26900dc6e104d81e30e881300146ef3d92bf4dd64` | `aa8f6b1b51cc613ed1cb4cce176d571c551de43b0456da1063ffde0e2c2c3f27` |

The dedicated `helion-test.service` is accepted active, ready, durable and
boot-enabled, with explicit TEST/production-like policy. Server/client are staged
side by side at the prefixes in the [upgrade plan](G2_TEST_UPGRADE.md), using
independent G2 state. Existing TLS identities, restricted ingress, USB/Tailscale
management, startup gates, service identity and memory limits were preserved.
No new reboot or load test was performed; prior First Light boot evidence is reused.

Migration on disposable state and the staged copy conserved two existing
commanders, two ships and six equipment assets. All six were fitted; there were
**no spare relocations**. Existing ship names, identities, quantities, balances
and progression survived. Exact preimage preservation, repeated-apply identity
stability and live inventory equivalence to rehearsal passed. Actual graphical
login, storage, fitting, retained ore, explicit sale, fresh First Ore, reconnect
and graceful restart passed. Both transports rejected duplicate sale/mission
benefits across restart. Receipt-window eviction evidence was reused from G2 CI.

### Recovery and compatibility boundary

The owner-held `UPGRADE_ACCEPTANCE_RECEIPT.json` records installed identities,
results and timing; `G2_TEST_OPERATIONS.md` records current launch, administration,
scoped privileges, rollback and custody. Its associated `before-transfer.json`,
`before-RESTORATION_RECEIPT.json`, `after-transfer.json` and
`after-RESTORATION_RECEIPT.json` reference the separate encrypted pre-upgrade and
G2 checkpoints. Off-host retrieval, authentication and disposable restoration
passed with matching binaries. The G2 native SNAPSHOT/RESTORE rehearsal restored
disposable holdings exactly and rejected replay; active TEST was never restored.
Private locations, player data, credentials and keys remain outside tracked docs.

Use the **matching 0.2.3 G2 client** for storage, individual assets and explicit
ore sales. Save compatibility is `persistence-inventory2-admin1`, inventory schema 2;
older loaders reject it. Keep the commissioned 0.2.2 binaries, pre-upgrade state,
configuration and encrypted backup chain. Rollback requires stopped writes and
the matching old binary/client and old snapshot; never load G2 state with 0.2.2,
strip records or silently discard subsequent progress. See
[matching-binary rollback](G2_TEST_UPGRADE.md#matching-binary-rollback).
Historical accepted Batch 14 release `0.2.2` at `3a517042` retains its identity.

The former G3 decision-review stop is superseded by the explicit G3 authorization
above. Preserve these accepted installed identities and private receipt references;
no future development build is automatically deployed over working TEST.

## Historical checkpoint: G2 accepted on main / TEST upgrade proposed · 2026-12-07

The owner accepted G2 implementation and authorized normal merge of [PR #10](https://github.com/bannaar/Helion/pull/10).
Main is **`73181326d68800d27cd944dd2e5f38e9f37a3a9a`**, parents `e1cdf1e` and approved
`1cd8138`, with exactly the reviewed G2 tree. Immediately before merge, the head,
base, all checks and absence of new review feedback were verified. Existing
branches/public history remain. [G2 execution](G2_EXECUTION.md) records details.

Main [CI run 104](https://github.com/bannaar/Helion/actions/runs/47903840677) passed
50 native checks, 34 ASan/UBSan checks and TGZ/DEB packaging; all steps and full logs
were inspected on the exact merge revision. Prior push/PR and local evidence is
reused. No unaffected local regression, general audit or commissioning was repeated.
The core checkout safely fast-forwarded to synchronized main. This isolated local
documentation checkpoint records acceptance and the [TEST-upgrade proposal](G2_TEST_UPGRADE.md);
its publication remains subject to owner review.

**Next stop: owner review of this documentation checkpoint for publication.**
The exact-package G2 TEST-upgrade proposal needs separate execution authorization.
The 0.2.3 Release TEST server/client tarballs are local, verified candidates from
clean merged main; their hashes and matching-binary rollback requirements are in
that proposal. No upgrade, state migration, credential access or service change
has been performed. Preserve the working Compaq 0.2.2 TEST installation, active
state, automatic startup, packages and backups. Candidate build identity is
distinct from historical accepted release `3a517042` and commissioned G1 TEST
source `e1cdf1e`.

Do not execute the upgrade without separate authorization or automatically deploy
development artifacts. Commander, G3+, later batches and Production remain deferred.
Original private checkout/refs/stashes/recovery and untracked tooling remain
preserved. Codex stays primary, Gemini priority fallback; other agent provisioning
is deferred. Owner-only package/evidence locators and credentials remain outside
GitHub. Earlier dated scope statements below are historical.

## Historical pre-merge checkpoint: G2 complete locally / publication review · 2026-12-07

The owner accepted First Light closure and authorized G2 dependencies 1–4 with all
six concrete defaults through implementation, validation and a local commit.
Counted resources, equipment identities, private station storage, physical fitting,
retained ore/explicit sales and versioned offline migration/recovery are implemented
on `g2/inventory-fitting-foundation`. [G2 execution](G2_EXECUTION.md) records the
results and limitations; [migration/recovery](G2_MIGRATION.md) gives commands,
all eight hull mappings, relocation reporting and the matching-binary rollback rule.

Full Debug 50/50, the final affected UI/integration checks, all 34 distinct server
sanitizer checks, 33 Release checks and six local TGZ/DEB package checks passed.
Both real renderers and transports were exercised locally. Interrupted failures
are retained separately, never counted as passed tests. Exact commit/manifests,
private recovery checkpoint and final identity receipts are owner-held; do not
upload evidence, packages, runtime data, keys, verifiers or workstation details.
These are the previously recorded implementation results, reused for this review.

Publication was authorized for exact `9e2a8f13f6b8b1462441da5ab34fcc700c649209`.
The requested replay-window review found a missing post-restart eviction assertion;
a test/documentation-only follow-up now verifies it over both transports and two
restarts, passing against the existing Release and ASan/UBSan executables. Runtime
source is unchanged. The owner explicitly required a revised candidate to return
for approval before pushing if a correction commit was necessary. Accordingly,
publication remains stopped; no PR or hosted G2 CI has been started.

**Next stop: owner review of the local G2 commit and complete proposed PR range.**
Main was revalidated at `e1cdf1e`; two local documentation ancestors `45bf4fd`
and `aab17218` are also included by ancestry. The new follow-up is outside the
exact-head publication approval; merge and operational upgrade remain unauthorized.
Preserve the commissioned 0.2.2 TEST binaries/state/backups,
original private checkout and recovery evidence. G2's local 0.2.3 candidate does
not redefine historical accepted release `3a517042`. G3+, recipes/refining/blueprints,
Production and later batches remain excluded. Commander stays deferred. Codex is
primary; Gemini is the priority fallback, with other provisioning deferred.
Earlier paused/proposal sections below are historical and do not override this
checkpoint. First Light's accepted operational handoff is preserved below.

## Historical checkpoint: First Light closed / G2 paused · 2026-12-07 UTC

**Operation First Light is closed after physical unattended reboot acceptance.**
The owner authorized isolated TEST installation, functional commissioning and then
headless boot acceptance. One coordinated reboot returned Tailscale SSH without
a local login. `helion-test.service` started automatically, ready and durable,
with zero automatic restarts. LightDM stayed inactive; no local seat, Xorg or
XFCE session was present. The actual FORGE graphical client authenticated over
verified TLS; commander/ship state, 1480 credits and one food survived unchanged.
Earlier CREATE, bounded purchase, reconnect, graceful restart and disposable native
recovery evidence is retained, not represented as newly rerun regression testing.

Installed native version is **0.2.2, TEST**, source
`e1cdf1e60614b87688003ded5798402bea7bae7d`: server under `/opt/helion-test`,
client under `/opt/helion-client-test`, independent protected state under
`/srv/helion-test`. Exact approved tarball, binary and build-manifest identities
remain in the owner-held commissioning receipts. These TEST builds do not
reidentify historical accepted release `3a517042` or its packages.

Boot defaults to `multi-user.target`. NetworkManager, Tailscale, SMART/sysstat and
time synchronization are enabled independently of a desktop login. The existing
root-protected USB system connection was verified and preserved unchanged; USB
remains the uplink and onboard b43 remains available without a route change.
The TEST unit requires its mounts, Tailscale and restricted firewall, with a
60-second USB/private-IPv4/synchronized-clock gate, 90-second start timeout,
15-second retry and five-start limit per ten minutes. The corrected gate operates
within the original restricted address families; TLS and sandboxing remain intact.
Native launch arguments, TEST economy/admission policy and ingress are unchanged.

Existing LZ4 zram/resident cap, disk swap priorities, lid/idle policy and memory
tuning survived unchanged. Service limits remain 384 MiB high / 512 MiB maximum;
the short postboot client check peaked near 43.3 MiB without pressure-limit or OOM
events. Journals remain bounded; per-service journal rate limiting is configured.
Durable native audit records were preserved. This is not capacity/load acceptance.
One failed transient remote-login scope (`Result=resources`) remains recorded;
required services and subsequent SSH sessions passed. No disk scan was repeated.

For administration and client launch, substitute the **private owner-held** route
and numeric TEST IPv4 below; these are placeholders, not operational endpoints.
Keep passwords in the masked client field and retain certificate verification:

```sh
tailscale ssh MANAGEMENT_USER@PROVING_TAILSCALE_IP sudo -n /usr/local/sbin/helion-firstlight status
/opt/helion-client-test/usr/bin/helion_client PROVING_TAILSCALE_IP 4242 --ca /opt/helion-client-test/proving-server.crt --renderer core
```

The same fixed helper's `restart-service` action performs a graceful TEST restart;
`helion-boot-maint status` reports boot/monitoring checks. Scoped sudo remains
fixed-operation only; FORGE's sudo policy is unchanged. For owner-directed desktop
recovery, `sudo systemctl start lightdm.service` starts the preserved login screen;
`sudo systemctl set-default graphical.target` restores graphical boot. To revoke
automatic TEST startup, `sudo systemctl disable helion-test.service` leaves the
currently running service intact. Full unit/configuration rollback and privilege
revocation instructions are in the private operational checkpoint; do not replace
either reviewed unit copy or restore active state without following that procedure.

Encrypted before/configured/final configuration and TEST-state checkpoints were
copied off-host, independently checksum-matched and authenticated; all archived
file hashes, ownership, permissions and links were verified in memory. The earlier
passed native disposable restore/replay-rejection rehearsal is reused. Private
keys, network credentials, runtime records and backup locators remain owner-held,
outside Git. The used replacement disk retains historical temperature/timeout
cautions despite passing current SMART status; the machine remains mains-only.

**Stop boundary:** preserve the running TEST environment. G2 remains paused;
Commander remains deferred. Shakedown, further gameplay implementation, Production
and publication of this handoff require separate owner authorization. Codex is
primary and Gemini the priority fallback; other agent provisioning remains deferred.
Earlier dated sections below are historical scope/evidence, superseded here only
for the explicitly authorized First Light work.

## Historical pre-First Light scope: PROVING preparation / G2 paused · 2026-12-06

**G2 is paused.** The owner prioritized PROVING OS/runtime preparation and authorized
routine diagnostic packages and reversible configuration using Tailscale SSH with
owner-entered sudo. Debian 13/x86-64 Compaq hardware, runtime ABI compatibility,
SMART/short self-test and the working USB uplink were inspected. b43 firmware is
installed and the onboard adapter enumerates, deliberately unmanaged. Power/lid,
bounded journals, zram, SMART/sysstat monitoring and empty protected TEST paths
are prepared. Only the four owner-approved printing units were disabled; GUI,
networking and recovery access remain. Fresh SSH checks passed after changes.

No HELION operational install, credentials, service activation, reboot or uplink
handoff occurred. Matching TEST-only server/client candidates from main `e1cdf1e`
were built privately for owner review, without redefining accepted release 0.2.2.
The exact hashes, private endpoint, configuration backups, disk-history cautions
and First Light connection/persistence/restart proposal are owner-held evidence.
Next gate is explicit **Operation First Light** approval, not G2 implementation.
Commander remains deferred. Earlier G1/G2 planning sections below are provenance;
this scope update controls the active priority. No new publication is authorized.

## Historical goal: G1 closure / G2 decision review · 2026-12-05

G1 is complete on main after the owner-authorized normal merge of
[PR #9](https://github.com/bannaar/Helion/pull/9). Result:
`e1cdf1e60614b87688003ded5798402bea7bae7d`, parents `fcbe9bd` and `0d281a5`, tree
`526c1bdcb7658f27ab8f5473f2ba04c674394f30` (464 files). The approved G1 branch
remains at `0d281a5002f11532013d779b3a957e245921ee83`; all 14 remote branches remain.
Push/PR runs 99/100 passed 47 native tests, 32 ASan/UBSan tests and packaging each.
Main run 101 passed the same 47 native/32 sanitizer tests and TGZ/DEB packaging
on the exact merge revision; both jobs and logs were inspected.
[G1 execution](G1_EXECUTION.md) records evidence. Existing local results are
reused; no unaffected local tests were rerun.

The clean core checkout was safely fast-forwarded to synchronized main. The
current local documentation branch is `docs/g1-completion-g2-scope`, based on
that main revision. This follow-up records completion and prepares G2 decisions;
its publication is not authorized. Original private checkout, G1 branch, refs,
stashes, worktrees, recovery and accepted 0.2.2 release evidence remain preserved.
The accepted native release is still `3a517042`; G1/CI packages do not redefine it.

**Next gate: owner disposition of the [G2 scope and decisions](../design/INDUSTRIAL_AGE.md#g2-scope-and-decisions-for-owner-review),
then a separate explicit implementation authorization.** G2 covers only existing
item definitions, counted resources/individual equipment assets, station ownership,
physical fitting, ore retention/explicit sale and native migration (dependencies
1–4). Recipes, refining, blueprints, jobs and career ranks remain later work.
No G2 code, migration or test implementation is authorized by this checkpoint.
Batch 15/16, First Light, Shakedown execution and Production remain gated.

Commander remains deferred. Gemini is the priority fallback; Antigravity/OpenCode
provisioning is deferred. Compaq preparation is independent and waits for the
working SSH alias before authorized read-only preflight. Deployment requires
separate First Light approval. Earlier sections are dated provenance and do not
override this scope.

## Deferred Commander checkpoint

**Commander is deferred, not completed, and is not a current Nexus acceptance
gate.** Preserve its repository and local repair `2d6d598`, tests, documentation
and recovery evidence. Prior exact-dependency JVM tests and the completed
synthetic native TLS PROFILE/wrong-SAN smoke remain recorded evidence; they do
not establish Android build/device completion. Additional negative-case JVM
experiments are incomplete and retained for later review. Android/CA onboarding,
APK/device validation and publication are future work requiring a later owner
resumption. Stop further Commander work and dependency downloads now. Preserve
all existing native companion protocol/server functionality without removal.

Codex stays primary; Gemini CLI is the priority fallback. Antigravity and OpenCode
provisioning are deferred. No secondary agent was activated.
Earlier sections below preserve prior checkpoint status, not current authorization.

## Operation Nexus v1.2 · 2026-12-05

NEXUS-PUB-001 published the exact sanitized checkpoint
`14f5db77d1b1dac5b59d2ad787807c5a234c3d0f` on `nexus/public-sync-v1.1`,
with sole parent `a3c7802d42185d2e4dd6954791884eab56b6a0da`.
All 459 public files match the approved manifest. Main and existing remote branches
were not changed. The eleven original private commits and recovery evidence remain
private and preserved. The public checkpoint represents equivalent native source,
with reviewed documentation redactions; it does not reidentify accepted packages.

[Actions run 92](https://github.com/bannaar/Helion/actions/runs/47504100122)
failed in both jobs: OpenSSL rejected the expired test certificate's negative
validity duration. Local integration replaces that fixture with ordered dates in
the past. The published commit remains unchanged. Local verification does not
establish a passing public CI run for this repair.

Current assignment is local Nexus consolidation and readiness, plus the scoped
Commander PROFILE parser repair. Read-only PROVING preflight is authorized only
after owner-confirmed SSH connectivity and verified alias. Operation First Light,
TEST installation/activation, Shakedown execution, Batch 15, Batch 16, new gameplay
and further publication are not authorized. Main integration requires review.
Alpha Readiness remains the operational envelope; G1–G12 remain proposed engineering
assignments. [Nexus execution record](NEXUS_EXECUTION.md) controls this checkpoint.

The G0-C section below is retained as dated closure provenance; its no-publication
boundary was superseded only for the exact NEXUS-PUB-001 candidate.

## G0-C owner-accepted planning closure · 2026-12-04

G0 baseline audit is complete. The owner accepted G0-R planning reconciliation and the passed G0-R1 corrective repair, closing the Industrial Age planning checkpoint. G0-C authorizes final documentation validation and one local Git checkpoint containing the seven reviewed paths. The [decision register and G1–G3 scopes](../design/INDUSTRIAL_AGE.md), [roadmap](HELION_ROADMAP.md) and [Compaq TEST procedure](../compaq610-server-elitebook-client.md) remain planning references. Alpha Readiness remains the selected next operational milestone. AR-01 awaits separate execution authorization, and G1–G12 remain proposed engineering assignments. Batch 15, Batch 16, physical deployment and publication remain unauthorized. Stop after the local documentation checkpoint for owner review. Existing native release acceptance evidence retains its recorded identity and results; this documentation commit identifies no new native release.

At entry, branch `batch14/implementation-v0.11` was at documentation HEAD `d368f0bd9eceacdb4aeee09fee9adacdfcb64c76`, with clean tracked files and index, pre-existing untracked `.agents/` and `plugins/`, two stashes and the retained M8 worktree entry. The owner independently observed the GitHub branch at `a3c7802` and could not retrieve the newer local documentation or accepted release revisions there. The cached upstream agrees and trails local HEAD by ten commits. No remote refresh or reconciliation was performed. Use the release identity below for existing artifacts.

Shared handoff for **Codex CLI, Gemini CLI, Google Antigravity and OpenCode**.
Official priority is Codex, Gemini, Antigravity, then OpenCode. The retained
2026-12-01 closure directive is historical; the Nexus section above is current. This is the single current engineering handoff;
historical goals/control bundles remain provenance. Latest explicit owner
authorization always controls scope. Canon remains
[DraftComp8](../lore/HELION_World_Bible_draftcomp8.txt) and
[sync v0.21](../lore/HELION_CANON_CHANGELOG_AI_SYNC_v0.21.txt); source/tests and
[execution evidence](BATCH14_EXECUTION.md) establish implementation truth.

## Historical Batch 14 status and release identity · 2026-12-01

**Batch 14 engineering acceptance complete; M9 PASSED.** The owner accepted the
supplemental independent encrypted recovery checkpoint. Alpha Readiness is the
selected next milestone, planning only. AR-01 hardware preflight is proposed,
NOT RUN. Alpha Readiness implementation and Batch 15 are unauthorized.

| Accepted release field | Value |
| --- | --- |
| Branch | `batch14/implementation-v0.11` |
| Native version | `0.2.2` |
| Release revision | `3a517042e03546cc202740dcf2b6fa59fce696bd` |
| Release tree | `deadc4a11709a609bbac8fae663b4e7f957e0e5a` |
| Source SHA-256 | `ca91908a78ba55297cb4ccab73d1f62e6f227fca09de80f30e5af32eb7ea0fa7` |

A later documentation-only commit records closure. It does not identify the
existing 0.2.2 executables or packages. Documentation contributes to future source
digests; never relabel accepted artifacts as builds from the documentation HEAD.
The exact closure commit and private recovery locators are in the separate
owner-held local handoff. No source/version/protocol/persistence bump is implied.

## Verified capabilities and evidence

The native C++17 dedicated TLS server is authoritative; the SDL2/OpenGL client
requests actions and renders server state. The browser is legacy reference.
Verified capabilities include secure accounts, bounded binary/legacy protocols,
TLS 1.2+ with server identity checks, transactional gameplay, galaxy/commander
persistence, slow-client isolation, response ordering, TEST/Production separation,
corrupt-state rejection and operational health/shutdown/recovery behavior.

Accepted exact-revision evidence covers six native builds, 184 regression
invocations, 16 identity checks, eight packages, sanitizers, split installation,
TEST rehearsal, both reconstructed comparison-fixture upgrades/rollbacks and
twelve installed hardware graphical journeys with 156 nonblank checkpoints.
Direct A-left/D-right steering during forward movement, focus-loss handling and
absence of stale input replay passed. The 120.009-second hardware soak rendered
7,182 frames, completed 12 cycles, grew RSS by 656 KiB and reported zero
GL/render/SDL/disconnect errors. Legacy protocol and legacy renderer are separate
accepted gates.
See [final acceptance](BATCH14_FINAL_ACCEPTANCE.md) for the full matrix and limits.
Do not repeat accepted operations without an evidence-integrity problem or a
separately approved new validation target.

## Recovery and private handoff

Both independent owner-controlled encrypted checkpoints passed retrieval,
authenticated decryption and isolated restoration. The accepted-branch supplement
verified 855 files, 44 commits and 1,349 objects without the original R1C archive.
Evidence seals cover 387/241 entries and the linked baseline 212 entries. Original
failed/interrupted attempts remain preserved. The specifically approved temporary
supplemental recovery workspace/helper were removed after safety checks; no secure
erasure claim is made. Durable ciphertexts, original evidence and receipts remain.

Use logical evidence sets M9-GRAPHICAL, M9-PORTABILITY, M9-BASELINE, R1C and
BATCH14-SUPPLEMENT. Resolve them through the private local handoff supplied by
the owner. Do not commit private locations, cloud object IDs, workstation paths,
encryption secrets or sensitive receipts. Keep any new documentation recovery
supplement separate from the accepted encrypted release checkpoint.

## Remaining limitations and decisions

- Physical Compaq OS/architecture/runtime compatibility, installed service and
  secure LAN path remain unverified. See the [two-machine guide](../compaq610-server-elitebook-client.md).
- Another physical client/tester is needed for physical multiplayer acceptance.
- M7/M8 comparison packages are reconstructed source fixtures, not original releases.
- The original graphical SIGTERM sender remains unresolved; partial frames are
  excluded. The original direct-steering numeric assertion sample was not logged;
  the controlled replacement passed using ordered observations. First failures
  and resolved bookkeeping/transfer diagnostics remain in private evidence.
- Full launcher/update distribution, signed public delivery, destructive
  Production restore, atomic package/state rollback and broader capacity remain
  outside the accepted scope. Existing abuse/replay limits remain documented in
  [final acceptance](BATCH14_FINAL_ACCEPTANCE.md).
- Project licensing, contributor/template/content rights, third-party notices,
  publication and visibility require owner decisions. Previously observed public
  history and generated legacy output require bounded publication review.

## Historical G0-C authorization boundary and next proposal

Stop after documentation closure and its local recovery supplement. Explicitly
defer GitHub synchronization while publication/licensing/visibility decisions
remain unresolved. No push, merge, visibility/license changes, history rewriting,
dependency/system upgrades, deployment, artwork/audio integration, interference
with REFORGE, Alpha implementation or Batch 15 work is authorized.

Proposed next assignment: separately authorize **AR-01 read-only hardware
preflight**, as bounded in [ALPHA_READINESS.md](ALPHA_READINESS.md#ar-01-proposed-hardware-preflight).
Collect compatibility/resource observations and a proposed installation plan;
do not install, change services or provision operational credentials during AR-01.

## Universal agent resume procedure

Read root AGENTS.md, this handoff, project state, roadmap and NEXUS_EXECUTION.md.
Revalidate the selected isolated checkout, HEAD, index and working tree; compare
with the owner-held synchronization receipt. Preserve the original development
checkout. Resume only unfinished authorized gates. Report passing, failing and
unverified evidence separately. Do not transfer private audit material into Git.
Stop for review before publishing local integration or Commander commits and
before First Light. A change of AI provider does not expand authorization.
