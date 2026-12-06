# Alpha readiness and launcher bridge

## Main source readiness checkpoint · 2026-12-05

Synchronized core main is normal PR #9 merge `e1cdf1e60614b87688003ded5798402bea7bae7d`.
Its 464-file tree matches the approved G1 source. Existing push/PR runs 99/100
passed native, sanitizer and packaging checks. [Main run 101](https://github.com/bannaar/Helion/actions/runs/47602631063)
also passed 47 native tests, 32 sanitizer tests and TGZ/DEB packaging on the exact
merge revision; see [G1 execution](G1_EXECUTION.md). This verifies the
published source checkpoint, not host installation or physical compatibility.
See [Nexus execution](NEXUS_EXECUTION.md) and the [current handoff](CURRENT_DEVELOPMENT_HANDOFF.md).

Repository synchronization and G1 are complete. G2 remains a proposal requiring
owner decisions and separate implementation authorization. PROVING
read-only preflight remains conditional on the owner-confirmed working SSH alias.
Verify its current OS, architecture, storage and runtime libraries after hardware
replacement; do not reuse old host assumptions. No service/network configuration,
credential provisioning or operational installation is authorized. First Light
and Shakedown remain separate gates.

## Current Nexus core readiness checklist

| Requirement | Current checkpoint |
| --- | --- |
| Main integration and CI | Complete: G1 normal merge `e1cdf1e`; main run 101 passed. |
| Repository/documentation synchronization | G1 merged; core main synchronized. Documentation follow-up remains local. |
| EliteBook tools and agent continuity | Core native toolchain verified; Gemini CLI priority fallback; Antigravity/OpenCode provisioning deferred; independent of the G2 decision gate. |
| Compaq access and preflight | Await owner-confirmed working SSH alias; observe current OS/storage/runtime after replacement. |
| Optimization and TEST server preparation | Planning only until observed host facts support a reviewed scope; no operational activation. |
| Commander | **Deferred, not completed and excluded from Nexus acceptance.** Preserve repair/evidence; stop Android/download/device/publication work. |

Existing native companion protocol functionality stays intact. Commander may be
resumed later only under a new owner scope. Earlier overlays below are dated provenance.

## Nexus readiness overlay · 2026-12-05

Nexus v1.2 authorizes FORGE review and conditional read-only PROVING preflight
once the owner confirms SSH connectivity and the verified host alias. This is
not authorization to install or activate either HELION component. Keep raw host,
network and user evidence owner-only; grant no unrestricted root to agents.

Alpha Readiness remains selected. Operation First Light is the proposed separately
authorized TEST installation/activation checkpoint after Nexus readiness. Operation
Shakedown is proposed physical multiplayer and recovery/performance acceptance
after First Light. Neither is started or authorized. AR-01 collection requirements
below still apply; its older pending-authorization text is superseded only by the
conditional read-only scope above. See [Nexus execution](NEXUS_EXECUTION.md).

Status: selected next milestone, **planning only**, under the 2026-12-01 owner
closure directive. Batch 14 M0–M9 and fresh M9 acceptance are complete for release
0.2.2 at `3a517042e03546cc202740dcf2b6fa59fce696bd`. Both independent encrypted
recovery checkpoints passed. Alpha Readiness implementation remains unstarted;
AR-01 below is a proposal awaiting separate authorization. No launcher, host
installation, service change or deployment is authorized by this document. See
the [roadmap](HELION_ROADMAP.md) and
[shared current handoff](CURRENT_DEVELOPMENT_HANDOFF.md).

## Proposed milestone charter

Use the existing authoritative C++ server, SDL2/OpenGL client, verified TLS,
server-controlled TEST admission, persistent progression and accepted packages.
Preserve DEVELOPMENT/PRIVATE TEST/PRODUCTION isolation. Existing local automated
and installed hardware acceptance does not establish physical two-machine or
multi-player readiness. The full launcher and other improvements below remain
future work, not prerequisites that have already been implemented.

| Proposed gate | Required observation before closed alpha |
| --- | --- |
| AR-01 hardware preflight | Read-only Compaq and EliteBook inventory, dependency compatibility, resources and approved LAN identity; no installation |
| Independent installation | Separately authorized TEST server and native client installations; exact package identities and component separation |
| Secure LAN and admission | Verified SAN/trust, explicitly selected TEST environment, isolated state/TLS/invitations, least privilege and no public exposure |
| Physical multiplayer/progression | Another separately controlled client on a distinct physical device; mutual contacts, authoritative interactions, career, persistence and no duplicate rewards |
| Operations and recovery | Approved service ownership, health/drain/shutdown, independent backup/restore rehearsal and restart/reconnect observations |
| Performance/player evaluation | Agreed session/load and device budgets; frame-time percentiles, latency, CPU/RSS/save costs and observed onboarding/control/usability findings |

Closed-alpha entry requires all approved gates to pass, invited testers, explicit
reset/maintenance expectations, recovery/support ownership and a separately
approved session plan. A longer session or larger population requires its own
agreed limits; the accepted 120-second M9 soak is not a sustained multi-user
capacity certificate. Production alpha requires a later authorization.

## AR-01 proposed hardware preflight

**Proposed owner prompt, pending explicit authorization to resume collection**

> Perform AR-01 read-only on the explicitly identified Compaq 610 TEST host and available EliteBook evidence. Record OS, architecture, CPU, RAM/swap, storage headroom, runtime/package compatibility, service availability and wired LAN/TLS identity feasibility. Report pass, blocked or unknown per prerequisite, second physical client availability and the smallest proposed follow-up. Keep identifying evidence private. Stop before installing packages, launching software, changing services or networking, or opening any Production state.

The [TEST-only installation proposal](../compaq610-server-elitebook-client.md) is a later review item. AR-01 ends with the hardware verdict.

Assignment after owner authorization: collect read-only observations of the
Compaq's actual architecture, OS/support status, CPU, memory/swap, disk capacity,
runtime libraries, service availability and existing network configuration. On
the EliteBook, confirm installed client identity, accelerated renderer and resource
headroom without repeating the accepted M9 matrix. Record observations privately;
do not put host addresses, usernames, credentials or private locators in Git.

Check the accepted amd64 server package dependencies against the actual Compaq:
glibc >= 2.38, libstdc++6 >= 13.1 and libssl3t64 >= 3.0.0, plus declared runtime
requirements. A TGZ package has the same ELF runtime constraints. Stop on a
mismatch and propose a separately authorized compatible build; do not replace
system libraries. Identify an approved stable LAN DNS/IP identity and certificate
SAN plan. Inspect configuration only: no scanning unrelated hosts, credential
provisioning, package installation, service/firewall changes or deployment.

Identify the second physical client/tester before claiming physical multiplayer.
Compaq-as-server and a single EliteBook client are insufficient. Deliver a
compatibility/resource verdict, remaining blockers and an exact proposed next
installation assignment. AR-01 itself remains NOT RUN by this closure.

## Existing helper and future launcher bridge

The combined native package already includes `helion-play`, a local-play helper:
it prepares a private loopback certificate, starts a DEVELOPMENT server and client,
and stops the server when the client closes. `--check` performs an installation
smoke check. The split client has a configured connection helper/desktop shortcut.
The native client already has account creation/login. These tools are distinct
from the planned full player launcher and do not implement its account/update UX.

The future full launcher may provide:

- account/login flow and a separately designed secure session/pairing experience;
- authorized server/environment selection with clear Production versus PRIVATE
  TEST presentation; a client selection never grants invitation or role access;
- server status and maintenance messages;
- build/version checks, STABLE/TEST release channels and compatible client launch;
- updates, repair/verify and patch management with recoverable failure behavior;
- bounded diagnostic collection, launch configuration and news/status.

M6 already supplies server-controlled environment/channel identity, not a finished
release/update service or client-side channel admission policy. M7 supplies local
health/maintenance hooks, not a public launcher status API. M8 established release/recovery
rehearsal; M9 completed final acceptance. A bridge still requires separate
authorization; their existing gates are not replaced by this plan. Future authentication, distribution,
update integrity and diagnostics need explicit security/privacy design. Keep
credentials out of arguments, news and diagnostic bundles.

Recommended alpha progression, subject to separate approval:

1. Internal TEST: deterministic regression, operational/recovery rehearsal and
   developer-led sessions on isolated noncanonical state.
2. Trusted closed alpha on PRIVATE TEST: invited users, resettable progression,
   clear maintenance/reset expectations and no implicit DEV_ADMIN access.
3. Small persistent Production alpha: canonical progress only after Batch 14
   acceptance and successful backup/upgrade/recovery rehearsal with explicit
   operational ownership and player-facing limitations.
4. Expanded closed alpha: grow population after observing stability, authority,
   persistence and support/recovery behavior.
5. Later wider alpha: expand reach only on measured readiness and separate approval.

Companions and cognitive providers are optional future extensions; players must
not need them. A local native session can run without internet; playing on remote
Production requires network access. The browser under `src/` remains legacy
reference and does not become an alternate alpha backend.
