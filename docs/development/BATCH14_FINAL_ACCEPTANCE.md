# Batch 14 M9 audit and final acceptance

## Current owner-accepted release — 2026-12-01 closure directive

**M9 PASSED.** The accepted release is **0.2.2**, revision
`3a517042e03546cc202740dcf2b6fa59fce696bd`, tree
`deadc4a11709a609bbac8fae663b4e7f957e0e5a`, source digest
`ca91908a78ba55297cb4ccab73d1f62e6f227fca09de80f30e5af32eb7ea0fa7`.
The owner accepted the consolidated fresh engineering and recovery evidence.
This section supersedes historical candidate status for current release identity;
the October record and its failures below remain unchanged as provenance.

The repair commit makes Debian graphics dependency assertions GLVND-aware, with
focused positive/negative coverage. It does not change application linkage,
rendering, protocol, persistence, gameplay or the 0.2.2 version.

| Current-revision acceptance gate | Result |
| --- | --- |
| Combined Debug, STABLE, warnings as errors | PASS; 47/47 regressions |
| Independent server Debug, STABLE, ASan/UBSan, warnings as errors | PASS; 32/32 regressions |
| Independent server Release, STABLE, warnings as errors | PASS; 32/32 regressions |
| Independent client Release, STABLE, warnings as errors | PASS; 26/26 regressions |
| Combined Release, STABLE, warnings as errors | PASS; 47/47 regressions |
| Independent server Release, TEST, warnings as errors | PASS; identity and packaged channel rehearsal |
| Regression total | PASS; 184/184, zero failing/skipped; 179 historical-equivalent plus five added suite invocations |
| Focused dependency cases | PASS; 12 positive/negative cases |
| Executable identity flags | PASS; 16/16 |
| ASan, UBSan and leak checks | PASS; no findings |
| STABLE server/client/combined and TEST server TGZ/DEB | PASS; all eight packages |
| Split installation, TEST rehearsal, package safety/privacy | PASS |
| 0.2.0 and 0.2.1 upgrades and compatible rollbacks | PASS; reconstructed comparison fixtures |
| Installed graphical journeys | PASS; five binary and five legacy-protocol, plus one off-tree per protocol |
| Required graphical checkpoints | PASS; 156/156 nonblank, visually reviewed |
| Direct forward steering and focus | PASS; A-left, D-right, focus-loss clearing and no stale input replay |
| Installed legacy-renderer context/frame | PASS; accelerated compatibility context, no fallback |
| Existing bounded gameplay soak | PASS; 120.009 seconds, 7,182 frames, 12 cycles |

The soak recorded 8.21529 ms average and 14.8423 ms worst measured renderer time,
656 KiB RSS growth, and zero GL, rendering, SDL or disconnect errors. Rendering
used the EliteBook's accelerated Intel HD Graphics 3000 and Mesa 25.2.8. Legacy
wire protocol journeys used the core hardware renderer; the separate legacy
renderer check used a compatibility context. These are distinct gates. The
render-check frame is a diagnostic fixture, not an actual gameplay screenshot.
Actual gameplay captures include combat, market, outfitting, free flight, docked
contract interactions and the reconnected commander profile. No separate docking
approach capture or broader hardware/load certification is implied.

### Evidence, failures and recovery boundary

Engineering results are retained evidence from the exact accepted revision;
documentation closure does not rerun them. The consolidated graphical evidence
seal verified 387 entries, the portability evidence 241 and the linked baseline
212. Sensitive evidence paths, package inventories, screenshot index and recovery
locators live in the owner-held private handoff, outside tracked documentation.

The original binary journey 3 was interrupted after six partial frames when the
runner received SIGTERM and forwarded it to its child group. The initiating
sender remains unresolved; no application crash attribution is made. Its one
authorized replacement passed all 13 checkpoints. The incomplete attempt is
preserved and excluded from the 156 accepted checkpoints. Two accepted binary
journeys were retained and ten completed subsequently at the same release identity.

The first direct-steering observer failed its sign assertion while using
uncorrelated FLIGHT frames. Retained imagery and saved synthetic state showed
leftward movement, but the exact asserted delta was not logged. One authorized
replacement used ordered FLIGHT/STATE observations within the existing response
bound and passed both directions, focus loss/restoration and no stale turn/thrust
replay. A separate evidence-bookkeeping assertion compared executable metadata
with a shared manifest; the expected executable-only component field explained
the mismatch. All first-failure records and resolved diagnostics remain preserved.

M7/M8 comparison fixtures were reconstructed from preserved source revisions;
they are not original historical release packages and have no fabricated revision
metadata. Both upgrade/compatible rollback gates passed with that provenance.

Both owner-controlled independent encrypted recovery checkpoints passed remote
retrieval, authenticated decryption and isolated restoration. The supplemental
checkpoint independently recovered the accepted branch with 855 selected files,
44 commits and 1,349 objects, without an R1C prerequisite. The initial encryption
confirmation mismatch and its one successful controlled retry remain documented
privately. Original archives and evidence remain preserved. Temporary supplemental
recovery data was removed only under the later exact-scope cleanup authorization;
no forensic erasure is claimed.

Subsequent documentation commits are closure records, not the identity of these
existing binaries/packages. Source digests include documentation inputs, so no
new clean artifact set is claimed for a documentation-only HEAD. Outstanding
limits include physical Compaq/runtime/LAN acceptance, another physical client,
full launcher/update distribution, cross-IP/durable abuse controls and the
remaining operational limits in the retained record below. Licensing, third-party
attribution, publication and repository visibility remain owner decisions. Defer
GitHub synchronization. Alpha Readiness is selected, planning only; AR-01 is
proposed and Batch 15 remains unauthorized. See
[CURRENT_DEVELOPMENT_HANDOFF.md](CURRENT_DEVELOPMENT_HANDOFF.md).

## Historical acceptance record — 2026-10-22 (retained)

Date: 2026-10-22. **M9 COMPLETE — BATCH 14 COMPLETE.**
This final record separates source inspection, focused tests, final clean-build
acceptance and future work. No push, merge, release tag, Alpha Readiness or Batch 15
is authorized. Source/tests establish implementation truth; DraftComp8/v0.21
remains canon authority.

## Starting point and recovery

Read-only preflight verified `batch14/implementation-v0.11`, local and freshly
fetched origin development SHA `a3c7802d42185d2e4dd6954791884eab56b6a0da`, public
origin/main `41b21607db7179cf24b73c17c2d742df3febd1e6`, clean tracked/index state
and only `.agents/` / `plugins/`. No merge/rebase/cherry-pick/revert was active.
No unexpected work was overwritten. The exact starting point is retained by
`backup/batch14-pre-m9-a3c7802`. Full-history bundle
`[owner-held path]` passed
`git bundle verify` and records complete history. The prior post-M8 recovery is
also preserved.

Public main deliberately diverges only through its approved public-docs change;
it is not merged into this branch. A current origin/main ancestry check must be
reported honestly rather than requiring an unauthorized merge to force ancestry.

## Audit and repairs

The bounded Codex Security Standard scan reviewed the exact native 127-file M8
inventory, with an independent general reviewer and an independent architecture /
client reviewer. Root alone writes source. Supporting CMake, operational guides,
control/canon docs and tests were reviewed too. Baseline findings are static source
conclusions, not successful exploit demonstrations or a claim to audit deployed
hosts, graphics drivers or external infrastructure. The sealed local scan is
`37b56bf6-48a2-41c8-850a-509583b82bef`; its report is retained under the local
Codex Security scan store. Its baseline findings remain historical evidence;
M9 repairs and regression results below establish the changed source behavior.
No credentials were used to contact outside services.

Two medium-severity defects were confirmed and repaired:

- Broadcast selection captured reusable integer descriptors, then looked up the
  current transport later. Disconnect/reuse or companion demotion could deliver
  chat beyond its selected player authorization. Broadcasts now pin the original
  shared transport and its player-generation ticket. A per-transport gate
  serializes publication, scope changes and socket retirement. Old tickets fail
  after demotion/close; a replacement fd receives no old transport capability.
  Normal writes and protocol negotiation use that same gate. Global gameplay
  locks are not held across network writes. There is no new authentication path.
- Durable chat had no aggregate retention limit and every message rewrote the
  full snapshot, eventually exceeding the Production backup size limit. Chat now
  retains the newest 256 messages and at most 256 KiB of decoded user/text data
  on append and load. Its eight-message per-account burst refills one token per
  second across that account's sessions, using a monotonic process-local clock.
  Rate rejection does not save or broadcast. Ordinary failed saves restore the
  complete pre-transaction history, including evicted messages. Historical chat
  outside the retention window is intentionally pruned on the next successful
  save; authoritative commander/world state is not pruned.

The snapshot serializer now enforces the existing 64-MiB Production backup
payload bound while writing into memory, before creating/replacing a file; it
avoids multiple full-snapshot string copies. The loader rejects larger files
before allocating records. The ordinary failed-transaction/readiness and
uncertain-commit rules remain. This is a documented alpha capacity limit, not
unbounded scaling. Record tags, field shapes and compatibility identities are
unchanged. Existing supported smaller snapshots/migrations remain supported.

Test-quality review found the career unit fixture used `assert`, including
state-changing calls, with Release `NDEBUG`. Its target now explicitly undefines
`NDEBUG`; production flags and assertions are untouched. No existing check,
exception guard or timeout was relaxed. The new tests use Release-effective checks.

Version **0.2.2** identifies the session/resource and legacy recovery patch fixes (M8 was 0.2.1).
`persistence-admin1`, backup `native-0.2.0`, TLS legacy2/binary1 and release-channel
semantics retain their established compatibility meaning. No artificial schema,
protocol or canon bump was made for the milestone number.

The first local hardening candidate was
`e4cbb45f4b1d6d8fd01a71808307c4306aa710d8`. Final review found an allocation-failure
accounting gap in its new chat container. The full acceptance run was stopped;
its partial results are not final evidence. A deterministic unit-only allocation
injector reproduces the error against that candidate's original header (expected
failure: `failed allocation leaves byte accounting intact`). The corrected
container increments bytes only after successful insertion, and append joins the
transaction rollback guard. Debug, Release and ASan/UBSan focused cases pass.
The injector is confined to the unit executable, never the server or packages.
A new clean candidate and entirely fresh build directories are required below.

A subsequent clean candidate `0041209fd4b87b2e49447ee3363cb8878a88d8de` passed
Debug 45/45, server sanitizer 31/31, server Release 31/31 and client Release 24/24,
but combined Release 44/45 exposed a real legacy recovery bug. RECOVER emits an
additive `COMBAT STATUS destroyed=0` before its fresh positive-hull FLIGHT. The
client applied that partial flag to its cached zero hull, then validated the
mixed object as a full snapshot and entered FATAL_ERROR. A controlled TLS fixture
reproduces that failure against the old candidate deterministically. The client
now parses optional combat status separately and applies only its weapon
cooldown; full binary snapshots or legacy FLIGHT hull own destruction/flight mode.
The controller's rejection of genuinely inconsistent full state remains intact.
The lifecycle TLS regression now covers eight cases across both transports,
including coalesced destroyed/status/recovered frames. No request/response format,
server recovery behavior, controller architecture, assertion or timeout changes.
The final candidate must rerun every clean-build and acceptance gate again.

## Architecture and boundary review

| Surface | Source-backed result and validation boundary |
| --- | --- |
| Runtime architecture | One standalone native C++ authoritative server and SDL2/OpenGL client; browser `src/` remains legacy/reference. No companion, helper or presentation/controller path creates another persistent universe. |
| Gameplay authority | Authenticated account selects server-owned Profile/active ship. Launch/dock/input/mining/trade/markets/missions/upgrades/shipyard/combat/recovery/reputation use server domain validators and durable transaction boundaries. Clients submit bounded actions/registry IDs, not balances, positions, ownership, roles or rewards. |
| Environment/authorization | Explicit protected TEST/Production directories, markers, saved environment and independent credential expectations remain. DEV_ADMIN requires TEST plus password session/roster role. INVITED_TESTER and companion grants do not gain Production mutation. Artifact STABLE/TEST metadata is separate from server environment and never grants authority. TEST artifacts refuse Production. |
| TLS/passwords | TLS 1.2+ mandatory for both protocols, no plaintext/insecure bypass. Client verifies chain, expiry and DNS/IP SAN. Explicit matching cert/key; Production protected current key/cert. Strict complete scrypt representation, salted hashing, constant-time comparison and dummy missing-account hash remain. |
| Companions | Random bearer secret returned once to its owner; strict SHA-256 verifier persisted. Eight active grants, 30-day expiry, owner/scope binding and live expiry/revocation checks. Only profile.read plus public aggregate STATE/QUIT. Demotion cancels player broadcasts under the repaired publication boundary. |
| Protocol | Explicit negotiation, bounded 4096-byte payload/line, 14-byte binary header, partial/multiple reads, direction/type/flags/version checks, request correlation, unsolicited ID 0 and ordered connection-scoped request IDs preserved. Terminal remains legacy. No durable cross-reconnect replay guarantee. TEST receipts separately persist administrative retries. |
| Persistence/migration | Existing account/profile, owned ships, flight, cargo/ore, missions/career, economy/telemetry, galaxy/knowledge, environment/admin receipts and companion verifiers retained. Strict future/corrupt/unknown-required-state rejection and deterministic 28/90-to-200 migration remain. Backup-before-Production-migration and atomic-file/directory durability handling remain. |
| Production lifecycle | Validating/loading/online/maintenance-soon/draining/shutdown/offline/degraded/fatal remain operational state only. Readiness, secret-free structured classification logs, process metrics, new-work refusal, bounded drain and final checkpoint/verified backup remain. Failure cannot produce a false clean shutdown. |
| Recovery | Production BACKUP/VERIFY_BACKUP/PLAN_RESTORE/PREPARE_UPGRADE remain narrow offline OS-owner/exclusive-lock operations. Protected immutable envelopes and normal-loader verification; planning never replaces live state. TEST snapshots/recovery remain a different authenticated TEST boundary. No destructive Production restore added. |
| Deployment | Existing combined/server/client TGZ/DEB, manifests, helper/service assets, permissions, dependency checks, trusted-prefix inspection, TEST-first rehearsal, supported upgrade and same-format M7 rollback remain. Metadata is descriptive consistency, not publisher authentication. |
| Client state | M5 transport/session/flight/presentation axes and state-aware input remain. Only the partial combat-status merge is corrected. Launch/dock require fresh server snapshots; disconnect/retry clears authority/input, requires fresh login and follows the same TLS/protocol path. Companion UI stays read-only. |
| Galaxy/canon | Exactly 200 systems: 120 faction-controlled, 80 Zero Space; 27/25/25/23/20 faction split; 16 regions and valid permanent gates. Zero Space 0.0, national security/knowledge rules and earned DETECTED/CLASSIFIED/LOCATED/SURVEYED progression retained. Future Riftspace stays outside count. |
| Filesystem/secrets | Operator-derived paths, restricted identifiers, protected singly linked no-follow private files, sibling mkstemp, stable flock, bounded backup validation and narrow journals remain. No raw SQL, shell evaluation or network-selected arbitrary path introduced. Logs use static classifications. |

The operations guide's statement that isolation preceded *every* credential read
was too broad: the optional TEST access file first passes its own protected-file
validator, then storage isolation precedes TLS credential consumption and state
loading. Prose now states the actual order; no security impact from this ordering
was established. Contacts include persistent commander snapshots, not proof of
currently logged-in peers; project-state prose is corrected. Renderer display
caps are not claimed as ingress-vector bounds or authorization filters.

## Graphical timing investigation

M8's early legacy mission-screen failure did not reproduce in the untouched M8
baseline: five consecutive binary and five consecutive legacy real SDL/core/TLS
career/restart runs passed, approximately 47–50 seconds each. Each used fresh state
and captured 13 actual checkpoints. The driver/protocol/UI code and timeouts were
unchanged. The observed M8 failure was a mission-control lookup while the error
presentation was active; inspection identifies asynchronous response/UI timing as
a plausible harness sensitivity, not a proven root cause of that exact M8 failure. The separately reproduced M9
legacy recovery failure is repaired as described above. No fault was declared
fixed merely because a later run passed. Installed candidate 0351599 subsequently
reproduced this symptom; its duplicate-turn-in sequencing cause and regression
are recorded above. Final candidate repetitions and matrix runs are recorded below.
The separate isolated hardware-probe timeout retains its unproven cause. No timeout increase or assertion suppression is used.

One candidate Debug run also timed out the existing 15-second hardware context
probe while unrelated host device activity was recorded; no GPU reset/OOM event
was found. The cause is not proven. Twenty isolated hardware probes then passed
in 0.127–0.252 seconds, the affected gameplay test passed twice unchanged
(53.03/53.60 seconds), and the full unchanged Debug rerun passed 45/45. The initial
failure log is preserved, not erased or counted green. The probe timeout and the
later legacy recovery defect are different observations; neither justifies
increasing timeouts or silently retrying failures inside tests.

Focused graphical validation also reproduced a guarded-driver input stall:
production held keys were cleared while automation still remembered W/A as held.
The normal client correctly refuses input without focus and releases all latches;
those guards are preserved. The acceptance driver now requests real SDL window
focus with bounded retries and reconciles its remembered keys with observed
controller latches before emitting fresh ordinary key events. Every journey
injects an explicit SDL focus-loss/gain cycle; the harness requires its marker.
This hardens the test rather than bypassing input policy or raising timeouts.
The affected earlier run is retained as failure evidence. The corrected focused
gate passed 5/5 (142.18 seconds), including both real graphical journeys, strict
protocol handling, engine state and eight lifecycle TLS cases. The final candidate must
pass both graphical modes repeatedly with this stronger focus regression.

Candidate `c357ffaa6645e5930cc0fdc64bbaef575fa0ccb8` passed all five full suites:
45/31/31/24/45 (176 total). Installed-tree content inspection then found private
workstation paths in two engineering records copied into packages. The distribution
rule now redacts lowercase-account /home and /Users prefixes plus /root paths in
installed Markdown/text copies, with an explicit packaged-copy notice. Exact
repository provenance remains untouched; operator directories and public USER /
YOUR_USER examples retain their meaning. Source identity includes the deterministic
install transform. New candidate artifacts reject private home paths in every
member and add a fifth negative content fixture. Local Debug symbols are not
release artifacts; documentation redaction is checked in Debug installations too.
Trusted prior M7/M8 upgrade fixtures retain their original historical documents;
their existing path/type/mode/credential checks remain, while all new candidate
artifacts must meet the new private-home rule. Prior fixtures are not published
or accepted as M9 release artifacts. The final candidate repeats the whole gate.

Candidate `0351599af676bc65289e33930639017d806fb0ea` passed 176/176 full tests,
eight package artifacts, both real prior-version Debian upgrades and rollback
checks, but its first installed binary graphical journey reproduced the original
mission-screen symptom. The captured error was `ERR mission-not-active`.
The driver reissued TURNIN after its success ACK cleared commandPending but before
the separately requested PROFILE/CAREER refresh changed the displayed stage.
The server correctly rejected the duplicate; later completed metadata coexisted
with an ACTION_ERROR modal. This is now a reproduced test-driver sequencing defect,
not a claim that the server lost or repeated rewards. The driver waits for the
initial UI action gate, submits once, then awaits authoritative completion under
the unchanged stage deadline. Both first-ore and supply turn-in retries are removed.
A deterministic SDL-event unit sequence holds the ACK-to-refresh gap open without
sleeping; the old driver fails its pending-action and no-replay checks. The repaired
driver passes. Failed refresh or dropped action still fails the bounded journey;
no modal is silently dismissed and no error is ignored. The previous clean
candidate's passing suites/packages do not substitute for the new final matrix.

The next candidate `92e1934bcf52c97eb05eb6126ccf8d69bf294916` passed all six clean
builds and identities; its Debug matrix exposed a mock-peer teardown race in the
client lifecycle fixture. The legacy client had already printed the expected
successful recovery-state result and exited, while the peer was still writing
separate FUEL/COMBAT status records. That write correctly raised TLS EOF. The
fixture now publishes the complete legacy snapshot/status as one TLS record,
keeps the connection open, and waits for the second-generation client to exit
before closing it. No EOF exception is swallowed; the same strict process/state,
fresh-login, reconnect and credential assertions remain. The first-generation
forced loss still occurs after eight samples. Focused repeated validation and a
new clean-source full matrix are required; the failed matrix is not final evidence.

Candidate `49a4dc39290c44e328903c5dbba383b2bbcbc58d` then passed all 179 tests,
16 identity checks, eight packages, both prior upgrades/rollback checks and five
installed binary journeys including a 120-second soak (13 cycles, 7,191 frames,
zero errors/disconnects and stable RSS). Its first two legacy repetitions passed;
the third timed out at driver stage 24 before accepting Red Wake Response.
F5 opened the visible mission screen while its CAREER refresh still held the
normal UI command gate. The driver clicked disabled Accept and advanced, losing
the action. The earlier turn-in-specific guard did not cover this navigation.
The guarded driver now waits on commandPending before every next stage action,
after checking the unchanged stage deadline. It never forces a disabled control
or retries a mutation. The deterministic SDL-event fixture now traverses supply,
outfitting and this exact pending-navigation/contract-accept sequence. Previous
candidate successes remain partial evidence, not final acceptance. The final
candidate must repeat the entire clean-source gate and graphical repetitions.
The extended fixture fails against 49a4dc3 with the two specific navigation-gate
checks, then passes the repair. Focused unit/binary/legacy/eight-scenario lifecycle
validation passed 4/4 in 108.04 seconds. Five additional consecutive legacy
journeys passed from dirty-source Debug binaries with runtime cwd `/`; these are
focused evidence only, not clean-candidate/package final acceptance.

## Documentation, canon and stale material

Current maintained README, project/control state, roadmap, alpha/lore indexes,
release/install/server/operations guidance and reconciliation pointers are reviewed
against actual source. Dated execution/canon provenance remains historical;
DraftComp8/v0.21 remain current canon with 1087 AS / 900 years after the 187 AS
Severance, IGG, UniNet, GSC, Crownspire, Ironstar Forge and Verdance. No lore or
source UI renaming is introduced. Stable `credits`, `GALNET`, `CONCORDIA`,
`TITAN_FORGE`, `TITAN_MULE`, `SIDEWINDER` and migration/fixture IDs stay compatible.
Known executable display-label debt and unresolved starter name/Veyra/AsterTech /
future AI details remain documented rather than silently canonized.

Maintained native/build/test text searches found no TODO/FIXME/HACK/TEMP markers,
disabled tests, expected-failure/skip controls or commented-out Production logic
requiring activation. Literal “DISABLED” matches are legitimate UI descriptions.
Historical milestone “not implemented” statements retain their date context;
current top-level status is reconciled separately. No aesthetic dead-code rewrite
or new feature scope was justified. No second networking/persistence architecture
or active obsolete native runtime was found.

## Candidate and acceptance evidence

**Acceptance passed from clean committed candidate `970efc05afb9cf664ca2b4dd5a4c3939a49f8274`**, version 0.2.2.
This is the exact revision represented by all final packages. A subsequent
**documentation-only acceptance commit** records these results and completion;
its HEAD is intentionally different. No dirty-state override was used. The
package documentation is frozen at the candidate's pre-acceptance record; this
committed record supplies the final decision and corrects the client guide's old
console-only account wording to its actual bounded graphical fields. Compiled
behavior is unchanged by that documentation correction. All earlier failed/interrupted
candidate runs remain historical evidence, never final acceptance passes.
The long-running outer orchestration session ended with SIGTERM (143) after the
ten graphical child journeys had each returned 0; the signal origin is not
established. Its interrupted aggregate is not reported as a passing process.
Completed build/test/package/individual-journey receipts were verified, and the
two not-yet-started cwd `/` journeys were run separately to completion on the same
unchanged clean candidate. All required component results establish acceptance;
the interrupted aggregate retains its actual exit status. Its receipt is retained at
`/tmp/helion-m9-rc7-orchestrator-stop.json`.

All six fresh Werror builds passed under `/tmp/helion-m9-rc7-*`: Combined Debug,
server Debug ASan/UBSan, server/client/combined Release and TEST-channel server
Release. No source/build-tree dependency was used by installed runtimes.

| Final clean suite | Passed / total | Elapsed |
| --- | --- | --- |
| debug | 46/46 | 326.37 s |
| sanitize | 31/31 | 198.28 s |
| server | 31/31 | 171.97 s |
| client | 25/25 | 32.06 s |
| combined | 46/46 | 325.79 s |

**179/179 tests passed.** Compared with M8's 42/28/28/24/42, the server gains
three tests (delivery, persistence limits, chat integration); each client-containing
suite gains the deterministic acceptance-driver test. No test disappeared.
The client TLS lifecycle fixture also expands from six to eight scenarios.
ASan uses `detect_leaks=1:halt_on_error=1`; UBSan uses
`halt_on_error=1:print_stacktrace=1`. No sanitizer or leak report occurred.
All 16 CLI identity checks passed across six manifests, with exact candidate SHA,
`dirty=false`, expected STABLE/TEST channel and package kind, binary1/legacy2,
`persistence-admin1`, and one consistent source digest:
`8c824bdb580eeb8a8a475a14b5254e25085c6cfc00e9b839c87312ec5a18c2dc`.

Full gates include mandatory TLS, binary/legacy, companion authentication,
M5 reconnect/input, M6 environment/admin, economy/career/ships, 200-system galaxy
and 28/90 migrations, current/legacy profiles, M7 operations/backup/health/drain,
M8 release identity/inspection/rehearsal and installed-artifact behavior.
Controlled failures include corrupt/truncated/future/unknown-required state,
wrong environment/configuration/TLS, live-lock rejection, failed backup before
migration, ENOSPC/migration and post-migration finalization faults, listener/readiness
failure, uncertain durable commit/final save, missing binary, invalid package and
secret/private-path fixture rejection. Failures never report successful deployment
or authoritative mutation. All relevant fixtures are isolated temporary state.

### Final installed packages and recovery

Eight final artifacts passed strict contents/type/mode/path/secret scanning,
metadata, runtime dependencies, installed identity and smoke/rehearsal. Five
unsafe current fixtures and five unsafe prior fixtures were rejected. Only trusted
prior-package historical documentation gets the narrow documented private-path
exception; current artifacts have none. An additional scan of all final members
(including DOCX XML) found only generic USER/YOUR_USER home examples and no private
home/source/build prefix. Split TGZ and DEB installation/removal passed headless
server, client-only desktop, TLS rejection, restart persistence, state-safe removal
and upgrade preservation. Systemd example syntax passed.

Both real isolated Debian upgrades passed: **0.2.0 → 0.2.2** and
**0.2.1 → 0.2.2**, including state preservation and state-safe remove/reinstall.
The actual prior M7 and clean rebuilt M8 binaries both passed same-format rollback
load verification: ordered records and the exact companion-record multiset remain.
This guarantees only the exercised compatible formats, not reverse migration or
atomic package/database rollback. Production backup and verification precede
migration; injected failure stops progress and retains recovery evidence.

Each prior-package acceptance invocation separately exercised 31 STABLE restarts,
18 binary/legacy protocol cases, 10 migrations and 25 failure cases across
DEVELOPMENT/PRIVATE TEST/PRODUCTION. Its TEST-channel rehearsal exercised 20
restarts, 12 protocol cases, six migrations and 11 failure cases. These are per-run
counts, not unique test totals. Repeated sessions authenticate, trade, persist,
issue/use/reject companion actions, disconnect, maintenance-drain, restart and reload;
connection metrics return to zero and server descriptors stay within baseline+1.
A separate 32-retirement native TLS-object probe verified that destroying the old
TLS wrapper does not close an OS descriptor already reused by a replacement.
The delivery unit separately checks retirement/publication and scope generations.

| Final artifact | SHA-256 |
| --- | --- |
| `helion-server-0.2.2-STABLE-Linux-x86_64.tar.gz` | `bb6599cea5431d49b7b833b84552ef00e4f934bc4348c737c192849470b093d1` |
| `helion-server_0.2.2_amd64.deb` | `65edd1cb7a219db3a4de23869392809a8a2f6507547a904e16b219bd78028fa5` |
| `helion-client-0.2.2-STABLE-Linux-x86_64.tar.gz` | `0eeb7594deaf51dd464e26bd3a57df8eb24f80a51019ebaf2f8e1c4b44385803` |
| `helion-client_0.2.2_amd64.deb` | `639c229ca7bf735b3b86a73f2dcf6a09f4929fa345c566f35609d8d807a9d471` |
| `helion-0.2.2-STABLE-Linux-x86_64.tar.gz` | `12f3ad989830d81ab1cc875ae70a7ec7ad95c1adbf982ac4c5bf10396c18bcc1` |
| `helion-0.2.2-STABLE-Linux-x86_64.deb` | `79c7e4f62c41c40f83fc2b95da4ad7a668727b89f6e1edf7fb6bf80768c0a874` |
| `helion-server-0.2.2-TEST-Linux-x86_64.tar.gz` | `4f71dc2adbb32822de033e80a9c9bbe86233e82bdba580ef08013ae8245069f0` |
| `helion-server_0.2.2~test_amd64.deb` | `5b43648c6f15ec240eb8923c3807e17d3c3e3840657f62298cd221704a43285f` |

### Repeated hardware graphical acceptance

The installed STABLE combined TGZ's binaries/helper completed **five consecutive
binary and five consecutive legacy protocol** journeys, each using real SDL/core
hardware rendering, TLS, career progression, persistence/restart/reconnect,
reward-idempotence checks, ordinary focus-loss/gain regression and 13 nonblank
captures. These protocols are distinct from renderer selection. An additional
installed fixed-function legacy-renderer hardware context/frame check passed.
Two additional binary/legacy installed journeys ran with runtime working directory
`/`, proving the graphical path does not need a source/build-relative asset.
The five-plus-five repetition series used installed binaries/helper too; these
extra journeys separately strengthen working-directory independence.
Representative final captures were visually inspected after test validation.

| Installed journey | Result | Elapsed |
| --- | --- | --- |
| binary 1 | PASS | 47.53 s |
| binary 2 | PASS | 47.93 s |
| binary 3 | PASS | 47.52 s |
| binary 4 | PASS | 46.63 s |
| binary 5 | PASS | 168.56 s |
| legacy 1 | PASS | 48.39 s |
| legacy 2 | PASS | 48.98 s |
| legacy 3 | PASS | 46.31 s |
| legacy 4 | PASS | 45.76 s |
| legacy 5 | PASS | 46.59 s |

Binary run five additionally completed the bounded 120-second activity/resize soak:
`graphical soak: cycles=13 SOAK duration-sec=120.008 frames=7182 avg-frame-ms=8.19182 worst-frame-ms=17.0913 max-draw-calls=4 max-world-vertices=834 max-ui-vertices=276 max-text-vertices=5868 max-text-bytes=187776 max-atlases=1 gl-errors=0 render-errors=0 sdl-errors=0 disconnects=0; rss-start-kb=91920 rss-interval-kb=[91920, 92508] rss-end-kb=92564`

No GL/render/SDL errors or disconnects were reported. This is bounded local
acceptance on Intel HD 3000/Mesa hardware, not load certification or a physical
Compaq 610 test. An M8-like mission-screen symptom has a reproduced sequencing
cause and a permanent regression. The exact original M8 event cannot be proved
retrospectively. The isolated earlier hardware-context timeout also retains an
unproven cause despite 20 fast isolated probes and clean final matrices; no timeout
or assertion was weakened and no automatic retry hides a failed test.

### Audit provenance and final review

The sealed baseline Security report labels aggregate coverage **partial** because
its original provisional mapping surface retained a follow-up disposition. Its
resolved-deferred record and independent continuation receipts record **127/127
native inventory paths reviewed**, with no open question/deferred file remaining.
This artifact bookkeeping distinction is preserved, not silently rewritten.
Root separately reviewed all 20 changed native paths, including seven additions
(134 tracked native files now versus the 127-file baseline), plus supporting
CMake/documentation changes and regression evidence. This is not a new plugin scan
of the final SHA. The baseline's two medium findings are repaired;
no unresolved Batch-14-blocking defect was found within the reviewed scope.
Tool-reported security-scan usage: 20,875,074 total tokens; 20,804,738 input
(including 20,124,928 cached), 70,336 output. No monetary estimate is supplied.

Current documentation reconciles DraftComp8/v0.21, implementation and completion.
Historical records/compatibility IDs remain intact; no Batch 15 scope was added.
All 118 local links across 17 changed Markdown files passed, including three
heading anchors; `git diff --check` passed. Final Git review confirms only the
intended local M9 commits and preserved untracked tooling. Origin development
remains `a3c7802d42185d2e4dd6954791884eab56b6a0da`; public origin/main remains
`41b21607db7179cf24b73c17c2d742df3febd1e6`. Its ancestry check returns 1: the
main-only delta from the common base contains only README.md and
docs/CURRENT_DEVELOPMENT.md. No merge was performed to alter that deliberate
public-docs divergence. Local main remains at its bundled pre-M9 value
`3b7fd52bb1fd36d6933eff0bbff35a3138c22568`. The final acceptance delta is ten
Markdown files; the tested implementation/package revision stays unchanged.

Local receipts: `/tmp/helion-m9-final-review.json`,
`/tmp/helion-m9-rc7-{builds,tests,packages,all}.log`, individual
`/tmp/helion-m9-rc7-{debug,sanitize,server,client,combined}-validated.log`,
`/tmp/helion-m9-rc7-{identity,package,m8-upgrade}-report.json`, split TGZ/DEB logs,
`/tmp/helion-m9-rc7-graphical/report.json`,
`/tmp/helion-m9-rc7-offtree/report.json`,
`/tmp/helion-m9-final-git-and-identity-review.json` and per-run logs/captures.
Exact artifact hashes and counts above persist in this repository record even if
temporary local receipts are later removed. Nothing was pushed, merged or tagged.

## Intentional remaining limits and stop boundary

No automated destructive Production restore, atomic package+persistence rollback,
reverse migration, signed public distribution/update platform, cloud deployment,
rolling multi-server operation, full launcher or physical Compaq 610/LAN acceptance
is claimed. Authentication budgets remain per connection; cross-IP abuse controls
and durable account lockout remain future work. Local cooperating filesystem / OS
ownership and trusted artifact provenance remain deployment prerequisites. Chat
budgets reset on process restart; this is not a durable global abuse ledger.
Connection-scoped replay protection does not survive reconnect. Secret-bearing
backups need private external retention; no daemon or automatic revocation during
manual Production restore exists.

All future launcher/alpha rollout, deeper gameplay, AI Cores, cognitive providers,
industry and Riftspace remain separately authorized future work. Stop after local
M9 acceptance commits and report. Do not push, merge, tag or begin Batch 15.
