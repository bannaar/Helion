# Operation Nexus execution and review record

## Synchronization closure · 2026-12-05

[PR #8](https://github.com/bannaar/Helion/pull/8) normally merged approved six-file
checkpoint `09936c7c12447f7ebf0ccb610fa00f810c738631` into main
`fcbe9bd5ee4d95371b64f9c871d41918635f5f73`, tree
`fdd394713e53c8942d7861ec8f11834e31e53865` (463 files verified).
Existing CI runs 96 (push), 97 (PR) and [98 (main)](https://github.com/bannaar/Helion/actions/runs/47574363052)
each passed 47 native and 32 sanitizer tests plus packaging. Private refs,
stashes, checkout and sealed recovery evidence were preserved; only approved
public documentation was published. The synchronization task is closed.
Excluded artwork/archives and unresolved licensing materials, Restart Kit/development
pack provenance, the separate browser prototype, and private runtime/audit/recovery
material remain outside public source, retained for separate owner disposition.

G1 is now a separately authorized local presentation checkpoint; see
[G1 execution](G1_EXECUTION.md). Commander remains deferred. No deployment,
First Light, Production or G2–G12 authorization follows from synchronization.
Earlier sections record their historical next gates and CI evidence.

## NEXUS-MERGE-001 main acceptance · 2026-12-05

Immediately before merging [PR #7](https://github.com/bannaar/Helion/pull/7), the
approved head `7a7232dcda54ccbbf930609be3613859e106de5b` and main
`41b21607db7179cf24b73c17c2d742df3febd1e6` matched the owner's authorization.
All four PUB002 checks remained successful; there were no reviews, comments or
unresolved threads. Automatic branch deletion was disabled. The API used normal
merge with the exact expected head, preserving both public histories.

Result: **`b3d5233f2ab6c272cc8f292dd56210c353752cd8`**, parents `41b2160` and `7a7232d`, tree
`28a5b623a74ec22267f36291e983c85f4683bc5d`. The commit and fresh main clone match
all 463 files in the reviewed publication manifest. Only main moved; all 12
existing remote branches remain. Original private refs/stashes/worktrees and
sealed recovery evidence are intact. No private recovery/runtime content was uploaded.

[Main run 95](https://github.com/bannaar/Helion/actions/runs/47569201854) passed
build-test job `145827878191` (47 tests plus TGZ/DEB packaging) and sanitizers job
`145827877959` (32 tests). Both job logs checked out the exact resulting main
commit, and every step succeeded. These are 79 fresh hosted invocations, separate
from PUB002 [push 93](https://github.com/bannaar/Helion/actions/runs/47566399833)
and [PR 94](https://github.com/bannaar/Helion/actions/runs/47566469302), each with
47+32 tests. Historical run 92 remains failed evidence at its original revision.

No new native runtime source, version, protocol, persistence format or accepted
release identity is introduced. Existing accepted 0.2.2 binaries still identify
`3a517042e03546cc202740dcf2b6fa59fce696bd`; main/source documentation commits
and CI-generated packages are distinct provenance.

The authorized next checkpoint is a local six-file documentation reconciliation
for publication review, plus HELION core workstation/agent continuity and Compaq
access, optimization planning and TEST server preparation. PROVING awaits the
verified SSH alias and fresh read-only hardware/OS/storage/runtime observations.
No First Light, operational service activation, Production, branch deletion or
gameplay expansion is authorized.

Owner scope update: **Commander is deferred, not completed**, and removed from
current Nexus acceptance. Preserve the unchanged local repository/repair
`2d6d598`, tests, documentation and recovery evidence. The earlier completed
28-test exact-dependency JVM run and synthetic native PROFILE/wrong-SAN smoke
remain evidence, not Android completion. Additional negative-case experiments
are incomplete and their failures/diagnostics are retained privately for later
review. Stop further Commander repair, dependency downloads, Android tooling,
APK/device testing and publication. Deferral does not remove or disable any
existing native companion protocol/server functionality.
The earlier sections below are preserved historical Nexus records; their pending
publication/main/CI statements are superseded by this acceptance section.

## Scope and identity · 2026-12-05

NEXUS-PUB-001 authorized exactly commit
`14f5db77d1b1dac5b59d2ad787807c5a234c3d0f`, sole parent
`a3c7802d42185d2e4dd6954791884eab56b6a0da`, on public branch
`nexus/public-sync-v1.1`. Publication completed; independent GitHub tree verification
and a fresh clone matched all 459 approved files. All ten pre-existing remote
branches were unchanged. The original eleven private commits, refs, stashes,
worktrees, recovery bundles and owner-held evidence remain preserved and excluded.

The sanitized commit contains equivalent native implementation and reviewed
documentation substitutions. It is not the original private history or a new
accepted native release. Accepted 0.2.2 revision remains
`3a517042e03546cc202740dcf2b6fa59fce696bd`; accepted package identities and historical
evidence are unchanged. The manifest and private/public mapping remain owner-held.
No private audit locations, credentials or runtime data belong in this record.

## Fresh evidence and CI discrepancy

Before upload, local candidate validation passed six builds and 184 test invocations,
sanitisers, eight packages and isolated installation/upgrade/recovery checks.
These are new candidate checks, distinct from historical Batch 14 acceptance.

[GitHub Actions run 92](https://github.com/bannaar/Helion/actions/runs/47504100122)
then failed in both build/test and sanitizer jobs. Operations and TLS integration
tests could not construct an expired certificate: the runner's OpenSSL rejected
`openssl x509 ... -days -1` with `end date before start date`. The local OpenSSL
accepted that historical fixture, explaining the earlier passing matrix. Public CI
is FAILED; packaging in that run was skipped. Do not describe it as a successful
public readiness gate.

Local fixture repair uses `openssl ca -selfsign` with ordered, explicitly past
validity dates and the same SAN. It preserves expiry rejection, trust and identity
checks. Native runtime C++ code is unchanged. Fresh local integration results and
exact commit IDs belong in the review receipt; public CI for the repair remains
unverified until separately approved publication.

## Local integration proposal

Local `nexus/integration-v1.2` merges the sanitized public checkpoint and public
main `41b21607db7179cf24b73c17c2d742df3febd1e6`, preserving both parent histories.
Main-only CURRENT_DEVELOPMENT.md is retained with historical routing. README's
conflict is reconciled to native current status. Original private commits are not
parents. Root agent instructions are provider-independent; their original complete
contents are archived. Current state, roadmap, canon and Industrial Age planning
route through one handoff. No branch deletion, force push or history rewrite occurs.

The 64 tracked generated Vercel files and browser/Grok source remain retained.
A later removal/move proposal requires exact paths, preservation and dependency
review plus owner approval. Squash-equivalent historical branches remain intact;
equivalence is a preservation observation, not deletion permission. Proposed active
engineering branch is the reviewed integration branch after approval; the public
sync branch stays the immutable synchronization receipt and legacy branches stay
historical. Main changes require successful validation and a reviewed, authorized PR.

## Readiness and next gates

FORGE native compiler/build/test/debug/package tools and authenticated GitHub access
are available. Codex is primary; Gemini, Antigravity and OpenCode were not found in
the audited installation locations. Full Android Gradle/SDK prerequisites are
incomplete. Record proposed provisioning privately; do not disrupt existing tools.

Commander has a separate local, unpublished narrow PROFILE parser repair with
regression tests. Its status/auth/TLS scope remains read-only; no new APIs or
mutations are authorized. JVM parser evidence does not establish an Android APK,
device pairing or physical multiplayer acceptance.

Tailscale client readiness is distinct from PROVING SSH acceptance. Owner confirmation
of working SSH and the verified alias is required before remote read-only preflight.
Then inspect hardware/OS/runtime compatibility, headless/security/dependency and
TEST readiness without installing, configuring services or changing networking.
Never grant development agents unrestricted root.

Operation First Light is not authorized. After Nexus readiness, propose a bounded
TEST installation/activation assignment with verified compatible artifacts and
isolated state, TLS, admission, service identity and recovery. Shakedown follows
only after separate acceptance/authorization for physical multiplayer and bounded
performance/recovery evaluation. G1–G12 remain proposed; Batch 15/16, Production,
new gameplay, further publication and Commander upload are unauthorized.
