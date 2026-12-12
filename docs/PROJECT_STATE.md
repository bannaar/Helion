# Helion project state

## Governing recovery status — 2026-12-12

Batch 14 is **NOT VERIFIED COMPLETE**; historical closure statements below are
retained reports and do not establish current verification. Batch 15 is **NOT
AUTHORIZED** and was not started. The Industrial Age overlay places G4 research
among future Batch 16 dependencies. This separately approved G4 slice does not
complete Batch 14 or authorize Batch 15/16 as a whole.

Current authority ends at one G4 review PR and a reviewable TEST upgrade package.
No merge, live PROVING migration/cutover, operational client change, G5, Commander
or Production. See the current handoff and G4 execution record for verified results.

## G4 Pulse Laser time research — in progress

Owner-authorized local work from `203a445` on `g4/pulse-laser-time-research`;
candidate0.2.6, industry schema2 and explicitly acknowledged time-research capability.
Only owned Kepler Pulse Laser originals and approved levels1–3 are in scope.
See [execution](development/G4_EXECUTION.md) and [design](design/G4_PULSE_LASER_RESEARCH.md).
Candidate verification and one review PR are authorized; no merge or operational
deployment during this resumption. Preserve
accepted0.2.5 TEST server/client and all credentials/state; Commander/Production and
unrelated expansion deferred. Existing graphics remain proposed prototype art.


## Current checkpoint: Kepler scene and interface presentation · 2026-12-10 UTC

Local `visual/kepler-scene-interface` continues unpublished Driftjack prototype
`d26cd19`, with one proposed Kepler station, three complementary asteroid sprites,
static stars/default-off optional grid, readable UI labels and an outfitting
preview. The Driftjack remains unchanged proposed art. No server/shared gameplay,
wire/save/ID, collision/docking/targeting, recipe or economic changes.

[Execution and limits](development/KEPLER_SCENE_PRESENTATION.md) distinguish actual
gameplay, offline fixtures, art previews and paired five-minute measurements.
Independent client/server validation uses disposable synthetic state. Full client
sanitizer coverage remains inconclusive. Local review only; no push, deployment,
operational client/PROVING access or accepted-release change. Preserve 0.2.5 TEST
source `bd4e249` and all credentials/state/recovery chains. G4, Commander and
Production remain deferred. See the [current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md).

## Historical checkpoint: Driftjack art prototype / local visual review · 2026-12-10 UTC

Compact-HUD PR #16 is merged at `a5bece6b98cdd175f76e54cab03be939a644d02b`;
main run 122 passed 60 native/40 configured sanitizer checks and TGZ/DEB packaging.
The local `visual/driftjack-art-prototype` adds one newly generated proposed
player sprite, bounded optional asset loading, cosmetic engine/damage feedback,
and unchanged-geometry fallback. [Execution](development/DRIFTJACK_ART_PROTOTYPE.md)
separates fresh checks, actual gameplay, fixtures and performance limits.

Eleven focused unit checks and five client/render regressions passed; independent
client/server builds, private staged asset lookup and legacy/fallback image
comparisons passed. Fresh 305-second flights show p95 17.40/17.39ms and peak sampled
RSS 92.06/92.58MiB. Timing gaps remain unresolved; client ASan/UBSan is inconclusive.
The art is a proposed local prototype, not approved canon or production artwork.
No archive image was admitted. Server authority, protocols, persistence, economy,
equipment and gameplay geometry are unchanged.

No publication, deployment or installed-client change is authorized. PROVING's
accepted 0.2.5 TEST source `bd4e249` and all state/credentials/backups remain untouched.
G4, further art integration, Commander and Production remain deferred.

## Historical checkpoint: compact core HUD / local review · 2026-12-09 UTC

G3 closure PR #15 merged normally at `ec9506b8c5b9607d24719524adb7cc29f58334ba`;
main run 119 passed native build/tests, sanitizer checks and packaging. The approved
seven-document tree and historical acceptance evidence were preserved.

The owner-authorized `visual/compact-core-flight-hud` change compacts core status,
contextual target/warning and action regions; H/mouse/Escape exposes secondary
information. [HUD execution](development/COMPACT_CORE_HUD.md) records exact scope,
local checks, genuine matching captures and performance limits. This is local-only
client work, not a new accepted release or deployment. Legacy, server simulation,
protocol/save formats, economics and authentication remain unchanged.

PROVING's commissioned 0.2.5 TEST, matching operational client/state and complete
rollback chains are untouched. G4 research values, artwork integration and later
visual scope remain proposals; Commander and Production stay deferred. Publication
and any operational upgrade require separate owner approval.

## Historical checkpoint: G3 operational acceptance PASS · 2026-12-09 UTC

G3-HOTFIX-001 is integrated on main `2f4da5cf5d00f2811626952cc8ff9e67e004c3ee`.
The owner-authorized recovery commissioned **0.2.5 TEST**, source `bd4e249`, on
PROVING with its matching native client. The actual graphical mining/refining/
component/laser route, claim and fitting passed: one identified laser, 1,243 GSC,
eight surplus units, exhausted purchased copy and unchanged other commanders.
The normal 720 productive seconds required 851.069 elapsed seconds including
restart and bounded-clock stalls; no timer, recipe, NPC or economic change was made.

Both transports passed replay/restart checks. Authenticated encrypted off-host
native snapshot/RESTORE, tamper rejection, exact conservation and restore replay
rejection passed. TEST remains ready and enabled; previous forensic and rollback
chains are preserved. See the [current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md)
and [incident closure](development/G3_HOTFIX_001.md). Earlier blocked dispositions
below are historical. No new native release is identified by these documentation
updates. G4 and graphics/art planning await owner review; their implementation,
Commander and Production remain deferred.

## Historical checkpoint: G3-HOTFIX-001 / operational acceptance blocked

G3 source remains integrated; PR #13 normally merged the approved upgrade documents
at synchronized main `df29fdcaa6a5888df74094f789e6edafe40e3e3c`.
Its push/PR/main runs 111/112/113 passed 57 native and 38 sanitizer checks plus
TGZ/DEB packaging. Those completed hosted results are reused, not rerun here.

The owner-authorized 0.2.4 TEST upgrade migrated and conserved existing holdings,
but final operational acceptance stopped when restart rejected a finite subnormal
velocity. TEST is intentionally stopped, not accepted or automatically rolled back.
[Incident G3-HOTFIX-001](development/G3_HOTFIX_001.md) records forensic preservation,
the narrow numeric repair and validation. The **0.2.5 TEST candidate** is local;
publication, merge and activation remain separate gates. No save migration or
normalization is part of this repair. Existing credentials, all commanders and
matching 0.2.3 rollback artifacts remain preserved. G4, Commander and Production
remain deferred. [Current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md).

## Historical checkpoint: G3 accepted on main / TEST upgrade proposed · 2026-12-08 UTC

The owner-authorized normal merge of [PR #12](https://github.com/bannaar/Helion/pull/12)
produced main `19dda03c239fba810304de28822e7c3f56b237d2` from previous main
`86475d67421e22c3037326474ff82595b22bbac9` and approved G3 head
`b4ba6cbf32dd770088bd6296dc2529799ae3bee6`. The complete tree equals the reviewed
candidate; the core checkout synchronized without overwriting work or branches.
G3 dependencies 5–8 implement one Kepler-only Pulse Laser route under the six
[approved decisions](design/INDUSTRIAL_AGE.md#g3-approved-decisions).

Push/PR runs 108/109 each passed 57 native checks, 38 ASan/UBSan checks and TGZ/DEB
packaging; full logs were inspected. Main [run 110](https://github.com/bannaar/Helion/actions/runs/48034146803) passed
57/57 native checks, 38/38 sanitizer checks and TGZ/DEB packaging on the exact merge.
[G3 execution](development/G3_EXECUTION.md) separates real full-duration graphical
acceptance, accelerated fixtures, interrupted attempts and hosted results.
No unaffected local tests or operational acceptance were repeated.

The local documentation follow-up records acceptance and proposes an
[exact-package 0.2.4 TEST upgrade](development/G3_TEST_UPGRADE.md), with explicit
[offline migration/recovery](development/G3_MIGRATION.md), matching client and
matching 0.2.3/pre-G3 snapshot rollback. It does not authorize installation.
The accepted **0.2.3 TEST** environment, state, TLS, startup and complete rollback
chain remain unchanged; [current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md)
retains installed identities and private recovery-reference names.

No follow-up publication, G3 operational upgrade or G4 implementation is authorized.
Commander, Production, general research, product markets and later industry remain
deferred. Historical accepted Batch 14 release 0.2.2 at `3a517042` keeps its identity;
main and documentation commits do not relabel existing packages. Earlier dated
records below retain their historical authorization and validation meaning.

## Historical checkpoint: G2 implementation accepted on main · 2026-12-07

The owner-authorized normal merge of [PR #10](https://github.com/bannaar/Helion/pull/10)
produced `73181326d68800d27cd944dd2e5f38e9f37a3a9a` from previous main `e1cdf1e`
and approved head `1cd8138`. The tree equals the reviewed G2 implementation.
Main [CI run 104](https://github.com/bannaar/Helion/actions/runs/47903840677) passed
50 native checks, 34 ASan/UBSan checks and TGZ/DEB packaging; full logs/steps were
inspected. [G2 execution](development/G2_EXECUTION.md) records acceptance and evidence.
Existing local results are reused; no unaffected local tests were rerun.

G2 dependencies 1–4 are complete and accepted as implementation. The core checkout
is synchronized; the local documentation checkpoint records acceptance and prepares
an [exact-package TEST upgrade proposal](development/G2_TEST_UPGRADE.md). The current
Compaq 0.2.2 TEST installation/state/packages/backups and historical accepted release
`3a517042` remain unchanged. The 0.2.3 TEST candidates are not installed or accepted
for operation. Upgrade execution and publication of this follow-up require owner
review. Commander, G3+, later batches and Production remain deferred/excluded.
Earlier dated checkpoint statements retain their historical meaning.

## Historical checkpoint: G1 complete on main / G2 proposed · 2026-12-05

The owner-authorized normal merge of [PR #9](https://github.com/bannaar/Helion/pull/9)
produced main `e1cdf1e60614b87688003ded5798402bea7bae7d` from `fcbe9bd` and approved
`0d281a5`. Its 464-file tree matches the reviewed G1 source exactly. Driftjack
model/new default names and UniNet labels are implemented; saved custom names,
IDs, protocol/save formats, acquisition, prices, statistics and rules are preserved.
Push/PR runs 99/100 each passed 47 native tests, 32 sanitizer tests and TGZ/DEB
packaging. Main run 101 also passed all 47 native/32 sanitizer tests and packaging
on the exact merge revision; see [G1 execution](development/G1_EXECUTION.md).

Local main is synchronized without overwriting work. The follow-up checkpoint on
`docs/g1-completion-g2-scope` updates documentation and the [G2 decision proposal](design/INDUSTRIAL_AGE.md#g2-scope-and-decisions-for-owner-review)
only; no new publication or engineering batch is authorized. [Current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md)
controls the next stop. G2–G12 and Batch 15/16 remain proposals. The original private
checkout, refs, stashes, recovery and accepted release artifacts remain preserved.
Native accepted release remains **0.2.2 at `3a517042`**.

Commander is deferred, not completed. Native companion functionality remains intact.
Gemini is the priority fallback; Antigravity/OpenCode provisioning is deferred.
Compaq read-only preflight awaits the working SSH alias. First Light, Shakedown
execution and Production remain separately gated. Historical records below retain
their original validation and authorization context.

## Historical checkpoint: Operation Nexus v1.2 · 2026-12-05

Batch 14 M0–M9 and G0/G0-R/G0-R1/G0-C are complete. The sanitized equivalent
checkpoint `14f5db7` is public on `nexus/public-sync-v1.1` under NEXUS-PUB-001.
Main remains unchanged. Public CI run 92 failed on the expired-certificate test
fixture; a local repair and consolidation are under review, not published.
[Current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md) and
[Nexus execution](development/NEXUS_EXECUTION.md) supersede dated authorization
statements below. Native release 0.2.2 and its accepted revision remain unchanged.

Nexus is maintenance/readiness, not a gameplay milestone. Alpha Readiness remains
selected; conditional PROVING read-only preflight awaits the owner's verified SSH
alias. First Light installation/activation, Shakedown, G1–G12, Batch 15/16 and
further publication require their applicable approvals. No physical readiness
or new native release is claimed. Earlier G0-C status below is historical.

## Historical G0-C accepted planning checkpoint · 2026-12-04

The following G0-C/Batch 14 snapshot preserves historical capabilities and gates,
including automatic dock sale, proposed AR-01 and then-unverified physical TEST.
G2 replaced automatic dock sale and implemented counted inventory/fitting;
First Light and the G2/G3 TEST checkpoints subsequently verified physical operation.
The accepted current status is recorded at the top of this document.

The owner reviewed G0. The accepted native release and the historical validation below still identify Batch 14. The pack's October M9-pending snapshot is superseded. The server currently supports generic ore, automatic dock sale, three cargo counters, ship-owned equipment definitions, four fitting addresses, onboarding XP, faction standings and station markets. Galaxy industry flags describe sites. Counted station inventory, processing facilities, blueprint assets, durable industrial jobs, professional ranks and product markets remain future work. The owner designated the Compaq 610 for TEST. Physical compatibility and multiplayer acceptance remain open.

See the [industrial design and decision register](design/INDUSTRIAL_AGE.md) and [current handoff](development/CURRENT_DEVELOPMENT_HANDOFF.md). G0 baseline audit is complete, G0-R planning reconciliation is accepted and G0-R1 corrective repair passed owner review. The Industrial Age planning checkpoint is accepted. G0-C authorizes final documentation validation and a local Git checkpoint only. Alpha Readiness remains selected, AR-01 awaits separate execution authorization, and G1–G12 remain proposed. Batch 15, Batch 16, physical deployment and publication remain unauthorized.

Status: 2026-12-01 owner closure directive. **M0–M9 COMPLETE; M9 PASSED.**
The accepted release is **0.2.2**, revision
`3a517042e03546cc202740dcf2b6fa59fce696bd`, source digest
`ca91908a78ba55297cb4ccab73d1f62e6f227fca09de80f30e5af32eb7ea0fa7`.
Six native builds, 184 regression invocations, 16 executable identity checks,
eight release packages, sanitizers, installation/upgrade/rollback and twelve
installed graphical journeys with 156 checkpoints passed. Hardware renderer,
direct steering/focus and the bounded gameplay soak passed. Both independent
encrypted recovery checkpoints passed; their sensitive locators remain in an
owner-held private handoff. This documentation closure does not rebuild or
relabel release artifacts.

Alpha Readiness is selected, planning only. AR-01 hardware preflight is proposed;
no Alpha Readiness implementation or Batch 15 is authorized. See the shared
repository handoff at `docs/development/CURRENT_DEVELOPMENT_HANDOFF.md` and the
[Alpha Readiness plan](development/ALPHA_READINESS.md). Publication, visibility
and licensing decisions remain open, so GitHub synchronization is deferred.

M9 began from verified M8
`a3c7802d42185d2e4dd6954791884eab56b6a0da`. The
[final audit/acceptance record](development/BATCH14_FINAL_ACCEPTANCE.md) identifies
repairs, clean-candidate evidence and intentionally retained limitations.

Current lore authority is [DraftComp8](lore/HELION_World_Bible_draftcomp8.txt) and
[canon sync v0.21](lore/HELION_CANON_CHANGELOG_AI_SYNC_v0.21.txt). Lore describes
the setting and approved future direction; source/tests and the
[execution record](development/BATCH14_EXECUTION.md) control implementation truth.
The present is 1087 AS, exactly 900 years after the 187 AS Severance. The M3
Known Space foundation contains exactly 200 persistent systems: 120
faction-controlled and 80 Zero Space (Commonwealth 27, Directorate 25, Compact 25,
Meridian 23, Synod 20). Riftspace content remains outside this count and future.
IGG is non-sovereign; UniNet, GSC, Crownspire, Ironstar Forge and Verdance are
current canon terminology. See the
[reconciliation](development/HELION_CANON_AND_DOC_RECONCILIATION_v0.21.md) for
retained technical IDs and current executable display terminology debt.

Helion's authoritative implementation and release path is the native C++17
SDL2/OpenGL client plus POSIX TLS server under `native/`. The browser prototype
remains in `src/` as legacy reference material and is not a peer authority
path, production universe, or part of the native release.

The native client is playable today. A commander can create an account or log
in through bounded graphical fields, launch from Kepler, fly with W/S/A/D
or arrows, mine ore from asteroid fields, return to station, dock, and receive
saved GSC and experience. The sector contains a second station, moving NPC
hauler traffic, other persistent commanders as server-owned contacts, a radar, a
rotating station, a procedural starter shuttle (`SIDEWINDER` compatibility ID), faceted ore
asteroids, engine exhaust, mining beam, and cockpit font. Contact positions are server-owned and
clients request a refreshed contact stream once per second. A client can use
`/contacts` to inspect the stream.

Trading is server validated while docked. `/buy food 1` and `/buy parts 1`
purchase supplies against station prices and hold capacity; `/sell food 1` and
`/sell parts 1` sell inventory. Station prices differ between Kepler and
Cinder. The graphical market supports quantity, buy, and sell controls;
the diagnostic console remains available. `F2` opens the profile view and
`F3` opens options. Authentication, chat,
profile queries, flight, contacts, mining, docking, and trading require login.

Progression is now playable: `/mission` shows the First Ore contract from the
Orion Extraction Group under Kepler Authority jurisdiction,
`/accept` starts it, and `/turnin` pays the reward after returning with ore.
`/upgrade engine` and `/upgrade hull` spend GSC at the station and advance
levels; engine levels increase authoritative acceleration and hull levels
increase maximum integrity. Asteroid impacts damage hulls based on impact
speed, disable ships at zero integrity, recover them at their station, and
require the docked `/repair` command before launch. Flight position, velocity,
dock state, hull damage, mined ore, and market cargo are written into the
owner-only save after control and economy changes, so a server restart resumes
the commander in flight.
Other clients receive live positions through `/contacts`, and the client
renders commander ships alongside NPC traffic.

Batch 13 adds an implemented eight-hull native registry, manufacturer/operator and
visual profiles, persistent owned ship instances, deterministic migration of
legacy `SIDEWINDER` records, active-ship selection, Small/Medium pad declarations, and
authoritative Kepler/Cinder shipyards. Hull cargo, acceleration, top speed,
handling, durability, fuel, mining compatibility, and price now affect the
native game. The cockpit shipyard browses specs and owned vessels and switches
only between ships physically stored at the current station. Exact definitions,
balance, persistence, and canon reconciliation are in `docs/native-ships.md`.

Transport is mandatory TLS 1.2 or newer. The server requires a certificate and
private key and never emits a plaintext greeting. The client validates trust,
expiration, and DNS/IP Subject Alternative Name before sending commands. Local
play generates a private loopback certificate automatically. The server uses
scrypt password hashes, owner-only save files, a stable save lock, bounded
line decoding, connection limits, timeouts, and atomic persistence.
Persistence files now carry a server-validated `development`, `test`, or
`production` environment identity. A mismatched process refuses the file;
untagged legacy state is accepted and atomically migrated only by the
backward-compatible development environment. This establishes state isolation,
with the M6 private TEST administration boundary and the M7 local Production
service lifecycle/health/backup/verification foundation. M7 now provides fail-closed
Production startup, owner-only local status/readiness and process metrics,
structured operational events, maintenance warning and bounded drain, durable
shutdown checkpoints, immutable verified Production backups, non-destructive
restore planning and portable headless systemd examples. Production backups are
separate from M6 TEST snapshots; no destructive Production restore exists. See
[Production operations](production-operations.md). M8 adds explicit release identity,
STABLE/TEST artifact channels, installed-package checks, TEST-first migration and
lifecycle rehearsal, verified backup-before-upgrade and same-format M7 binary
rollback. See [release/deployment](release-deployment.md) for supported boundaries.
M9 hardens session-bound broadcast delivery, bounded retained chat and persistence
size; no gameplay or transport format is replaced. Fresh M9 acceptance passed at
the exact release revision above; historical candidate reports are retained in
the final acceptance record.

The combined install includes `helion_server`, `helion_client`,
`helion-dev-cert`, `helion-play`, a desktop entry, icon, and documentation.
The local-play launcher/helper creates a private data directory, starts a TLS loopback server,
opens the client, and shuts the server down when the client exits. `--check`
validates the install without opening a window. Separate server-only and
client-only `.deb` and `.tar.gz` artifacts provide a two-machine installation.
This is not the planned full launcher with account flow, authorized environment
selection, update/repair, release channels and news/patch management; see
[alpha readiness](development/ALPHA_READINESS.md).
The server package has no SDL/OpenGL/X11 dependency; the client package has no
server private material. The [two-machine guide](compaq610-server-elitebook-client.md)
covers SAN identities, LAN and Tailscale binding, service setup, and backups.
Split-package installation, TLS rejection, and server restart have been tested
in isolated local environments; the actual Compaq operating system and
two-machine network path remain to be verified on site.

Native automated coverage includes flight/control physics, asteroid collision,
mining cooldown and capacity, docking rewards, market quantity/price/capacity
rules, contact serialization, protocol bounds, password hashing and legacy
migration, save locking, TLS certificate/hostname/IP validation, plaintext
rejection, graceful shutdown, installed launcher startup, saved login, file
permissions, and desktop asset installation.

The native slice also includes a server-authoritative Red Wake encounter,
pulse-laser combat, recovery, salvage rewards, multi-organization reputation,
and deterministic UniNet events. The current mining, trading, progression,
outfitting, combat, reputation, persistence, and contact loops form a
playable native career slice rather than a static client shell. Guilds,
stations, industry, capital construction, alien progression, and the later
World Bible phases remain design work.

The repository now has GitHub Actions for release builds, package creation,
full TLS/installer tests, and an AddressSanitizer/UndefinedBehaviorSanitizer
server build. The legacy OpenGL renderer intentionally remains dependency-light
and uses SDL2 plus procedural assets; GLAD, GLM, ImGui, and stb_ttf are not
required. The client requests OpenGL 3.0 compatibility first and safely falls
back to OpenGL 2.1 compatibility. On the verified target, Mesa 25.2.8 with
Intel HD Graphics 3000 and `crocus` provides accelerated OpenGL 3.3
compatibility and core contexts. The graphics foundation supports explicit
`--renderer auto`, `--renderer legacy`, and `--renderer core` selection. Auto
initializes hardware OpenGL 3.3 core first and recreates a clean legacy
context if initialization fails. Explicit core exits on failure. Core mode
enters the real client loop and renders copied Kepler presentation state with
GLSL 3.30: stations, asteroids, traffic, commanders, Red Wake contacts,
targeting, mining/fire feedback, geometric status indicators, a built-in
bitmap font, and a compact cockpit/HUD. The cockpit presents mission,
reputation, UniNet/recent-message, combat, mining, docking, and recovery
feedback without adding a second event system. Text is intentionally limited
to a bounded Latin bitmap alphabet; textures beyond the font atlas and model
loading remain future work. Batch 10 Intel HD 3000 X11 states use the optimized
glyph atlas path with bounded world/HUD/text geometry. Core mode now
also exposes bounded account/connection, station, market, mission, outfitting,
profile, UniNet, options, and graphics-diagnostic screens. These screens are
renderer-neutral copies of existing client data and queue existing server
commands; they do not introduce new gameplay rules or client-side authority.
Keyboard navigation is available with F1–F9, Up/Down, Enter, and Escape.

The native core client now presents a short replayable Kepler career arc:
First Ore → Kepler Supply → Red Wake Response. Orion Extraction Group issues
First Ore under Kepler Authority; the supply stage teaches Cinder purchasing
and delivery; the response stage uses the existing Red Wake pulse-laser
encounter. Rewards, standings, parts consumption, salvage, UniNet headlines,
onboarding dismissal, and the established-pilot completion marker survive
disconnect and restart through the compatible career extension. After
completion the commander remains free to mine, trade, refit, patrol, recover,
and read UniNet. Batch 12's guarded client acceptance path exercises the whole
career through one real SDL/OpenGL window, TLS server, and persistence file;
it restarts both processes and verifies free play and reward idempotence.
Historical Batch 12 evidence recorded a 600.015-second Intel HD 3000 X11/core
soak: 35,904 frames, 68 activity cycles, 8.254 ms average and 12.842 ms worst
measured renderer time, no OpenGL/SDL/render errors or disconnects, and
post-startup RSS remaining near 92 MiB. The same packaged-client acceptance
captured thirteen actual career checkpoints. This establishes a tested local
graphical vertical slice; the physical two-machine deployment is still an
on-site acceptance step.

Batch 10 replaces the earlier lit-pixel text expansion with one textured
six-vertex quad per visible glyph from a single 96x48 RGBA atlas. Diagnostics
now report glyphs, text vertices, indices, float components, VBO bytes, atlas
dimensions/bytes, text draw calls, CPU UI/text build time, and render time in
explicit units. On the Intel HD 3000, representative 960x600 states measured
about 0.20–0.38 ms per captured frame, with 248–364 glyphs, 1,488–2,184 text
vertices, 47,616–69,888 text bytes, and one atlas texture. This is a bounded
diagnostic comparison rather than a performance target. Core UI hit regions now
share the render layout and support mouse hover, click, and bounded scrolling.

## M8 release and upgrade workflow

See [native release/deployment/recovery](release-deployment.md) for 0.2.2 build identity,
STABLE/TEST artifact channels, installed manifests, package inspection, TEST-first
rehearsal and verified backup-before-upgrade. Production restore remains offline
verification/planning; no destructive restore is implemented. See the final acceptance record for M9 status.
