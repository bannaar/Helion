# G1 Driftjack and UniNet execution record

## Owner-accepted merge and completion · 2026-12-05

The owner authorized normal merge of [PR #9](https://github.com/bannaar/Helion/pull/9)
with exact head `0d281a5002f11532013d779b3a957e245921ee83` and expected main
`fcbe9bd5ee4d95371b64f9c871d41918635f5f73`. Immediately before merge both matched;
push run 99 and PR run 100, all four jobs and required steps, remained successful.
There were no reviews, comments or unresolved threads. Automatic branch deletion
was disabled. The API used a normal merge and the exact expected head.

Result: **`e1cdf1e60614b87688003ded5798402bea7bae7d`**, parents `fcbe9bd` and `0d281a5`, tree
`526c1bdcb7658f27ab8f5473f2ba04c674394f30`. This is a normal merge preserving G1's
public history, with no new source changes. All 464 files match the approved G1
tree; all 14 remote branches remain. Core local main fast-forwarded safely and
`docs/g1-completion-g2-scope` holds only the local documentation follow-up. The
original private checkout/refs/stashes/worktrees and sealed recovery remain intact.
Main CI [run 101](https://github.com/bannaar/Helion/actions/runs/47602631063) passed
build-test job `145934087035` (47 native tests plus TGZ/DEB packaging) and sanitizers
job `145934086836` (32 ASan/UBSan tests). Both full job logs checked out exact main
`e1cdf1e60614b87688003ded5798402bea7bae7d`; every required step succeeded, with no
recorded sanitizer diagnostics. These 79 fresh hosted invocations are separate
from the prior push/PR results and reused local evidence. No local rebuild or
regression rerun was needed for this merge/documentation checkpoint.

G1 is complete on main. Existing custom names (including `Sidewinder`), technical
IDs, wire/save compatibility, prices, stats and gameplay rules are preserved.
The dated local validation below and hosted push/PR results are reused evidence,
not newly executed local tests. No physical Compaq or deployment result is implied.
The [G2 scope/decisions](../design/INDUSTRIAL_AGE.md#g2-scope-and-decisions-for-owner-review)
are a proposal requiring owner disposition and separate implementation approval.
Commander remains deferred; First Light, Production and later engineering remain
gated. Existing accepted native release identity remains 0.2.2 at `3a517042`.

Earlier sections preserve the prepublication authorization and validation record.

## Authorization and baseline · 2026-12-05

The owner authorized presentation reconciliation, applicable regressions and a
local commit/PR proposal. Publication requires separate review. The active goal
and stop boundary remain in the [shared handoff](CURRENT_DEVELOPMENT_HANDOFF.md).
Branch: `g1/driftjack-uninet-presentation`. Base: synchronized main
`fcbe9bd5ee4d95371b64f9c871d41918635f5f73` (PR #8).

## Implementation and compatibility

- Starter registry model/display name and newly constructed default names use
  Driftjack. Free acquisition, the 1,500-credit grant, stats, prices, fitting,
  mining and other gameplay rules remain unchanged.
- Core screen titles and station/help/hotkey labels use UniNet. Shared starter
  presentation state and news log prefixes also feed the legacy HUD, preserving
  its existing rendering and navigation capabilities.
- `SIDEWINDER`, `sidewinder`, `sidewinder()`, `GALNET`, `/galnet`, engine/control
  IDs, wire fields and persistence schemas remain compatible. No data migration.
- Saved S-row custom names remain authoritative and are never rewritten by
  matching old text. Even an old generated default equal to `Sidewinder` is
  preserved because it cannot be distinguished from a player-selected name.
  Nameless pre-fleet P/H profiles acquire the new default during existing import.
- Tests cover model/default identity and starter capacities, real TLS account
  creation/import/restart, the ambiguous old name, and exact persisted custom
  bytes containing spaces, percent, escaped backslash and UTF-8. Older S-row
  schema coverage remains in the existing integration test.
- Maintained guide notices now distinguish current presentation from compatibility
  names. Current state/handoff/roadmap record synchronization closure and G1;
  dated records and World Bible/checksums are preserved.

## Validation · local PASS

Fresh G1 verification used GCC 13.3, warnings as errors, combined Release and
server-only Debug ASan/UBSan builds. All **47 distinct native tests** and
**32 distinct sanitizer tests** passed. This includes real TLS new-account and
legacy persistence reload/save assertions, binary/legacy wire compatibility,
security/isolation, core gameplay, both protocol graphical career journeys,
client lifecycle, 60 core render-state captures, automatic/legacy fallback,
installed identity, upgrade/rollback rehearsal and release inspection.

The initial long runs ended with exit 143; the cause was not established and
no test failure was recorded at interruption. Completed evidence was retained:
Release tests 1–24 and sanitizer tests 1–20. Resumed tests 25–47 and 21–32 respectively all passed; these
counts describe distinct tests across those runs, not uninterrupted full sweeps.
Seven offline hardware captures were visually inspected across core 3.3 and
legacy compatibility renderers. An additional retained real TLS career capture
shows Driftjack and UniNet together on the core flight HUD. The legacy HUD keeps
its existing capabilities; this task adds no renderer feature parity.

New ship/UI assertions first failed against unchanged source, establishing the
gap. An initial new TLS assertion incorrectly expected a 500-credit grant;
source inspection confirmed the preserved 1,500 grant and corrected the test.
No runtime rule was changed to accommodate it.

TGZ and DEB packaging passed. These disposable verification packages retain the
existing 0.2.2/STABLE configuration; they are not newly accepted release artifacts
and are excluded from publication. The final local revision receives a fresh
identity/installation/packaging check recorded in owner-held checkpoint evidence.
Source comparison verified exactly six runtime files contain only the approved
presentation/default-name replacements. Server logic, TLS, protocol definitions,
persistence schemas, all balance values, build configuration, World Bible and
Batch 14 acceptance evidence remain unchanged. Whitespace, local documentation
links and sensitive-added-content checks passed.

Historical Nexus CI/Batch 14 tests are retained evidence, not fresh G1 results.
No new hosted G1 CI, physical Compaq/multiplayer acceptance or operational
installation/deployment is claimed.

## Next boundary

Stop after the tested local commit and reviewed diff/PR proposal. Commander is
deferred. Gemini fallback setup and conditional Compaq read-only preflight do not
block G1. First Light, Production, G2–G12 and Batch 15/16 remain unauthorized.
The accepted native release is still 0.2.2 at
`3a517042e03546cc202740dcf2b6fa59fce696bd`; G1 builds are development verification,
not newly accepted release artifacts.
