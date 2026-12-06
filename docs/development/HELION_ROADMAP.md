# HELION roadmap

## Active engineering checkpoint: G1 · 2026-12-05

Repository synchronization is complete at normal PR #8 merge `fcbe9bd`; existing
push/PR/main runs 96/97/98 passed. This supersedes earlier pending-sync statements.
G1 alone is now explicitly owner-authorized: Driftjack/UniNet presentation,
new defaults and compatibility regressions, followed by a local commit and owner
publication review. See [G1 execution](G1_EXECUTION.md) and [handoff](CURRENT_DEVELOPMENT_HANDOFF.md).

| Next gate | Status / required authorization |
| --- | --- |
| G1 | Locally implemented and verified; local commit/diff and PR proposal await owner publication review. |
| G2–G12 / Batch 15–16 | Proposed engineering only; G1 grants no later implementation permission. |
| FORGE agent continuity | Gemini CLI priority fallback; Antigravity/OpenCode provisioning deferred; no blocker to G1. |
| PROVING preflight | Read-only after owner-confirmed working SSH alias; no install/service/network changes. |
| First Light / Shakedown | Separate operational authorizations after readiness acceptance. |
| Commander | Deferred, not completed; preserve repair `2d6d598` and evidence. Native companion code remains. |

Alpha Readiness remains the operational envelope. Prior sequencing and dated
status below are historical; this section controls the current engineering gate.

## Historical Nexus and operational gates · 2026-12-05

This section supersedes earlier synchronization/authorization status, retaining the
accepted Industrial Age sequencing below. Batch 14 is complete; G0 planning is
accepted. G1–G12 are proposals and Batch 15/16 remain unauthorized.

| Gate | Current status / exit requirement |
| --- | --- |
| Nexus public synchronization | Exact 14f5db7 published under NEXUS-PUB-001; all 459 files verified; CI run 92 failed on an expired-certificate fixture. |
| Nexus consolidation | Local integration of public checkpoint and legitimate main history, provider-independent instructions, canon synchronization and fixture repair. Owner review and passing validation precede any further remote change. |
| Nexus readiness / AR-01 | FORGE toolchain audit; PROVING read-only preflight conditional on owner-confirmed SSH alias. No installation. |
| Operation First Light | Proposed next installation/activation gate after Nexus readiness and explicit owner authorization; isolated TEST only, using reviewed compatible packages and TLS/admission/service/backup procedures. |
| Operation Shakedown | Proposed physical multiplayer, persistence, recovery and bounded performance evaluation after First Light acceptance and an approved session plan. |
| Industrial Age G1–G12 | Separate design/implementation authorizations after operational priority; dependency ordering below remains intact. |

No gate implies permission for another. First Light, Shakedown, Production,
Batch 15/16 and later publication remain unauthorized. See
[Nexus execution](NEXUS_EXECUTION.md) and [current handoff](CURRENT_DEVELOPMENT_HANDOFF.md).

## Industrial Age overlay · 2026-12-04

G0 is complete. The owner accepted G0-R reconciliation and the passed G0-R1 repair. G0-C closes the accepted Industrial Age planning checkpoint with a local documentation commit. G1–G12 remain proposed engineering assignments; Batch 15, Batch 16, physical deployment and publication remain unauthorized. The gates below group dependencies across the existing future batches. Each needs its own owner scope and acceptance. Alpha Readiness retains operational priority.

| Gate | Proposed placement and dependency |
| --- | --- |
| AR-01 | Next operational proposal. Inventory the designated TEST host before considering installation. |
| G1 | First proposed code checkpoint, separately scoped presentation work before fitting changes. |
| G2 | Batch 15 outfitting / Batch 16 inventory prerequisite. Agree migration and slot mapping first. |
| G3 | Batch 16 first complete industrial slice after G2 acceptance and recipe approval. |
| G4–G5 | Batch 16 research, copying, recovery and professional achievements after durable assets and events. Alien content also needs Batch 18+ canon review. |
| G6–G8 | Batch 15 ship systems, combat and outfitting with Batch 16 equipment, ammunition, salvage and recipe dependencies. Travel needs a separate navigation design. |
| G9 | Batch 16 product markets and Batch 17 NPC production using accepted recipes and economic telemetry. |
| G10 | Future companion/launcher integration after scope, privacy and API decisions. |
| G11 / G12 | Separate TEST release rehearsal, then separately approved Production commissioning after TEST acceptance. AR-01 alone satisfies neither gate. |

[Design decisions and proposed G1–G3 acceptance](../design/INDUSTRIAL_AGE.md) · [AR-01 scope](ALPHA_READINESS.md#ar-01-proposed-hardware-preflight)

Status: 2026-12-01 owner closure directive, after accepted fresh M9 validation
and both independent encrypted recovery checkpoints. This is direction
and sequencing, not authorization to begin another milestone. Implementation
evidence lives in [BATCH14_EXECUTION.md](BATCH14_EXECUTION.md) and the source/tests;
lore authority is [DraftComp8](../lore/HELION_World_Bible_draftcomp8.txt).

| Stage | Status / direction |
| --- | --- |
| Batch 14 M0–M7 | Complete, including M7 Production Operations and Service Lifecycle |
| Batch 14 M8 | Complete: Deployment, Packaging, Migration, Release and Recovery |
| Batch 14 M9 | Complete: Final Hardening, Security Review, Documentation Reconciliation and Batch 14 Completion |
| Alpha Readiness | Selected next milestone; planning only; AR-01 hardware preflight proposed in [ALPHA_READINESS.md](ALPHA_READINESS.md) |
| Full launcher bridge | Future, separately authorized design and implementation |
| Batch 15 | Future Ships, Systems, Combat, Outfitting and AI Cores |
| Batch 16 | Future Equipment Economy, Manufacturing, Salvage and Industry |
| Batch 17 | Future Missions, NPC Careers and Shared World Activity |
| Batch 18+ | Future Riftspace, Xenotech and Sovereign Intelligence |

Batch 14 is complete; see [final acceptance](BATCH14_FINAL_ACCEPTANCE.md).
Alpha Readiness implementation and Batch 15 are not started and require explicit
owner authorization. The [shared current handoff](CURRENT_DEVELOPMENT_HANDOFF.md)
records the accepted release and remaining prerequisites. Publication, licensing
and repository visibility remain owner decisions; GitHub synchronization is deferred.
Future entries are directional and may need separate design and acceptance gates;
they are not claims of implemented gameplay.

M8 builds on M7's service lifecycle, packages, persistence loader, verified backups
and non-destructive restore planning. It adds release/build identity, STABLE/TEST
artifacts, installed-package inspection, TEST-first migration/deployment rehearsal,
backup-before-upgrade, failure/recovery checks and bounded restart validation;
see [release/deployment](../release-deployment.md). Destructive Production restore
remains unsupported.
M9 completed the hardening, security, regression, sanitizer, package,
binary/legacy graphical and documentation acceptance gate.

The [future Ship AI Core design](../design/SHIP_AI_CORES.md) extends the validated
native server/client, equipment and protocol boundaries. It does not authorize
an equipment rewrite, combat expansion, provider integration or AI implementation
during Batch 14.
