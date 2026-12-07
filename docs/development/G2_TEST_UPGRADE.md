# G2 TEST upgrade proposal — execution not authorized

G2 implementation is owner-accepted on main after normal PR #10 merge. This is a
proposal for one coordinated, isolated TEST upgrade, not installation permission.
Keep the working Compaq 0.2.2 TEST server/client, active state and backups unchanged
until separate owner approval of these exact artifacts and the maintenance window.
Commander, G3+, Production and later industrial work remain deferred.

## Exact candidate identities

Both portable tarballs are **0.2.3 / TEST / Release / GNU 13.3 / Linux x86-64**,
clean source `73181326d68800d27cd944dd2e5f38e9f37a3a9a`. Source digest:
`6f944b9604565e175fc5e221fc8c542951ed9669ff02259676ecfaeede338d46`.

| Artifact | SHA-256 |
| --- | --- |
| `helion-server-0.2.3-TEST-Linux-x86_64.tar.gz` | `136d0c0fc2875c40470f85b24b5a6a72fc4b3f16212cb3158f6bc4d770974af2` |
| `helion-client-0.2.3-TEST-Linux-x86_64.tar.gz` | `8eef07d3c9720a4806fa99b26900dc6e104d81e30e881300146ef3d92bf4dd64` |

Server executable SHA-256: `8e6871001d80f6e2533714447918bcddd412a009760c62587c40ad4509da68e4`;
configuration digest: `76b0a58cf870fb861bd9fcaf3ace07d0927638e55b885860aab1248c87b93f7c`.
Client executable SHA-256: `aa8f6b1b51cc613ed1cb4cce176d571c551de43b0456da1063ffde0e2c2c3f27`;
configuration digest: `7e13bdf818ca2e7e453ad5908619155ce4ab84bc228feac7b91d8264234d725f`.

Local package checks passed archive paths/permissions/privacy, extracted manifest
and executable identity, and resolved dependencies. TEST server rejection of
Production mode passed without starting a listener. Requirements include GLIBC
2.38, GLIBCXX 3.4.32 and OpenSSL 3; the client also needs its existing SDL2/OpenGL
runtime. Recheck target compatibility before future activation. The headless server
has no SDL/GL/X11 dependency. Artifact custody/manifests remain owner-held; no
package was installed, transferred to Compaq or published as a release.

These hashes pin these bytes. Later documentation commits do not relabel them.
Main [run 104](https://github.com/bannaar/Helion/actions/runs/47903840677) passed
50 native checks, 34 sanitizer checks and TGZ/DEB packaging. Local checks here
verify the new TEST build/channel identities, not fresh physical acceptance.

## Proposed maintenance and migration

1. **Owner gate and quiescence.** Approve the exact hashes, downtime and reviewed
   TEST unit/helper changes. Capture the actual pre-upgrade account/ship/resource/
   module/balance/progression summary privately; do not assume First Light's dated
   balances are still current. Verify current service and package identities, then
   stop `helion-test.service` gracefully and confirm no writer owns its state lock.
   Preserve USB networking, Tailscale, restricted ingress and console recovery.
2. **Consistent recoverable backup.** Preserve complete old state, invitation
   roster, TEST marker/policy, TLS material, audit/receipt/snapshot records, unit,
   boot gate, fixed-operation helpers and sudoers digests with permissions intact.
   Encrypt and checksum an off-host copy; independently retrieve and authenticate
   it, decrypt into a disposable location and validate with the exact old binary.
   Reuse passed recovery procedure evidence; a snapshot alone does not contain
   TLS, roster or host configuration.
   Keep the original directories and accepted packages. Retain existing disk-health
   cautions; no extended disk scan or reboot is a prerequisite.
3. **Side-by-side staging.** Propose a root-owned, non-user-writable server prefix
   `/opt/helion-test-g2-7318132`, client prefix `/opt/helion-client-test-g2-7318132`
   and independent state `/srv/helion-test-g2`. Preserve old `/opt/helion-test`,
   `/opt/helion-client-test` and `/srv/helion-test`. The new state directory must be
   `helion-test:helion-test` 0700; save, roster, certificate and private key 0600.
   Copy existing independent TEST identities/policy and colocate credentials with
   state. Do not reset accounts, generate replacement passwords or copy Production
   data. Verify archive/executable hashes, `--build-info` and `helion-release-check`.
4. **Disposable offline rehearsal, then final copy.** Follow [G2 migration](G2_MIGRATION.md)
   using the new TEST executable. Inspect every spare's original ship association
   and valid recorded destination, and reconcile resources, equipment IDs/fitting,
   custom names, balances, XP, reputation and mission entitlement. Count canonical
   fleet ownership once; H/S projections are not extra holdings. Mapping/limit
   conflicts abort before save changes; never invent destinations, discard or
   duplicate assets. Verify exact `.pre-g2`, repeated-apply identity stability and
   strict post-migration validation. If the old service resumes during rehearsal,
   take a fresh quiesced backup/copy and rerun conversion before cutover; never
   activate a stale rehearsal image.

The following are **unexecuted placeholders** for a private disposable TEST copy;
run as the dedicated service account under reviewed authorization, with `umask 077`:

```sh
G2_SERVER=/path/to/verified-g2-package/usr/bin/helion_server
COPY=/path/to/private-disposable-test-copy
ROSTER="$COPY/APPROVED_ROSTER_FILENAME"
"$G2_SERVER" 4242 "$COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$ROSTER" --cert "$COPY/server.crt" --key "$COPY/server.key" \
  --inventory-migration plan > "$COPY/private-plan.jsonl"
"$G2_SERVER" 4242 "$COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$ROSTER" --cert "$COPY/server.crt" --key "$COPY/server.key" \
  --inventory-migration apply > "$COPY/private-apply.jsonl"
"$G2_SERVER" 4242 "$COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$ROSTER" --cert "$COPY/server.crt" --key "$COPY/server.key" --validate-state
```

These acquire a lock but start no listener. Use the actual reviewed roster filename
and instance/economy policy; protect reports/preimages as private player/credential
data. G2 adds `V / INVENTORY / 2`, compatibility `persistence-inventory2-admin1` and
TEST snapshot marker `native-inventory2-admin1`. Older loaders reject this format.

## Proposed cutover and acceptance

5. **Reviewed TEST-only cutover.** Adapt the existing `helion-test.service` executable,
   state/credential paths and sandbox writable paths to the new prefixes. Review
   fixed-operation install/backup/recovery helpers and digest-pinned sudoers for
   the new executable/schema; do not reuse old binary pins against G2 state or
   broaden sudo. Retain mount/network/private-IPv4/clock gates, boot enablement,
   service account and 384 MiB high / 512 MiB maximum memory limits. Preserve the
   existing firewall, port 4242, USB default route and Tailscale restrictions.
   Launch only with explicit `--environment test --test-economy production-like`,
   the approved numeric local private IPv4 bind and existing client limit. No
   packaged Production service, public binding, reboot or network handoff.
6. **Short physical acceptance.** From FORGE verify certificate trust **and** expected
   DNS/IP SAN identity using `openssl s_client -verify_return_error` with either
   `-verify_hostname` or `-verify_ip` and the trusted public certificate. Never
   bypass verification or transfer server private keys to the client. Launch the matching new client
   from its separate prefix; log in through its masked field. Compare existing
   commander/ship names, holdings, balances/progression and migrated identities.
   Store/withdraw a bounded resource and unfit/refit the same identified module
   at a compatible address, conserving holdings. Verify retained ore and explicit
   sale; fresh First Ore acceptance/mining/delivery/reward testing must use a
   separately approved invited TEST account, never reset an existing commander.
   Reconnect and gracefully restart the service; verify state/IDs and a matching
   retained retry remain once-only. Reuse main CI's two-transport/two-restart
   eviction proof; do not buy 130 live modules merely to evict receipts. Legacy
   clients need updating for storage/ore/asset selection; secondary weapons remain
   standby, with only `hardpoint.1` firing. Observe service readiness/memory/logs;
   reuse First Light boot acceptance rather than repeating commissioning.
7. **G2 backup/recovery gate.** Take a new consistent encrypted off-host G2 checkpoint.
   Rehearse native TEST SNAPSHOT/RESTORE and replay rejection in an independent
   disposable location with this matching binary/policy, never over active state.
   Keep the old backup chain separate. Owner-entered administrator passwords and
   recovery passphrases stay in private hidden prompts. Record results before
   requesting operational acceptance; local/source acceptance is not this gate.

## Matching-binary rollback

Before cutover, failure leaves the preserved 0.2.2 installation/state available.
After cutover, freeze G2 writes and preserve all new state/audit/progression in an
additional protected recovery copy. Restore the reviewed old unit/helper/sudoers
configuration and exact pre-upgrade 0.2.2 state with its matching old server/client;
validate an isolated rollback copy first, then verify TLS/login/state on restart.
Never run 0.2.2 against G2 state or delete records to force an old loader to accept
it. Later G2 activity cannot be automatically downgraded: retain it and obtain
owner disposition/reconciliation before restoring an earlier point in time.

Commissioned rollback packages identify source `e1cdf1e60614b87688003ded5798402bea7bae7d`:

| Preserved 0.2.2 TEST tarball | SHA-256 |
| --- | --- |
| `helion-server-0.2.2-TEST-Linux-x86_64.tar.gz` | `bbbe6f054c200b15097ba17a40bdbbfc2697f3766525695d3c6d8066d628b7ab` |
| `helion-client-0.2.2-TEST-Linux-x86_64.tar.gz` | `147cd4ec04090eacc036966370d81f146b1b763f222965e82a723db095f7216d` |

Keep their existing custody/build records and historical accepted 0.2.2 release
`3a517042` intact. This proposal authorizes none of the operational steps above.
