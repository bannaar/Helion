# First in-game Driftjack art prototype — local review

## Authorization and baseline

The owner authorized one local graphics prototype from merged compact-HUD main
`a5bece6b98cdd175f76e54cab03be939a644d02b`, tree
`c772822686addf9a83a97494f36e5e5f62abf7dc`. PR #16 was normally merged; main run 122
passed 60 native tests, 40 configured server/shared/model sanitizer tests and TGZ/DEB
packaging. Those results are historical baseline evidence, not new prototype
validation. Branch: `visual/driftjack-art-prototype`. No new accepted release,
installation or operational TEST upgrade is identified by this local work.

PROVING, installed clients, operational accounts/credentials, the original private
checkout and sealed rollback/forensic evidence are untouched. G4, Commander,
Production, publication and additional artwork integration are outside scope.

## Asset and minimal native integration

The [new source and provenance](../../art/prototypes/driftjack/README.md) are
explicitly proposed art, not an approved archive design or canon change. One
text-only built-in image generation produced the original top-down raster.
Archive starter art was inspected privately but not reused or supplied to the
generator. No unresolved-rights archive bytes enter Git or review exports.

The core renderer adds one optional sprite draw for the player's technical
`SIDEWINDER` model. A standard 128×128 alpha BMP is read once, checked for exact
size/layout before SDL decoding, converted to premultiplied RGBA and sampled with
linear filtering. No new engine, image-import library, runtime dependency, font,
world texture, shader-function requirement or simulation authority is introduced.
Nominal ship texture storage is 64KiB, one extra draw and six quad vertices.
Missing, corrupt or oversized art retains the original core ship. Other hulls
and the legacy drawing/event path remain unchanged.

The square source uses uniform scaling, with the previous +24/−13 forward/aft
pivot. Its visual width is 37 instead of 32; collision/target geometry and every
server/shared gameplay field remain unchanged. The chase camera still keeps the
player facing upward while the world rotates. Engine plumes use the existing
local thrust cue with docked/disabled/fuel/input guards; this sends no new command.
Damage tint, disabled X, target feedback and compact HUD remain visible. Two
pictured nozzles do not change fitting or propulsion rules.

## Fresh checks

- Independent regular Release client build: passed. Eleven focused asset,
  presentation, UI/input, renderer/model and protocol checks passed.
- Five client/render regressions passed: client protocol/state,60 core fixtures,
  context fallback and missing/corrupt/oversized-art fallback. Updated fixture
  assertions require reported 5 draws/2 textures/one ship draw/65536 ship bytes;
  font batching and 96×48 atlas checks are retained. Missing-art checks separately
  require the original 4 draws/one font texture. No validation threshold was relaxed.
- Three additional release/install checks passed: package dependency policy,
  client release identity and release inspection (including private staged
  permissions/required files/identity binding). No operational package was installed.
- Actual TLS/SDL short art route passed: CREATE on a synthetic local account,
  menus, station/fitting/inventory/industry access, launch, targeting, expanded HUD,
  both 960×600 and 1366×768, steering/thrust and normal NPC damage. Two ordinary
  hits took hull 100→92→84; no injected damage, gifts, source/timer/NPC changes or
  operational pilot were used. Eighteen genuine captures are retained. Its 5.051
  measured patrol seconds are functional evidence, **not five-minute performance**.
- First alpha test failed because the generated body's alpha was mostly253.
  Runtime-only normalization fixed that source-format issue; the opaque-body and
  antialias checks remain strict. A private preview conversion initially used a
  wrong relative path, then succeeded with explicit paths; gameplay did not rerun.

Independent server-only Release TEST build passed with no SDL/OpenGL linkage;
no server state was opened. Client staged-prefix installation/asset lookup passed
in a disposable directory, not an operational installation. Six legacy fixture
pairs (normal/combat/docked at960×600 and1366×768) and two missing-art core fixture
pairs are pixel-identical to the code-equivalent compact-HUD baseline. Fixtures
are diagnostic evidence, not gameplay or sustained timing.

## Matched sustained flight

Two fresh standard synthetic TEST worlds used the same server, SDL input route,
1366×768 viewport, explicit OpenGL3.3 core, Intel HD3000/Mesa25.2.8, Release/GNU13.3,
hidden Mesa interval counters and 15-second warm-up. No competing build/GL workload
ran. Both retained hull 100, 1500 GSC and normal fuel consumption. Moving contacts
can differ in time; these are matching scene conditions, not pixel-identical
simulation freezes. Fifteen genuine before/after pairs are retained separately
from the short damage/thrust route and offline fixtures.

| Metric | Compact-HUD baseline | Driftjack prototype |
| --- | ---: | ---: |
| Actual measured flight | 305.041 s | 305.054 s |
| Driver interval samples | 18,223 | 18,241 |
| Mean interval-derived rate | 59.79 FPS | 59.83 FPS |
| p50 | 16.71 ms | 16.71 ms |
| p95 | 17.40 ms | 17.39 ms |
| p99 | 18.72 ms | 18.68 ms |
| Maximum interval | 210.60 ms | 50.23 ms |
| Intervals above 33.4 ms | 5 | 1 |
| Intervals above 100 ms | 1 | 0 |
| Peak sampled flight RSS | 92.06 MiB | 92.58 MiB |

This single pair meets the proposed 30 FPS / p95 33.4 ms / 512 MiB budgets, without proving
repeatability, worst-case coverage or a speedup. Telemetry is driver intervals,
not independent GPU/physical scanout latency; marker/RSS polling is quantized at
250ms. The frozen baseline binary was built before its compact-HUD commit/merge
and retains `ec9506b` dirty build metadata; all 155 recorded native source hashes
match merged main. Its identity was preserved, not relabelled as an `a5bece6`
release. The prototype's exact dirty-build fingerprint/source hashes are retained
with the receipts; a later local commit does not reidentify that binary.

The largest baseline gap, 210.6 ms at 265.238 s, occurred with no sprite code/asset and
without an RSS step in nearby samples. Other baseline gaps occurred at 72.47,
97.07,217.57 and 304.76 seconds. The prototype's 50.23 ms gap at 304.87 seconds is near
end capture; capture-I/O correlation is plausible, not proven. No corresponding
interior stall recurred in this single prototype sample. The data cannot identify
host/compositor/driver/I/O causes; none is asserted. Do not claim the art fixes
these gaps or the earlier legacy 118.5ms interval.

Runtime asset is 65,658 file bytes and 64KiB nominal RGBA texture storage, plus the
existing 18,432-byte font atlas. The new source master is 1,288,213 bytes (see exact
manifest/hash if regenerated). Only the runtime derivative is loaded; no PNG
source decoding or file I/O occurs per frame. One extra draw and 192 bytes of quad
vertices per frame remain bounded. GPU driver allocation/residency is not measured
by those nominal texture counts.

Client ASan/UBSan remains **inconclusive**: prior GCC13 internal crashes and lack
of an installed alternative are not resolved here. No compiler installation or
new sanitizer claim. Main/PR server-oriented sanitizer evidence does not establish
full SDL client runtime coverage. The prior legacy 118.5ms interval remains open.

## Remaining visual limitations

This is a flat lit raster, without 3D relighting or equipment-specific appearance.
Fine panel details lose definition at the roughly 37–47-pixel gameplay scale;
engine plumes are simple prototype VFX. Other world objects and legacy art are
unchanged. These limitations remain for owner visual review rather than being
represented as finished production artwork.

## Scope, evidence and next gate

All native graphical work uses disposable loopback TEST worlds and public
synthetic fixtures with real TLS and server-authoritative simulation. No real
pilot credential, auth profile, private state or credential-backed screenshot is
used. Runtime rosters/keys/saves, private archive references, builds and operational
evidence remain excluded from Git and review exports.

Source/runtime previews are art, offline fixtures are diagnostics, and live SDL
captures are gameplay; keep those labels distinct. Stop after validated local
commit and owner visual review. No push, merge, deployment or installed-client
change follows. Recommended next visual asset: an independently sourced or newly
generated Kepler station study matching the existing ring/docking language;
resource icons remain a later alternative. Neither is integrated in this task.
