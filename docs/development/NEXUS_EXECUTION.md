# Operation Nexus execution and review record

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
