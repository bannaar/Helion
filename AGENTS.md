# HELION engineering instructions

## Current checkpoint: G4 candidate review PR only — 2026-12-12

The latest owner resumption authorizes finishing the existing G4 candidate,
verification, documentation, local commits and one review PR. It supersedes the
previous completion-through-playable-TEST boundary for this resumption. Do not
merge, stop, upgrade, migrate or alter live PROVING or operational clients. Prepare
the concrete TEST cutover package for owner review only. Read [execution](docs/development/G4_EXECUTION.md),
[design](docs/design/G4_PULSE_LASER_RESEARCH.md), [migration](docs/development/G4_MIGRATION.md)
and the current handoff. Preserve all existing work, evidence and installations.

**Batch 14 is NOT VERIFIED COMPLETE. Batch 15 is NOT AUTHORIZED and was not started
by this work.** Earlier closure claims below are historical reports, not a current
verified completion verdict. G4 is the separately approved Industrial Age research
slice, mapped by the roadmap to future Batch 16 dependencies; it does not close
Batch 14 or authorize another batch.

Preserve approved levels/fees/times, transactional locking, immutable snapshots,
TEST/STABLE isolation and all security checks. No G5, additional products/tracks,
Commander or Production. Local/hosted graphical fixtures are accelerated; normal-
duration physical TEST acceptance remains an upgrade gate, not completed evidence.
Credential-backed captures stay disabled. Client sanitizers remain inconclusive;
art remains prototype. Upgrade readiness requires passing CI, authenticated fresh
backup/restore and migration rehearsal, matching rollback binaries/state, and the
required root-owned cutover receipt. Missing gates must remain explicitly missing.

## Historical checkpoint: Kepler scene/interface presentation · 2026-12-10 UTC

The owner authorized a bounded local scene milestone continuing unpublished
Driftjack prototype `d26cd19883259db9c7902e9587d88b0c56d349b1` on separate branch
`visual/kepler-scene-interface`. Preserve that dependency and all existing work.
Read [execution](docs/development/KEPLER_SCENE_PRESENTATION.md) and the
[current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md).

Scope: retain the proposed Driftjack, one new original Kepler station, three
asteroid variants, subdued deterministic stars, default-off optional grid, and
bounded interface label/readability cleanup. All art remains proposed, not canon
or production approval. Preserve simulation, docking/collision/targeting,
industrial rules, IDs/wire/save fields, controls and pending/ownership gates.

Validate only in disposable synthetic local TEST state. Credential-backed
captures remain disabled. Client ASan/UBSan remains inconclusive unless freshly
verified. Stop after validated local commits and owner visual review: no push,
merge, deployment, installed-client or PROVING change, compiler/system upgrade,
G4, Commander or Production work. Preserve accepted operational 0.2.5 TEST source
`bd4e249`, original private checkout, credentials/state/startup and recovery chains.

## Historical checkpoint: Driftjack art prototype / local review · 2026-12-10 UTC

Compact-HUD PR #16 merged normally at `a5bece6b98cdd175f76e54cab03be939a644d02b`;
main run 122 passed 60 native/40 configured sanitizer checks and TGZ/DEB packaging.
Full client ASan/UBSan remains inconclusive, explicitly acknowledged by the owner.
The separately authorized `visual/driftjack-art-prototype` work uses one new
text-generated proposed sprite, minimal core integration and disposable local
TEST validation. See [execution](docs/development/DRIFTJACK_ART_PROTOTYPE.md) and
[current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md).

Stop after local validated commit and owner visual review. No push/merge/deploy,
installed-client or PROVING changes, compiler installation, G4, additional artwork
integration, Commander or Production work. New imagery is proposed prototype art,
not canon/production approval; archive material stays reference-only outside Git.
Preserve accepted operational 0.2.5 TEST source `bd4e249`, original private checkout,
credentials, startup, state and all recovery chains. Earlier checkpoints below
are historical; latest explicit owner authorization controls the boundary.

## Historical checkpoint: compact core flight HUD / local review · 2026-12-09 UTC

G3 closure [PR #15](https://github.com/bannaar/Helion/pull/15) merged normally at
`ec9506b8c5b9607d24719524adb7cc29f58334ba`, preserving the reviewed closure tree.
Main run 119 passed build, tests, sanitizers and packaging. The owner separately
authorized the compact **core** flight HUD on `visual/compact-core-flight-hud`.
See [HUD execution](docs/development/COMPACT_CORE_HUD.md) and the
[current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md) for local evidence
and the stop boundary. Legacy rendering, gameplay, protocols and saves are unchanged.

Stop after the scoped local commit/review. No HUD push/PR or operational upgrade
is authorized. Preserve accepted PROVING 0.2.5 TEST (source `bd4e249`) and all state,
credentials, startup and rollback evidence. G4 values remain proposals; no G4,
production artwork integration, Commander or Production work. Earlier checkpoints
below are historical and cannot override this owner-authorized scope.

## Historical checkpoint: G3 operational acceptance PASS · 2026-12-09 UTC

The owner-approved G3 recovery and physical acceptance are complete. PROVING is
operational on **0.2.5 TEST**, source `bd4e249`, with the matching FORGE client.
Main is `2f4da5cf5d00f2811626952cc8ff9e67e004c3ee`. Follow the
[shared handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md) for acceptance,
installed identities and recovery boundaries. Preserve active state, TLS/admission,
automatic startup, encrypted forensic evidence and the matching 0.2.3 rollback chain.

Earlier recovery/activation gates below are historical and superseded by this
accepted checkpoint. No further deployment, publication or gameplay expansion is
authorized. G4 and graphics/art improvements are next **planning** priorities;
implementation, Commander and Production remain deferred. Codex remains primary;
Gemini is the priority fallback. Antigravity/OpenCode provisioning remains deferred.

## Historical checkpoint: G3-HOTFIX-001 local repair / TEST stopped

The owner authorized the bounded [persistence hotfix](docs/development/G3_HOTFIX_001.md)
from verified main `df29fdc`. Frozen 0.2.4 TEST state was preserved with authenticated,
byte-exact off-host forensic restoration before source changes. Both floating
snapshot readers now accept legitimate finite subnormals without weakening strict
rejection. Candidate version is **0.2.5 TEST**, with unchanged schema/protocol.

Follow the [shared handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md).
PROVING must remain stopped; do not edit its save, install/activate candidates,
publish or merge without separate owner approval. G3 operational acceptance is
incomplete. Preserve all commanders, original packages and the 0.2.3 rollback chain.
G4, Commander and Production remain deferred. Codex is primary; Gemini priority
fallback; Antigravity/OpenCode provisioning remains deferred.

HELION is a native C++17 authoritative persistent server and SDL2/OpenGL client
under `native/`. The browser `src/`, Grok scaffold and Vercel output are historical
reference. Do not create a competing runtime, database or game authority.
The [original App Builder instructions](docs/history/AGENTS_GROK_APP_BUILDER_2026.md)
are preserved for historical browser work and do not control native engineering.

## Historical checkpoint: G3 accepted on main / TEST upgrade proposed · 2026-12-08 UTC

The owner authorized publication and normal merge of [PR #12](https://github.com/bannaar/Helion/pull/12).
Synchronized main is `19dda03c239fba810304de28822e7c3f56b237d2`, preserving the
exact approved `b4ba6cbf32dd770088bd6296dc2529799ae3bee6` tree and both parents.
G3 dependencies 5–8 implement only the approved Kepler Pulse Laser route.
Push/PR runs 108/109 each passed 57 native checks, 38 sanitizer checks and TGZ/DEB
packaging. Main [run 110](https://github.com/bannaar/Helion/actions/runs/48034146803) passed
57/57 native checks, 38/38 sanitizer checks and TGZ/DEB packaging on the exact merge.

The active local follow-up is `docs/g3-acceptance-test-upgrade`: acceptance,
roadmap/handoff and the [0.2.4 TEST upgrade proposal](docs/development/G3_TEST_UPGRADE.md).
Read [G3 execution](docs/development/G3_EXECUTION.md),
[migration/recovery](docs/development/G3_MIGRATION.md) and the
[current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md).
No follow-up publication, operational upgrade or G4 implementation is authorized.

Preserve working Compaq **0.2.3 TEST**, matching client, credentials, state,
automatic startup and all rollback backups. The local 0.2.4 TEST tarballs are
uninstalled candidates, not accepted operational packages. Commander, Production
and later industry remain deferred. Codex primary; Gemini priority fallback;
Antigravity/OpenCode provisioning deferred. Historical release evidence and dated
authorization records below retain their original meaning.

## Historical checkpoint: G2 accepted on main / TEST upgrade proposed · 2026-12-07

The owner accepted G2 dependencies 1–4 and authorized the normal merge of PR #10.
Main is `73181326d68800d27cd944dd2e5f38e9f37a3a9a`, with the approved G2 tree.
Main CI run 104 passed 50 native checks, 34 ASan/UBSan checks and TGZ/DEB packaging;
see [G2 execution](docs/development/G2_EXECUTION.md). The core checkout synchronized
safely; existing branches, private checkout and recovery evidence are preserved.

Current work is the local acceptance/handoff documentation checkpoint and a
[TEST-upgrade proposal](docs/development/G2_TEST_UPGRADE.md). Its exact TEST
artifacts are local candidates, not an installation authorization or a new
accepted operational release. Do not publish this follow-up without owner review.
Keep the commissioned Compaq 0.2.2 TEST installation/state/packages/backups unchanged.
Commander and G3+ remain deferred. No deployment, active migration, Production,
new gameplay or later batch work is authorized. Current handoff controls the stop.
Earlier dated authorization statements below are historical.

## Historical checkpoint: G1 merged / G2 planning · 2026-12-05

The owner authorized normal merge of [PR #9](https://github.com/bannaar/Helion/pull/9).
Main is `e1cdf1e60614b87688003ded5798402bea7bae7d`, parents `fcbe9bd` and approved
`0d281a5`; its tree equals the approved G1 source. Existing push/PR runs 99/100
passed native, sanitizer and packaging checks. Main run 101 passed 47 native
tests, 32 ASan/UBSan tests and TGZ/DEB packaging; see
[G1 execution](docs/development/G1_EXECUTION.md) for inspected evidence.

G1 is complete on main. Current work is a local documentation checkpoint and
concise G2 proposal only. [Current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md)
and the [G2 decisions](docs/design/INDUSTRIAL_AGE.md#g2-scope-and-decisions-for-owner-review)
control the next stop. Do not implement G2 or publish this follow-up without
separate owner authorization. Preserve all branches and recovery evidence.
First Light, Production, G2–G12 and Batch 15/16 remain unauthorized. Gemini is the
priority fallback; Antigravity/OpenCode provisioning is deferred. Conditional
Compaq read-only preflight still needs the owner's confirmed working SSH alias.

Owner scope update: **Commander is deferred, not completed**, and is outside
current Nexus acceptance. Stop its repair, Android tooling/dependency downloads,
APK/device testing and publication. Preserve its repository, `2d6d598`, tests,
documentation and recovery evidence. Existing native companion protocol code
and server behavior remain intact; this deferral authorizes no removals.

## Read before work

1. Latest explicit owner authorization and [current handoff](docs/development/CURRENT_DEVELOPMENT_HANDOFF.md): scope and stop boundary.
2. [Project state](docs/PROJECT_STATE.md), [roadmap](docs/development/HELION_ROADMAP.md) and [Nexus execution record](docs/development/NEXUS_EXECUTION.md): current checkpoint and evidence.
3. [World Bible DraftComp8](docs/lore/HELION_World_Bible_draftcomp8.txt), [canon sync v0.21](docs/lore/HELION_CANON_CHANGELOG_AI_SYNC_v0.21.txt) and [reconciliation](docs/development/HELION_CANON_AND_DOC_RECONCILIATION_v0.21.md): canon and compatibility rules.
4. Actual source/tests, [Batch 14 execution](docs/development/BATCH14_EXECUTION.md) and [final acceptance](docs/development/BATCH14_FINAL_ACCEPTANCE.md): implemented behavior and historical validation.

World Bible controls lore, source/tests control implementation, owner authorization
controls execution. Historical goals and handoffs are provenance. Approved future
design is not implemented behavior; candidate balance and names require approval.

## Shared agent continuity

Official order: **Codex CLI primary; Gemini CLI secondary; Google Antigravity
tertiary; OpenCode additional reserve**. All resume from the same handoff and
execution record. Do not create provider-specific competing state documents.
Confirm branch, HEAD, index, working tree and authorization before editing. Preserve
unrelated files, `.agents/`, `plugins/`, stashes, worktrees, backups and original
history. Record exact commands, revisions, new results, limitations and next gate.
Do not claim historical tests as fresh or local tests as physical acceptance.

## Engineering invariants

- Preserve server authority, TLS 1.2+ certificate trust and identity checks, bounded protocols, native persistence and backwards compatibility.
- Preserve DEVELOPMENT/TEST/PRODUCTION isolation, private state and credentials, invitation policies and least privilege. Never grant development agents unrestricted root.
- Use Driftjack, UniNet, GSC, IGG, Crownspire, Ironstar Forge, Verdance and Zero Space in maintained canon. Preserve saved custom spacecraft names and machine IDs such as `SIDEWINDER`, `sidewinder`, `GALNET`, `corp.titan` and `credits` until an explicit migration.
- Do not add passive skill training, skill points, skill injectors or queues. Career achievements, faction reputation and professional certifications are separate.
- Keep private recovery locations, workstation paths, runtime data, password verifiers, credentials and owner-only evidence out of tracked files and publication history.
- Do not install tools, change networking/services, deploy, publish, push, merge remotely, change licensing/visibility or delete/rewrite branches without the applicable owner authorization.

## Validation and current boundary

Follow `CMakeLists.txt`, `.github/workflows/native.yml` and
[release/deployment](docs/release-deployment.md). Native Debug builds use
`cmake -S . -B build-native -G Ninja -DCMAKE_BUILD_TYPE=Debug` and
`cmake --build build-native --parallel 2`. With FORGE's verified working display,
run `ctest --test-dir build-native --output-on-failure`. Headless CI instead uses
`HELION_HEADLESS_SOFTWARE_GL=1 xvfb-run -a ctest --test-dir build-native --output-on-failure`.
Xvfb is not installed on FORGE; do not install it or claim a headless result
without authorization. Record the actual display/renderer used.
Use a separate server-only build with `-DHELION_BUILD_CLIENT=OFF
-DHELION_SANITIZERS=ON`, then `ASAN_OPTIONS=detect_leaks=1 ctest` in that build.
Run applicable security, packaging and installation checks in disposable isolated
state; do not point tests at operational TEST or Production state.

## Historical pre-merge authorization record

NEXUS-PUB-001 authorized only public commit `14f5db77d1b1dac5b59d2ad787807c5a234c3d0f`
on `nexus/public-sync-v1.1`; it does not authorize later publication. Nexus v1.2
permits local consolidation, the scoped Commander repair and FORGE readiness review.
PROVING read-only preflight waits for owner-confirmed SSH connectivity and host alias.
**Operation First Light, TEST activation, Batch 15, Batch 16 and gameplay expansion
remain unauthorized.** Main integration and all subsequent pushes need owner review.
