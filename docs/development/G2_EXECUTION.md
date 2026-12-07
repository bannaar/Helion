# G2 inventory, retained ore and physical fitting

## Current acceptance and boundary

The owner accepted G2 dependencies 1–4 and authorized normal merge of PR #10.
Implementation acceptance is recorded below. All six defaults remain binding.
The current follow-up records acceptance/handoff and proposes a TEST upgrade only;
no installation, active migration, deployment, Production or G3+ work is authorized.
Preserve First Light's current 0.2.2 TEST installation/state/packages/backups.
Commander remains deferred. Local documentation publication requires owner review.

## Main merge and hosted acceptance · 2026-12-07

[PR #10](https://github.com/bannaar/Helion/pull/10) normally merged exact approved
`1cd813846ce2f6d573a60402db39dbfbf33dcdcb` into expected main `e1cdf1e`, producing
**`73181326d68800d27cd944dd2e5f38e9f37a3a9a`**. Parents are `e1cdf1e` and `1cd8138`;
tree `e98c1f2cc6aa1ef2a4eb9bfd3a36cea56bb8b3d1` equals the reviewed G2 source.
The four commits/55 changed paths and public tree were already verified against
the approved manifest. Immediately before merge, all four push/PR jobs passed;
there were no new reviews, unresolved threads or conversation comments. Normal
merge and disabled automatic branch deletion preserved existing public branches.

Main [run 104](https://github.com/bannaar/Helion/actions/runs/47903840677) passed
build-test job `146923388110` (50 native checks and TGZ/DEB packaging) and sanitizers
job `146923389089` (34 ASan/UBSan checks). Both full logs checked out exact main
`73181326d68800d27cd944dd2e5f38e9f37a3a9a`; every required step and all 84 test
invocations passed, with no sanitizer diagnostics. Push run 102 and PR run 103
also passed 50 native/34 sanitizer checks and packaging each. PR's synthetic merge
`ad80c14` had the same source tree. Run 104 is the recorded post-merge hosted
evidence; saved results are reused here, not represented as newly run regression.
The main run appeared after earlier empty listings; the delivery/listing delay's
cause was not established and is not a HELION test failure. No CI retry was needed.

The clean core checkout safely fast-forwarded to main. Existing G2/original refs,
stashes, private checkout, untracked tooling and recovery evidence remain intact.
A separate local documentation branch records acceptance and the
[exact-package TEST proposal](G2_TEST_UPGRADE.md). New local 0.2.3 Release TEST
server/client tarballs were built from clean main and checked for archive/privacy,
identity, dependencies and TEST channel rejection of Production. These are
uninstalled candidates. Their identities remain pinned to main; later documentation
commits do not relabel them. Historical accepted 0.2.2 at `3a517042` and the
commissioned G1 TEST binaries at `e1cdf1e` remain unchanged.

The following earlier execution/authorization sections retain their historical
meaning. Next stop is owner review of the documentation and TEST-upgrade proposal;
no upgrade or later industrial implementation follows automatically.

| Approved decision | Binding scope |
| --- | --- |
| Units | Ore/food/parts and each loose module cost one cargo unit; fitted modules cost no cargo. Existing capacities/statistics/prices unchanged. |
| Storage | Free commander-private storage at each existing station; docked access only; 10,000 cargo units per station and 256 equipment assets per commander. Legacy spares move to their ship's valid recorded station, including undocked/zero-cargo ships, with an itemized relocation report. Conflict or overflow stops conversion before state writes. |
| Fitting | Engine to thrusters, mining to optional.1, defense to optional.2, weapon to hardpoint.1. Validate actual slots for all eight hulls; Mule gains no hardpoint. Additional weapons have distinct instances but only the primary fires; no new stacking/DPS rules. |
| Ore/missions | Docking retains ore. Explicit quantity/all sale at existing Kepler/Cinder buyers, unchanged prices/budgets and 5 XP per ore. A qualifying Kepler sale after acceptance/mining records First Ore delivery; existing turn-in grants 250 GSC/25 XP and unchanged reputation once, without another ore charge/payment. Preserve legacy earned turn-in eligibility without retroactive sales. |
| Clients | Existing text/binary paths and unambiguous old commands remain supported. Asset/slot operations require G2 commands; ambiguous old fitting writes require an update. Docking never silently sells ore. |
| Persistence | Explicit versioned native schema, opt-in offline migration on disposable copies first, deterministic import and durable identity/operation allocation. Matching binary plus stopped-write pre-migration snapshot for rollback; no automatic downgrade of subsequent activity. Preserve native locks/atomic save and security/environment isolation. |

## Historical publication verification follow-up · 2026-12-07

The owner authorized publication of exact `9e2a8f13f6b8b1462441da5ab34fcc700c649209`,
with a specific stop if verification required a correction commit. Its three
commits, 55 changed paths and 81 additional objects matched the sealed manifest;
the earlier documentation commits contained no private operational credentials or
recovery material. Public visibility and expected remote main `e1cdf1e` matched;
the proposed remote G2 branch did not exist at this check.

Existing tests covered eviction before shutdown and retained replay after restart,
but did not directly retry evicted requests after restart. A focused integration
extension now reloads an evicted window twice, over text and binary TLS: sequences
1/10/12 reject, the retained 13/140 boundaries return their original results,
changed payloads reject, and canonical holdings, receipts, allocation counters,
resources, credits, XP and reputation remain unchanged. It passed using the
previously validated Release and ASan/UBSan server executables. No runtime source
changed; broader implementation/build/package evidence below is reused.

The follow-up changes only this record, the handoff, retry documentation and the
integration test. **The revised local candidate needs owner approval before any
push or PR creation.** No publication or hosted G2 CI result is claimed.

## Takeover checkpoint

Branch `g2/inventory-fitting-foundation`, parent `aab17218`. Initial index empty;
unfinished source/tests/UI edits and the accepted First Light handoff were preserved
in a private independently hash-verified archive plus Git HEAD bundle before repair.
No prior changes were discarded. No build/test/edit process was still running.

The last retained integration traceback asserted that a migration fixture produced
a spare-relocation report, but all unique legacy module definitions were fitted.
An explicit legacy spare was added before interruption; its rerun was pending.
The UI edit script had already changed controls/header/input but not response
parsing/rendering. The first fresh takeover build failed because new UI controls
were absent from the exhaustive control-name switch. These failures are retained;
interrupted/failed work is not counted as validation.

## Implementation checkpoint

The shared inventory registry covers the existing three resources and seven module
IDs. Canonical assets have exactly one owner/location; old loadout fields are
compatibility projections. The native server serializes every mutation with the
existing state lock, validates the full candidate, and commits holdings, balances,
market changes, identity allocation and operation receipt atomically. Pre-commit
failures restore the before-image; uncertain post-rename durability fails readiness.
The last 128 successful operation receipts persist, and expired sequences never
become new writes. Native TEST recovery/reset retains consumed sequences and
identity high-water marks; holdings remain a point-in-time recovery.

The core client supplies resource sale, storage, asset pages and physical fitting.
The compatibility renderer uses its existing console over the same verified TLS
commands. The new capability is advertised, so a new client does not automatically
query an older server for inventory. Text v2/binary v1 framing, compatibility IDs,
player-selected names, hull statistics and prices remain unchanged. No second
weapon damage or new stacking rules were introduced.

The candidate version is **0.2.3**, persistence `persistence-inventory2-admin1`,
TEST snapshot `native-inventory2-admin1`. This does not replace the historical
accepted 0.2.2 revision `3a517042` or the commissioned G1 TEST binaries at `e1cdf1e`.
See [migration, hull mapping and recovery](G2_MIGRATION.md) before considering any
upgrade. Python test bytecode remains preserved locally and is excluded from Git.

## Fresh verification

| Requirement | Direct evidence | Result |
| --- | --- | --- |
| Units, capacities, all hull addresses | Shared inventory tests enumerate all eight real hulls/seven definitions; cargo/storage/asset limits and invalid positions reject | PASS |
| Identity, retries, races, failed persistence | Concurrent text/binary same-account requests, durable restart/replay/expiry and failed-save injection preserve assets/funds/counters | PASS |
| Ore, mission delivery/rewards | Real acceptance/mining; dock/store/withdraw/sell/turn-in; Cinder rejection; concurrent claims; reconnect/restart; migrated earned eligibility and missing-mining-proof rejection | PASS |
| Offline migration and recovery | Plan/apply/exact preimage/repeat; deterministic order/IDs; unsafe mapping/count conflicts; undocked zero-cargo recorded-station relocation; native TEST restore/reset/replay rejection | PASS |
| Matching old-binary rollback | Preserved G1 0.2.2 executable accepts original/preimage and rejects G2; new loader accepts converted state | PASS |
| Player workflows | Actual SDL/OpenGL core and compatibility renderers, both text/binary transports; core storage/explicit-sale journeys and compatibility physical-fit/asset transfer journeys; screenshots reviewed | PASS |
| Compatibility/security/regressions | Full Debug 50/50; 34 distinct ASan/UBSan server checks; companion inventory denial; existing TLS, protocol, permissions and recovery suites | PASS |
| Release/build/package verification | Combined/server/client Release builds with warnings as errors; 33 Release checks; six TGZ/DEB packages audited/extracted and exercised in disposable installation prefixes | PASS |
| Documentation/scope/privacy | Relative links/anchors, whitespace, changed-path and sensitive-information review; canon/release acceptance records unchanged | PASS |

Commands were run in separate disposable build/state locations, using the working
X11 display and hardware OpenGL for graphical checks. No Xvfb/software-renderer or
Compaq G2 test is claimed. The Debug suite passed 50/50 before the final duplicate
ore-label correction; the affected five tests and the text-protocol core journey
then passed afresh. Added legacy entitlement cases passed in both ordinary and
sanitized integration. The sanitizer attempt was interrupted after 28 completed
checks; all six remaining checks subsequently passed in a completed run. No
interrupted attempt is reported as a passed suite.

The six pre-commit Release packages are explicitly dirty development verification
artifacts. Package acceptance exercised 31 restarts, 18 protocol checks, ten migration
rehearsals and 25 failure cases; the separate actual old-binary check supplies the
G2 rollback boundary. No claim of same-format downgrade or host package installation
is made. Final commit/identity binding and exact source/file/object manifests are
retained in the owner-held local checkpoint; packages and evidence stay unpublished.

The local inventory harness measured 186 command-plus-STATE-barrier round trips
(p50 99.044 ms, p95 124.831 ms, p99 307.940 ms) during concurrent build/test activity.
This includes TLS transport/barrier and durable-save work, not tick latency or a
capacity benchmark. No 60 Hz/multiplayer load acceptance is claimed. Existing
bounded native persistence remains the architecture; representative TEST performance
and any operating upgrade require a separate approved plan.

## Historical reproduction and prepublication boundary

Use the repository's documented Debug and server-only sanitizer configurations in
independent disposable directories. Run `ctest --output-on-failure` in each; use
`HELION_G2_CAPTURE_ROOT` to retain the G2 graphical captures privately. Release
verification additionally runs the installation/release checks and
`native/tests/release_package_acceptance.py` over all combined/server/client
TGZ/DEB artifacts. Never supply operational TEST paths or real credentials to tests.

The branch is `g2/inventory-fitting-foundation`, based on `aab17218` after the two
local documentation ancestors `45bf4fd` and `aab17218`, themselves based on main
`e1cdf1e`. A proposed PR against that main includes those documentation ancestors
as well as this G2 checkpoint; the owner must review that complete range. Preserve
all original branches, stashes, worktrees, accepted artifacts and recovery evidence.

**Next gate: owner review of the exact local commit/diff/publication manifest.**
No push, PR creation, merge, deployment, live migration, G3+, recipes, refining,
blueprints, later batch or Commander work is granted. Keep the working TEST
installation/state/backups unchanged. Resume from this record and the current
handoff; do not rerun temporary edit scripts or repeat completed provisioning.
