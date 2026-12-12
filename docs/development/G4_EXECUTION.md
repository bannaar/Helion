# G4 Pulse Laser research — execution and gates

Baseline local/remote main `203a44517e9f3e25d6f66e849c34cc0fa6c419ee` was clean.
Work is on `g4/pulse-laser-time-research`. The latest owner resumption authorizes finishing the candidate and one review PR
plus a concrete TEST upgrade package for owner review. No merge or live cutover is
authorized during this resumption.
No G5, extra products/tracks/services, Commander or Production are included.

## Implemented candidate

Native 0.2.6 adds explicitly versioned industry schema 2 and `g4-time1` capability.
The [approved design](../design/G4_PULSE_LASER_RESEARCH.md) and
[migration/rollback](G4_MIGRATION.md) define exact levels, fees and productive time.
Research shares the existing lane/transaction/receipt system; ready research keeps
its original locked until claim. Copies and manufacturing retain accepted snapshots.
G3 recipes/materials/yields, acquisition prices, other times and weapon stats stay
unchanged. The existing industry UI adds research controls and bounded read models;
graphics and compact HUD remain intact. No engine/service/dependency was added.

## Local validation before publication

- STABLE Debug server and combined TEST Release builds passed with warnings as errors.
- Unchanged G3 model and new research model passed; accelerated transaction checks
  cover all three levels, fee/run/material/output conservation, locks/cancellation,
  failed saves, concurrent/replayed claims, restart/downtime, immutable copies,
  accepted manufacturing times and malformed-state rejection.
- Offline migration passed exact legacy-field conservation, plan/apply/no-op repeat,
  malformed no-write rejection and matching predecessor-binary/preimage rollback.
  Expired/unexpired credential records survive conversion without renewal; normal
  runtime rejects expired tokens. Other unfinished legacy credential/schema
  transitions fail before writes. The original strict numeric regressions remain.
- Legacy level-zero receipts replay byte-exact after parent research, terminal job
  pruning and restart. Fresh unsupported G4 intent fails before mutation. Legacy
  pages omit unknown research-job rows and retain supported G3 behavior.
- 25 unique client/render/SDL integration checks passed across retained segments;
  the separate final-source accelerated G4 graphical lifecycle also passed. Genuine
  synthetic TEST SDL captures include minimum 960x600 and EliteBook 1366x768 views.
  The fixture changed only active remaining time while stopped and preserved
  accepted 600000/60000/684000ms facts, level/provenance, fees and one output.
  Final funded fixture: 34660 GSC, original level 1, three claimed jobs, one laser.
- Server-only ASan/UBSan with leak detection passed 43 unique checks across retained
  segments. The first local invocation terminated with SIGTERM/143 after 38 passes;
  only five missing checks were then run successfully. This is not a single
  uninterrupted local pass. The client batch similarly retained 17 passes before
  SIGTERM/143 and completed its eight missing checks. Signal origin is unresolved.
  Complete uninterrupted required suites and all configured hosted checks remain
  required before the review is called verified.

Retained corrections: initial TEST fixture startup rejected certificate mode0644;
only its synthetic certificate changed to0600. The first combined build rejected
five misleading-indentation warnings in the new driver; formatting was corrected,
with warnings-as-errors retained. Reviews also found and corrected expired-token
loss, current-level gating before legacy replay, unfinished credential prerequisites,
and old-parser exposure to unknown research recipes. Final-footer diagnostic-field
filtering has a focused regression and refreshed genuine captures. No assertion
was removed to hide a failure. Private receipts bind sources, binaries, logs and images.

## Remaining review and physical gates

Local/hosted graphical G4 coverage is explicitly ACCELERATED. One complete normal-
duration first-level research -> inherited copy -> manufacture -> claim route is
reserved for physical TEST acceptance after guarded merge and post-merge main CI.
No normal-duration G4 completion is claimed yet, and levels 2/3 have accelerated
boundary evidence only. Preserve this distinction in PR and final acceptance records.

Before activation require exact-source TEST packages, current host/service/resource
checks, a fresh authenticated off-host backup, disposable migration/conservation,
matching prior binaries/state/configuration, acceptance window/abort conditions and
reviewed privileged execution. Existing TEST-admin authentication is needed for an
audited acceptance fixture's capital funding; no credential reset or hand-edited
operational save is permitted. Preserve newer progress on any failure; destructive
rollback requires reconciliation. Existing installations are still unchanged.

Full client ASan/UBSan remains inconclusive. Server-only checks do not establish SDL
client sanitizer coverage. Existing timing/prototype-art limitations remain; no
five-minute flight or full physical G3 acceptance was repeated. The inherited tab
focus outline may frame the first tab while research text is active; controls and
server authority are unaffected. Artwork remains proposed prototype presentation.

## Batch relationship and resumption

Batch 14 is NOT VERIFIED COMPLETE under the current owner directive. Historical
M9 reports retain their original evidence but are not a fresh completion audit.
The roadmap's Industrial Age overlay places G4 research with future Batch 16
prerequisites. This narrow G4 implementation is independent of Batch 14 closure;
Batch 15 remains NOT AUTHORIZED and was not started. No other milestone is begun.

At recovery remote main remained the baseline, the branch had 35 uncommitted files,
no G4 remote branch/PR existed, and no test/build process remained active. The
missing-client receipt completed exit 0, eight checks passed. The prior SIGTERM
sender remains unresolved; interruption is not a successful suite result.
