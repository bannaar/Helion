# Kepler scene and interface presentation — local review

## Authorization and dependency

The owner authorized this bounded local presentation milestone on 2026-12-10.
Branch `visual/kepler-scene-interface` continues directly from unpublished
Driftjack prototype `d26cd19883259db9c7902e9587d88b0c56d349b1`, preserved on
`visual/driftjack-art-prototype`. Initial HEAD/index/tree were clean. Remote main
was independently read as `a5bece6b98cdd175f76e54cab03be939a644d02b`; no remote
Driftjack branch existed. This continuation depends on that unpublished commit;
it is not a standalone patch against main or a newly accepted release.

PROVING, operational clients/state/credentials, the original private checkout,
sealed evidence and rollback chains remain outside this work. No publication,
installation, deployment, G4, Commander, Production, engine/dependency/compiler or
system change is authorized. Stop at validated local commits and owner review.

## Presentation changes and invariants

Read VR0 audit/VR1 concept findings and the previous prototype report before work.
The scene retains that proposed Driftjack unchanged. New
[art masters, prompts and provenance](../../art/prototypes/kepler-scene/README.md)
cover one original station and three asteroids, each generated from text alone.
No archive image was imported, traced or supplied to generation. None of these
assets has canon/production approval. Every master and small runtime derivative
is retained with SHA-256 and explicit usage status.

The existing bounded alpha-BMP pipeline now accepts only 128px or 256px squares;
validation precedes decoding. Each optional scene sprite falls back independently
to its original procedural geometry when missing/corrupt/oversized. Premultiplied
alpha, linear filtering, clamped edges and resource cleanup are retained. Four
new textures add 458,752 nominal RGBA bytes; all six textures including the ship
and font total 542,720 bytes. These are nominal storage counts, not GPU residency.

Kepler's central solid collar and overlaid interaction cross use the existing
station center. No enterable hangar is depicted or implemented. Asteroids use
their existing centers/radii and stable index-based variants. Target brackets,
resource rings, beams, thrust and damage feedback remain above the art.
The background is 480 static seeded star quads. B toggles the existing grid in
core flight, default off; it sends no command or persisted field. Outfitting
shows the unchanged Driftjack in the free catalogue margin with existing hitboxes.

Maintained graphical currency labels use GSC. Open factory view says INDUSTRY;
the station BACK label fits its existing button and bounded results wrap fully.
Module/slot/effect labels are readable, with technical IDs in secondary details.
Ordinary activity excludes refresh records/handshake chatter; raw diagnostics
remain available through the terminal and legacy command console. Action errors,
authentication/security failures and meaningful results remain visible. Task
headers retain clear connection state while full diagnostics stay secondary.

No server/shared source, wire string, technical ID, save field, recipe, price,
industrial cost/duration/input/output, collision, targeting or docking rule changes.
Existing actions, pending/disabled/ownership gates and shortcuts are retained.
Legacy intentionally retains its procedural world art and raw command/ID display;
its maintained balance/ore captions now use GSC. Graphical factory/storage parity
with legacy is not claimed.

## Validation method

Independent Release TEST client/server builds use the existing toolchain. Client
fixtures run on FORGE's real display; no Xvfb or new compiler is installed.
Server-only ASan/UBSan covers its configured tests, not the SDL client. Full
client sanitizer coverage remains **inconclusive**.

Actual before/after gameplay uses fresh synthetic invited TEST worlds, loopback
TLS with verified localhost certificates and ordinary SDL controls. Credential-
backed captures stay disabled; no operational identity/profile/state is opened.
The baseline exports exact `d26cd19` sources with only the acceptance-driver and
phase parser extensions needed to run the same new scene route. A native source
manifest records those three harness-only differences; its unversioned build
identity is retained, never relabelled as an accepted release.

The separate scene route captures station, storage, outfitting, industry, targeting,
details, grid controls, natural NPC damage, thrust, near-asteroid flight and docking
at 960×600 and 1366×768. Baseline B checkpoints still show its always-on grid;
they must not be labelled as a baseline grid-off feature. Collision/docking remain
server-authoritative. Offline fixtures and asset previews are labelled separately
from this genuine gameplay gallery.

Matched sustained timing uses the unchanged HUD patrol, 305 seconds per world,
15-second warm-up, native 1366×768 core context and hidden Mesa interval counters.
Builds/tests/other GL workloads finish before timing. This safe patrol draws all
scene objects but does not keep the station in view throughout; it is not a worst-
case scene certification. Per-process RSS/markers are polled at 250 ms. Intervals
are driver measurements, not independent GPU/physical scanout latency. A single
pair cannot establish repeatability or a speedup.

## Fresh functional and regression results

- Independent Release TEST client build: PASS, 31/31 configured checks. This
  includes 60 core render fixtures, real GL texture object cleanup on explicit
  release/failed reinitialization/destruction, strict alpha/dimension/pivot/
  rotation tests, 12 individual scene-asset missing/corrupt/oversized fallbacks,
  deterministic repeated stars/grid fixtures, ship fallback, renderer context
  recovery, UI/input/text/protocol and release/install checks. Assertions remain
  strict; source hashes are frozen and retained with binary identities.
- Before and final after scene routes: PASS, 29 genuine captures each at 960×600
  and 1366×768. Outside docking rejected at 100 units; accepted from 66.2966/67.3005
  units respectively, final `(0,0)`, station 0. Asteroid contact observed at
  42.2791/42.2392 units against the unchanged 42-unit boundary; normal NPC damage
  captured at both sizes. These are observed sampling positions, not a new
  collision tolerance. No simulation/state injection was used.
- Independent visual inspection confirmed station collar/marker alignment,
  textured rocks, grid on/off, alpha edges/scaling/camera rotation, targeting,
  thrust, critical damage warning, readable DOCK error, controls, GSC/INDUSTRY
  labels, complete BACK caption and preview clearance. Existing input tests
  preserve command/disabled/pending/ownership behavior and text bounds.
- Real legacy SDL/TLS fitting/storage transactions passed both text and binary
  wire modes in fresh synthetic invited TEST worlds. Six legacy render fixtures
  are pixel-identical outside two intentional CR→GSC caption regions. Legacy
  retains raw diagnostic/technical labels and procedural artwork deliberately.
- Disposable staged-prefix lookup: PASS, exact final client plus five runtime
  assets loaded from the install-relative path, six textures. No operational
  install was modified. All four new derivatives reproduce byte-for-byte from
  retained masters; provenance hashes and transparent gutters pass.
- Independent Release TEST server build: PASS, no SDL/OpenGL linkage. Its broad
  general suite passed 35/40; five existing tests require synthetic Production
  startup/diagnostics that a TEST-channel binary correctly rejects. The matching
  STABLE server-only ASan/UBSan configuration passed all 40 unique configured
  checks across retained segments. Two unexplained SIGTERM 143 interruptions
  split the execution; no single uninterrupted run or client coverage is claimed.

Retained development attempts: an early footer assertion used a stale object
compiled during edits; a frozen-source rebuild passed the unchanged strict
assertion. Initial functional launch used a wrong certificate-helper path and
exited before gameplay, then the correct maintained helper passed. The first
legacy pixel mask used width scaling instead of actual letterbox scaling;
correcting the helper yielded six passes outside the same two currency regions.
The first after scene passed functional controls but review found hidden DOCK
feedback and a grid caption outside its panel; both were corrected and all 31
client checks plus all 29 final genuine views rerun. Initial TEST-channel general
server-suite failures and interrupted sanitizer attempts remain recorded above.

## Matching five-minute flight results

Both completed on hardware OpenGL 3.3 core, Intel HD3000/Mesa 25.2.8 at 1366×768,
Release/GNU13.3, same TEST server and normal SDL route. Both retained hull 100 and
1500 GSC with normal fuel consumption. Exact binaries and raw samples are retained.

| Metric | Driftjack baseline | Kepler candidate |
| --- | ---: | ---: |
| Measured flight | 305.041 s | 305.037 s |
| Interval samples | 18229 | 18245 |
| Mean interval-derived rate | 59.81 FPS | 59.83 FPS |
| p50 | 16.71 ms | 16.71 ms |
| p95 | 18.77 ms | 17.01 ms |
| p99 | 20.34 ms | 17.94 ms |
| Maximum interval | 87.45 ms | 34.69 ms |
| Intervals >33.4ms | 6 | 1 |
| Peak sampled flight RSS | 97.69 MiB | 93.39 MiB |
| Nominal texture storage | 82 KiB / 2 textures | 530 KiB / 6 textures |
| Client render/acceptance errors | 0 | 0 |

This is one paired observation, **not a speedup or memory-reduction claim**.
The baseline completed before the daemon-free reconnection; only the unfinished
candidate ran afterward, after source/binary/process checks. Background process
conditions may differ, so lower candidate intervals/RSS cannot be attributed to
artwork. No duplicate benchmark was launched after reconnecting. No build/test or
other GL workload ran during either measured flight. The safe patrol, driver-
interval/RSS sampling limits and unmeasured GPU residency described above apply.
Historical frame-time gaps and full client sanitizer coverage remain unresolved.

## Remaining visual limitations and stop

Flat raster lighting and fine-detail loss at gameplay scale remain. Cinder,
NPC/contact silhouettes, resource markers and simple exhaust remain procedural
placeholders. There is no equipment-specific ship appearance, 3D relighting or
broader legacy artwork parity. The existing overlapping outfitting footer
hitboxes are preserved; labels fit within their visible regions, and existing
keyboard navigation remains available. Owner visual review is still required.

The owner-held review contains the genuine gallery, source/runtime previews,
provenance/hashes, exact binary/text diff, source/binary identities, commands,
test logs, raw timing samples, limitations and durable continuation checkpoint.
Only reviewed source/assets/tests/docs belong in Git/export. Builds, private
worlds, keys/verifier rosters/saves, original archives and sealed evidence do not.
No push, merge, deployment or operational installation follows this checkpoint.
