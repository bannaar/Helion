# Compact core flight HUD — local implementation checkpoint

## Scope and baseline

The owner authorized normal merge of G3 closure PR #15 and a separate local-only compact core HUD change. PR #15 merged at `ec9506b8c5b9607d24719524adb7cc29f58334ba`, parents `2f4da5cf5d00f2811626952cc8ff9e67e004c3ee` and approved `b2b95beefd0374b0a6243fe4a32762ecba73db96`; its tree equals the reviewed seven-document head. Push/PR runs 117/118 were successful, reviews/threads empty. Post-merge run 119 passed build/test, sanitizer and TGZ/DEB packaging; it is separate from local HUD validation.

Branch `visual/compact-core-flight-hud` starts at that merge. G3 remains operationally accepted on source `bd4e249`, matching 0.2.5 TEST. This local client experiment is not a new accepted release or deployment. The original private checkout, PROVING, real accounts, authentication stores and recovery chains are untouched. G4 values remain proposals; artwork integration, Commander and Production remain deferred.

## Behavior

Core flight keeps hull, fuel, hold, speed, balance and weapon readiness at the top edge; target identity/range/hull and textual critical warnings are contextual. Primary mine/dock/target/fire and typed extraction controls sit below the world view. `H` or DETAILS opens secondary commander/XP, career, reputation, navigation and four recent messages; `H`, CLOSE or Escape closes it. The panel is local client state, not a saved preference or wire field. Expanded information is intentionally more obstructive; normal flight is compact.

Every existing shortcut and gameplay command is retained. Station, fitting, inventory and industry pages remain unchanged. Pending actions retain their existing disable gates; opening details remains local and available. Removed central hitboxes are absent, not merely painted over. The legacy renderer continues through its own unchanged drawing/event route; no graphical station/industry parity is claimed.

Normal opaque panels occupy 118,944 / 576,000 logical pixels (**20.65%**, no target); with a selected hostile target, 134,432 (**23.34%**); with target plus critical warning, 143,432 (**24.90%**). The previous core panels occupied 399,688 (**69.39%**). This follows the VR0 opaque-quad method on the 960×600 logical canvas, excluding glyphs, outlines and world reticles. The central 480×300 logical area is clear of opaque HUD panels while collapsed. Letterboxing/scaling is unchanged. Expanded details add 347,392 pixels intentionally; do not describe the collapsed target as applying while details are open.

Zero external assets, textures, fonts, loaders or dependencies were introduced. The existing generated font atlas, context selection, shaders and world geometry are retained. The compact core label uses GSC; machine identifiers and other pages are unchanged.

## Verification method

`native/tests/compact_hud_graphical.py` launches its own loopback TLS server in explicit TEST mode with an isolated owner-only directory, localhost certificate and synthetic invitation. It cannot attach to an operational server or auth profile. The new `hud` acceptance phase remains behind the existing HELION_ACCEPTANCE, loopback and explicit-core guards and injects ordinary SDL controls only. Normal station/menu navigation, launch, target selection, details, resizing and patrol supply genuine before/after views. No fixture grants, authoritative state edits, recipe/NPC/collision changes or timer acceleration are used.

The same driver and flags are used for the original merged-main render/UI baseline and the new core HUD. The baseline differs only by the guarded test driver/CLI. The patrol avoids existing asteroid hulls, stays inside the unchanged 1,200-unit sector and pulses thrust to conserve starter fuel. Straight north from launch hits the asteroid at (0,280), with collision boundary y=238; this explains the repeated stopping point in prior external steering attempts and does not establish a renderer/input defect.

Default CTest uses a short smoke, not five-minute evidence. Sustained comparison is invoked separately with `--seconds 305 --performance` at FORGE's actual 1366×768 display. Mesa's hidden frame-interval dump and procfs RSS use the same sampling method in both runs, after a 15-second patrol warm-up. These are driver intervals, not independent GPU/physical scanout latency measurements; counter overhead is not isolated. No other build/GL workload runs during the retained measurements. Ordinary stderr/client failures and native completion are checked; explicit OpenGL error checks are covered by the renderer-state/fallback regressions, not asserted as per-draw live instrumentation.

## Results and limitations

Fresh regular Release/GNU 13.3 client builds pass. Ten affected engine/graphics/presentation/text/UI/input/driver/protocol unit checks pass; client protocol/state integration and renderer fallback pass. All 60 core render-state fixtures pass after correcting the pre-existing offline fixture default from ACCOUNT to FLIGHT and adding an explicit screen assertion. The correction is confined to `--render-check`; live session/authentication behavior is unchanged. Visual inspection of final combat/disabled fixtures verifies warning/control placement. Six baseline/final legacy pixel pairs (normal/combat/docked at both viewports) are identical. The real SDL HUD smoke passes, and retained full-duration comparisons are recorded below.

The layout checks first failed two assertions on the original HUD. Initial candidate checks then detected overlapping Launch/Recover controls in an invalid docked+disabled projection; this is fixed defensively. A selected-target test fixture was corrected to match the actual selected/hostile flags. A first driver smoke exposed persistent inventory/industry-panel navigation and was repaired before both retained comparisons. Failed/interrupted attempts are preserved privately, not counted as passes.

**Optional local client ASan/UBSan verification is inconclusive.** GCC 13 crashed internally in unchanged `ships.cpp`, then a serial retry progressed past that file and crashed in unchanged `owned_ship.cpp`. No sanitizer runtime result was obtained and no finding/pass is inferred. One earlier regular compiler internal crash was followed by a successful fresh serial build. Hosted main run 119's 40 sanitizer checks are accepted baseline evidence, not a local HUD sanitizer pass. No toolchain installation, compiler suppression or host configuration change was made. This limitation remains for owner review.

Owner-held evidence includes exact binary/source fingerprints, all attempted checks and the full before/after gallery; no credentials, private state, keys, verifiers or private evidence locators belong in tracked files. Fresh local checks are distinct from accepted G3 commissioning and hosted main checks.

The pre-existing CONTACTS refresh clears/repopulates the client contact projection; a capture during that gap can briefly lack a target card. No simulation/protocol polling change is included. The earlier legacy 118.5 ms timing gap remains unresolved and is not claimed fixed by this core-only work. Independent counters, broader hardware, three repeated matched trials, and high-density stress remain future measurement limitations. No operating-system tuning is included.

## Matched five-minute performance

Both retained runs used 1366×768, explicit OpenGL 3.3 core on Mesa Intel HD Graphics 3000 (SNB GT2), Mesa 25.2.8, Release/GNU 13.3 and identical normal-flight inputs/counter settings. Each completed more than five minutes with hull 100, unchanged 1,500 GSC, normal fuel consumption and no reported client/render errors. Station/form screenshots precede the timed flight; the measurement interval excludes those transitions.

| Metric | Original HUD | Final compact HUD |
| --- | ---: | ---: |
| Productive measured flight | 305.049 s | 305.041 s |
| Driver intervals | 18,241 | 18,240 |
| Mean interval-derived rate | 59.83 FPS | 59.83 FPS |
| p50 | 16.71 ms | 16.71 ms |
| p95 | 19.25 ms | 18.64 ms |
| p99 | 20.62 ms | 20.51 ms |
| Maximum interval | 44.88 ms | 37.14 ms |
| Intervals above 100 ms | 0 | 0 |
| Peak sampled client RSS during flight | 101.59 MiB | 92.14 MiB |

The proposed 30 FPS / p95 33.4 ms / 512 MiB RSS budgets are met in this pair. This is not a repeatable speedup or worst-case hardware guarantee. Both untrimmed series contain one interval over 33.4 ms, near the end capture (304.87 s baseline; 304.84 s candidate). End capture I/O is a plausible correlation, not a proven cause; no recurring spike pattern was observed. An earlier candidate run also had isolated 56.46 and 39.72 ms intervals that did not recur at the same points in the retained final-binary run. All attempts remain in owner-held evidence. The earlier legacy 118.5 ms interval is outside this core comparison and remains unresolved.

The final genuine normal-flight screenshots include a selected hostile target: their applicable opaque-panel comparison is **69.39% → 23.34%**, a 46.05 percentage-point reduction (66.37% less opaque area). The 20.65% no-target figure is separately verified by layout/fixture tests. Fifteen before/after scene pairs cover minimum/native flight, target, details, station, fitting, inventory and industry; offline warning/disabled fixtures are labelled separately and are not passed off as gameplay.

## Review and next gate

Stop after scoped local review/commit. HUD publication/PR and any TEST upgrade require separate owner authorization. Do not deploy the experimental binary over the accepted 0.2.5 TEST installation. G4 research values, production artwork and later visual scope are unchanged proposals.
