# G3 Pulse Laser route — accepted main implementation

## Operational follow-up: G3-HOTFIX-001

PR #13 normally merged the reviewed upgrade documents at main `df29fdc`; completed
runs 111/112/113 each passed 57 native/38 sanitizer checks and TGZ/DEB packaging.
The subsequently authorized 0.2.4 TEST migration/cutover conserved existing records.
Final operational acceptance remains incomplete: a restart exposed a pre-existing
finite-subnormal numeric load defect and TEST is intentionally stopped.

[G3-HOTFIX-001](G3_HOTFIX_001.md) records authenticated forensic preservation, the
strict parser/writer repair, fresh regressions and proposed 0.2.5 TEST recovery.
No game rule or schema changes, no hand-edited save and no automatic rollback.
No corrected package is installed. Historical G3 implementation evidence below
retains its original meaning; it is not a completed PROVING industrial route.

The owner authorized publication and normal merge of [PR #12](https://github.com/bannaar/Helion/pull/12).
Main `19dda03c239fba810304de28822e7c3f56b237d2` has parents
`86475d67421e22c3037326474ff82595b22bbac9` and exact approved
`b4ba6cbf32dd770088bd6296dc2529799ae3bee6`; tree
`1ddeeeebfc7d31a4214e8313ea093d1686cc0cf9` equals the reviewed candidate.
Publication verified one commit, 45 paths and 56 additional objects against the
sealed manifest, plus the complete 484-file public tree and privacy evidence.
The synchronized core checkout preserves all original work and historical refs.

The six approved [industrial decisions](../design/INDUSTRIAL_AGE.md#g3-approved-decisions)
cover one Kepler Pulse Laser route only. Implementation acceptance is distinct
from the [proposed 0.2.4 TEST upgrade](G3_TEST_UPGRADE.md). The accepted Compaq
0.2.3 TEST installation, state and recovery chain remain unchanged; no operational
host was accessed for publication or merge closure.

## Hosted integration evidence

| Run | Tested revision | Result |
| --- | --- | --- |
| [108 — push](https://github.com/bannaar/Helion/actions/runs/48010190591) | Exact `b4ba6cbf32dd770088bd6296dc2529799ae3bee6` | 57/57 native, 38/38 ASan/UBSan and TGZ/DEB packaging PASS. |
| [109 — PR](https://github.com/bannaar/Helion/actions/runs/48010451008) | Synthetic merge `f7842cda893737791e32ae362cfa1778c71ac541`; same approved tree and expected parents | 57/57 native, 38/38 ASan/UBSan and TGZ/DEB packaging PASS. |
| [110 — main](https://github.com/bannaar/Helion/actions/runs/48034146803) | Exact `19dda03c239fba810304de28822e7c3f56b237d2` | 57/57 native, 38/38 ASan/UBSan and TGZ/DEB packaging PASS. |

Completed push/PR/main job logs and every job/step were inspected, with no sanitizer
finding or unresolved review blocker. Native graphical routes used their normal
productive durations under CI software GL: 1,010.87 seconds in run 108,
1,012.20 seconds in run 109 and 1,011.32 seconds in main run 110. These are hosted
graphical checks, distinct from the local hardware capture below.
No unaffected local tests or operational commissioning were repeated.

The earlier SDL dependency-validator failure was a private sealing-helper error:
it checked a combined package's client dependencies against the headless server
ELF. The correction selects the client ELF for client/combined validation and
the server ELF for headless validation. Actual client SDL/OpenGL linkage and
clean-commit installed Release graphical original/copy, legacy-console and
normal-mining checks passed. The server correctly has no SDL/GL/X11 dependency.
No dependency requirement or TLS verification was weakened; no source correction
commit was needed for this private helper.

## Implemented contract

Three labelled Kepler veins yield ferrous, copper and silicate raw material.
Generic ore, First Ore, starter capacities and all existing weapon statistics,
IDs and fitting rules remain unchanged. Typed materials count against the same
cargo/station limits. Public refinery/component definitions and commander-owned
originals/copies feed the unchanged `pulse-laser` equipment definition.

Two casings, one optical assembly, two capacitors, one control circuitry, one
thermal exchanger and two conductive assemblies expand to exactly **8 alloy,
11 conductive metal, 2 glass, 2 ceramic and 1 silicon substrate**. No additional
requirements were invented. The complete purchased-copy route mines 2 ferrous,
3 copper and 3 silicate, costs **107 GSC**, and retains 1 conductive metal,
2 glass, 2 ceramic and 3 silicon. Eight refinery batches and nine components take
10 seconds each; assembly takes 720 seconds, for **890 productive seconds**.

A 15,000 GSC original is reusable. A supplier copy costs 50 GSC for one run.
Copying an owned original costs 50 GSC/60 seconds. Original locks end on productive
completion/cancellation; ready outputs remain reserved until claim. An exhausted
copy cannot produce again; its identity is never reused. No research, rarity,
transfer market, industrial XP or later production route is included.

The server holds one active and one queued job under its existing authority lock.
A candidate includes inputs, fees, blueprint locks, output capacity and allocated
identities; commit precedes successful acknowledgement. Inputs/fees are consumed
at productive start. Queued cancellation refunds, active cancellation forfeits,
and terminal jobs cannot claim or refund twice. Both transports use the existing
inventory operation ledger. Full storage, equipment and blueprint limits include
undelivered reservations. Failed saves restore pre-commit state and counters.

Productive clocks are per-owner anchored, monotonic, process-local and bounded.
Five-second checkpoints and graceful flushes avoid per-frame job writes. Server
downtime, earlier time before creation/activation and UTC changes add no work.
See [migration/recovery](G3_MIGRATION.md) for crash, rollback and client boundaries.

## Verification record

Local evidence covers **57 distinct registered native checks** and **38 distinct
server-only ASan/UBSan checks** across completed runs and focused corrected reruns.
These are local coverage counts, not a claim that one uninterrupted local CTest
invocation passed 57/57. Hosted results above are separately observed complete
runs. No G3 operational TEST validation is claimed.

| Evidence | Result and limits |
| --- | --- |
| Recipe/inventory model | Exact independent component expansion, 8-raw/107-GSC route, retained surplus, original/copy runs, locks released at completion, active/queued cancellation, full-capacity refund reservations, equipment limits and strict ledger serialization passed. |
| Native TLS transactions | Actual server extraction/cooldown, recipe route, individual output/fitting, foreign ownership denial, concurrent operation/claim retries, failed-save rollback and persisted identities passed. Position/near-completion fixtures are explicitly accelerated. |
| Real timed graphical route | The final frozen-source hardware SDL/OpenGL core client mined 2/3/3 raw units with the existing extractor cooldown, stored/refined them, made all nine components, used a purchased copy, waited the full 720 productive seconds, claimed one identified laser and fitted hardpoint.1. Eighteen jobs were claimed, 107 GSC spent and eight surplus units retained. First ready observation for the final assembly was after 736.217 elapsed seconds; the complete verification command, including its client build, took about 1,038 seconds. No duration/position/save fixtures were used. |
| Earlier timed-run interruption | The earlier foreground parent controller ended during assembly; its client/server continued and an independent verifier checked captures/durable records without state edits. That original interrupted wrapper is not a passed invocation. The clean final full route above supersedes it and includes the final polling, read-model, footer and extractor-cooldown corrections. |
| Original/copy graphical fixtures | Four fresh SDL/core/TLS connections purchased an original, produced a copy, assembled with the original, assembled with the produced copy, claimed two distinct outputs and fitted one. The original remained reusable and the copy was exhausted. Credits/component stock and offline near-completion edits are fixtures, not real timed acceptance. |
| Legacy and existing gameplay | Actual compatibility renderer/console industrial start/cancel and blueprint ownership passed. Existing graphical career routes over both transports, renderer states/fallback, UI/engine, counted inventory, First Ore, protocol, TLS/security, companion restrictions, persistence, install and release checks passed. |
| Timing and interruption | Late creation receives no earlier cadence time; queued work starts only after active completion. Real five-second cadence, abrupt SIGKILL/committed progress, restart/downtime exclusion and forward/backward realtime shifts passed. The clock shim is test-only and verified that status UTC actually shifted; no shipping time-override path exists. |
| Recovery and version boundary | Explicit offline plan/apply, exact preimage, repeated-apply stability and conserved G2 records passed. The actual 0.2.3 binary rejected G3 state and validated its matching old snapshot. Native TEST snapshot/restore passed for a matching industrial ledger, rejected replay and refused restoration over later industrial progress or deletion of a later industrial commander without changing the fixture. |
| Sanitizers and build | All 38 distinct server-only checks passed across the completed suite and affected reruns, with leak detection. Default-stack warnings-as-errors builds passed after outlining nested industrial state lifecycle code; no workstation policy or compiler installation changed. |

The local evidence checkpoint retains failed builds, interrupted invocations and
corrected reruns separately. Resolved harness defects included a stale STORE
read model in the driver, too-short mining cooldown wait, onboarding navigation
before metadata, a fixed OpenGL 2.1 assumption, ASan preload order, creating new
sessions while failed storage correctly blocked admission, and an unsupported
validation flag corrected to `--validate-state`. These failures are not passes.
Actual UI defects (cargo totals, paged-refresh scroll reset and footer overlap)
were repaired and checked. Industry snapshot requests are serialized/coalesced,
and background reads are dispatched after queued SDL actions to avoid dropping
a click on a previously enabled control. Duplicate END cannot erase a completed
read model. No sanitizer finding was suppressed.

The Release matrix passed package acceptance for STABLE server/client/combined
and a TEST server, with TGZ and DEB per configuration: eight artifacts. Installed
rehearsals covered 51 restarts, 30 protocol sessions, 16 migration rehearsals and
36 controlled failure cases, plus actual old-binary rejection/matching-snapshot
rollback. These are disposable local fixtures, not operational TEST changes. Package custody, final hashes, clean committed
build identities and exact publication objects belong in the private checkpoint,
not in an operational upgrade authorization. Generated packages and all runtime
fixtures, credentials and recovery material are excluded from publication.

## Merged-main TEST candidates

Two local 0.2.4 TEST Release split tarballs identify clean merge `19dda03` and the
same approved application source digest. Archive permissions/privacy, manifest
and executable binding, installed-prefix release inspection and resolved ELF
linkage passed for both. The server has no SDL/GL/X11 dependency and the client
has actual SDL2/OpenGL linkage. Exact hashes are in the [upgrade proposal](G3_TEST_UPGRADE.md).
These are uninstalled candidates; existing Release runtime/functional evidence
is reused. No Compaq operation or new physical acceptance is claimed.

## Next boundary

G3 implementation is accepted on main. The local documentation follow-up and
[exact-package TEST upgrade proposal](G3_TEST_UPGRADE.md) await owner review.
Operational installation/migration requires its own approval; no G4, Commander,
Production or later industrial work is authorized. Preserve working 0.2.3 TEST
and its complete recovery chain. Generated candidate packages and owner-only
receipts remain outside Git and are not a new accepted operational release.
