# Compaq 610 TEST server and EliteBook native client

**Proposed TEST installation procedure for owner review, 2026-12-04.** The Compaq 610 is designated TEST hardware. Physical compatibility, installation and multiplayer acceptance are unverified. The next operational proposal ends at the [AR-01 read-only verdict](development/ALPHA_READINESS.md#ar-01-proposed-hardware-preflight). Installation, credentials, services and network changes each belong to a later authorized scope.

## Correction to the previous guide

At documentation revision `d368f0b`, section 5 explicitly selected Production against the shared-looking `/var/lib/helion` path. Section 6 copied and enabled the packaged Production service after editing only its bind address. Sections 3–4 put TLS files outside the TEST directory and made the certificate readable by other users. Section 11 described Production backup operations. Those directions are superseded for this machine. Existing release packages still contain the historical example. Use the maintained [private TEST administration contract](private-test-admin.md) and [release identity and rehearsal guide](release-deployment.md).

## Reference scope and navigation

G0-R1 repairs documentation only. Every command below is a future reference requiring the corresponding owner authorization. Example account `helion-test`, paths under `/srv/helion-test` and `/opt/helion-test`, hostname `compaq-test.example.invalid`, and documentation IPv4 `192.0.2.10` are illustrative. Replace them with reviewed values before use. `/path/to/...` denotes an approved artifact or local destination. The example hostname and address do not provide a reachable service. No certificate, invitation, installation or physical validation has been performed for this procedure.

- [Prerequisites and package identity](#prerequisites-and-package-identity)
- [Installation routes](#installation-routes)
- [TEST account, storage and invitations](#test-account-storage-and-invitations)
- [Network identity and TLS certificate](#network-identity-and-tls-certificate)
- [Manual startup and TEST service](#manual-startup-and-test-service)
- [Client and diagnostics](#client-and-diagnostics)
- [TEST backup, recovery and upgrade](#test-backup-recovery-and-upgrade)
- [Physical acceptance](#physical-acceptance)

## Prerequisites and package identity

Complete the proposed [AR-01 hardware/OS preflight](development/ALPHA_READINESS.md#ar-01-proposed-hardware-preflight) before installation approval. Confirm x86_64, a supported distribution, CPU/RAM/swap headroom, writable disk capacity, wired connectivity and the selected private interface. The accepted amd64 server DEB requires glibc >= 2.38, libstdc++6 >= 13.1 and libssl3t64 >= 3.0.0 plus its full declared dependencies. TGZ retains these ELF requirements. On mismatch stop for a compatible-build decision. Preserve host libraries.

Use accepted release 0.2.2, revision `3a517042e03546cc202740dcf2b6fa59fce696bd`, with a verified TEST server artifact and compatible client artifact. Obtain artifacts and expected checksums through a trusted owner-approved channel. From the directory containing the named artifacts, verify the approved checksum list before installation or execution, then inspect DEB dependencies where applicable.

```sh
sha256sum -c /path/to/approved-SHA256SUMS
dpkg-deb -f /path/to/approved-TEST-server.deb Package Version Architecture Depends
```

Compare the installed manifest, executable `--build-info` and approved release record. The TEST artifact permits DEVELOPMENT and TEST, while this procedure explicitly selects TEST. Runtime profile `channel` and artifact `build_channel` are distinct. See [identity and channels](release-deployment.md#identity-and-channels) and [installed inspection](release-deployment.md#clean-installation-and-inspection).

## Installation routes

Choose one route per machine. Compaq needs the headless server and OpenSSL runtime. EliteBook needs the native client, OpenSSL, SDL2 and Mesa/OpenGL runtimes. Python 3 is needed for the installed release checker and OpenSSL CLI for certificate administration. DEB dependencies supply the declared runtime packages. For portable installs verify those dependencies independently. See [split packages](native-install.md#split-packages-and-remote-server) and [package installation](installation.md#2-install-a-built-package). The combined local-play launcher described there creates a DEVELOPMENT instance. Use the remote-client launcher below for this setup.

For Debian packages, after checksum and dependency review, install the TEST server on Compaq and the client on EliteBook in their respective sessions.

```sh
sudo apt install /path/to/approved-TEST-server.deb
sudo apt install /path/to/approved-client.deb
```

The installed binaries are `/usr/bin/helion_server` and `/usr/bin/helion_client`; the client launcher is `/usr/bin/helion-client-launch`. Inspect Compaq's installation with the following example. Client inspection can use the same trusted checker with `--kind client` and the approved client channel.

```sh
/usr/bin/helion-release-check --prefix /usr --kind server --channel TEST
/usr/bin/helion_server --build-info
```

For portable packages use fresh, empty, version-specific destinations. Example Compaq extraction and inspection follow. The destination is illustrative and must be reserved for this TEST artifact.

```sh
sudo install -d -m 0755 /opt/helion-test
sudo tar -xzf /path/to/approved-TEST-server.tar.gz -C /opt/helion-test
/opt/helion-test/usr/bin/helion-release-check --prefix /opt/helion-test/usr --kind server --channel TEST
/opt/helion-test/usr/bin/helion_server --build-info
```

On EliteBook extract the approved client archive into a fresh user-owned prefix. For example, `mkdir -p "$HOME/helion-client-test"` then `tar -xzf /path/to/approved-client.tar.gz -C "$HOME/helion-client-test"`. Its launcher is `$HOME/helion-client-test/usr/bin/helion-client-launch`. Tarballs use `usr/bin` beneath the extraction directory. A source install uses `bin` beneath its chosen prefix. Keep a system-service executable outside `/home` because `ProtectHome=true` blocks it.

## TEST account, storage and invitations

After account/configuration authorization, allocate the dedicated TEST identity and fresh state directory. Check for existing accounts and directories first and stop to reconcile any collision. The examples assume neither exists.

```sh
sudo useradd --system --user-group --home-dir /srv/helion-test --shell /usr/sbin/nologin helion-test
sudo install -d -o helion-test -g helion-test -m 0700 /srv/helion-test
```

Keep one TEST universe per directory. The database, stable lock, environment marker, roster, certificate, key and snapshots remain independent of every other environment. TEST requires its roster, certificate and key directly inside the service-owned 0700 state directory, as regular service-owned 0600 files with no symlinks or hardlinks. Never retag a claimed directory or delete its marker to change policy. See [environment/storage rules](private-test-admin.md#environments-and-storage).

Follow [invitation provisioning](private-test-admin.md#provision-invitations) for the `HELION_ACCESS_V1 test <instance-id>` header, exact scrypt verifiers and admitted roles. Use `helion_server --hash-password` with the password on standard input. Store each verifier in the protected roster, give each invitee their bound password privately, and retain a rostered DEV_ADMIN for offline recovery. No actual credentials belong in this guide. A fresh invitee uses CREATE with the roster-bound password; later LOGIN requires it. Roster changes take effect after restart. Apply ownership and permissions after securely preparing the file.

```sh
sudo chown helion-test:helion-test /srv/helion-test/access
sudo chmod 0600 /srv/helion-test/access
```

This procedure proposes `--test-economy production-like`. The supported alternative is `convenience`; its prices and privileges are described in [economy and ship policy](private-test-admin.md#economy-and-ship-policy). Select and record the economy before the directory is claimed, then repeat it for normal and offline commands.

## Network identity and TLS certificate

| Value | Meaning |
| --- | --- |
| Server bind IPv4 | Numeric IPv4 assigned to the approved Compaq interface. `--bind` accepts numeric IPv4 only. A DNS hostname or IPv6 address is rejected. |
| Client connection host | Approved DNS name or IPv4 through which the client reaches Compaq. DNS must resolve through the chosen private network. |
| Certificate SANs | DNS entries cover the exact client hostnames. IP entries cover numeric client destinations. A DNS SAN containing address text cannot substitute for an IP SAN. |
| Reachability | Routing and narrowly scoped firewall access must allow the selected interface and port. A valid SAN creates neither routing nor DNS resolution. |

Bind to the approved private LAN IPv4, or the assigned Tailscale IPv4 for an approved Tailscale-only deployment. Reserve a stable identity and limit TCP 4242 ingress to approved clients on that interface. Keep TEST private. Review existing firewall policy before any separately approved change. Avoid wildcard binding and public port forwarding. Optional Tailscale installation/sign-in/network configuration requires separate approval. Its DNS/IP identity must appear in the certificate and client configuration, and application TLS remains mandatory.

The following self-signed certificate example is for a fresh TEST directory after certificate authorization. Replace both SAN values with the approved private identity, including every hostname/IP clients will use. Confirm neither output file exists before generation. Execute on Compaq as the TEST identity with a restrictive umask. The one-year validity requires a recorded renewal date.

```sh
sudo -u helion-test sh -c '
  umask 077
  cd /srv/helion-test || exit 1
  openssl req -x509 -newkey rsa:3072 -sha256 -nodes -days 365 \
    -subj "/CN=compaq-test.example.invalid" \
    -addext "subjectAltName=DNS:compaq-test.example.invalid,IP:192.0.2.10" \
    -addext "keyUsage=critical,digitalSignature,keyEncipherment" \
    -addext "extendedKeyUsage=serverAuth" \
    -keyout server.key -out server.crt
'
sudo chown helion-test:helion-test /srv/helion-test/server.key /srv/helion-test/server.crt
sudo chmod 0600 /srv/helion-test/server.key /srv/helion-test/server.crt
sudo -u helion-test openssl x509 -in /srv/helion-test/server.crt -noout -dates -subject -ext subjectAltName -fingerprint -sha256
```

Transfer only the public `server.crt` through a trusted channel and compare its SHA-256 fingerprint independently on EliteBook. Keep the private key, roster and passwords on their intended protected paths. For this self-signed example the certificate becomes the client's explicit trust anchor. A CA-issued certificate requires the corresponding trusted CA material. See [remote TLS trust](native-install.md#split-packages-and-remote-server) and [certificate diagnostics](installation.md#certificate-verification-fails). Renew through a reviewed procedure and restart the server to load the renewed pair.

## Manual startup and TEST service

With any TEST service stopped, use the verified executable as the dedicated account. The portable example uses documentation IPv4 `192.0.2.10`, which must be replaced with an assigned private interface IPv4. For a Debian installation substitute `/usr/bin/helion_server`.

```sh
sudo -u helion-test /opt/helion-test/usr/bin/helion_server 4242 /srv/helion-test/universe.db \
  --environment test --test-economy production-like --bind 192.0.2.10 \
  --access-file /srv/helion-test/access \
  --cert /srv/helion-test/server.crt --key /srv/helion-test/server.key
```

Verify startup readiness, `.helion-environment` instance/economy, TEST runtime channel, TEST artifact channel and listening interface. Abort on mismatch. Stop the foreground server cleanly with Ctrl-C before using a service or offline command. Keep the stable lock sidecar.

If service configuration is separately approved, prepare `/etc/systemd/system/helion-test.service` from the TEST-specific example below. Review every path and address before loading it. It adapts the accepted hardening settings to independent TEST paths. The packaged service example selects Production and must not be copied unchanged. General systemd concepts are described in [service management](installation.md#12-install-the-dedicated-server-as-a-system-service); use the TEST identity and unit here for this machine.

```ini
[Unit]
Description=HELION private TEST server
After=network-online.target
Wants=network-online.target

[Service]
Type=simple
User=helion-test
Group=helion-test
UMask=0077
WorkingDirectory=/srv/helion-test
ExecStart=/opt/helion-test/usr/bin/helion_server 4242 /srv/helion-test/universe.db --environment test --test-economy production-like --bind 192.0.2.10 --access-file /srv/helion-test/access --cert /srv/helion-test/server.crt --key /srv/helion-test/server.key --drain-seconds 5 --maintenance-warning-seconds 60
Restart=on-failure
RestartSec=3
NoNewPrivileges=true
PrivateTmp=true
ProtectSystem=strict
ProtectHome=true
ReadWritePaths=/srv/helion-test
LimitNOFILE=4096
KillSignal=SIGTERM
KillMode=control-group
TimeoutStopSec=60
StandardOutput=journal
StandardError=journal
```

After unit review and separate service-start approval, the administrator can load and start the dedicated unit. This reference leaves boot enablement for a later explicit decision.

```sh
sudo systemctl daemon-reload
sudo systemctl start helion-test.service
sudo systemctl status helion-test.service
journalctl -u helion-test.service -n 50 --no-pager
ss -ltn | grep ':4242'
```

Use `sudo systemctl stop helion-test.service` before offline work and `sudo systemctl restart helion-test.service` only after reviewing the configuration and state compatibility. A bind failure means inspect the assigned interface or port conflict. A storage/credential error means inspect ownership, modes, links, colocation and the existing marker. Preserve the failing evidence and state.

## Client and diagnostics

On EliteBook place the trusted public certificate at an approved local path. The example uses `$HOME/.config/helion/compaq-test-ca.crt`. Set up a private configuration directory and create `client.conf` containing the following example values. Replace the CA path with an absolute path for the actual client user; the launcher reads literal values and does not expand `$HOME` inside the file.

```ini
host=compaq-test.example.invalid
port=4242
ca=/path/to/client-user/.config/helion/compaq-test-ca.crt
renderer=auto
```

Use mode 0700 for the configuration directory and 0600 for `client.conf`. It contains connection settings only. The DEB remote-client launcher is `helion-client-launch`; the portable launcher is `$HOME/helion-client-test/usr/bin/helion-client-launch`. For a direct DEB client connection use the following example.

```sh
helion_client compaq-test.example.invalid 4242 --ca "$HOME/.config/helion/compaq-test-ca.crt" --renderer auto
glxinfo -B
```

`auto` tries qualified OpenGL 3.3 core hardware and recreates a legacy context when needed. `core` requires that renderer and fails on initialization failure. `legacy` requests OpenGL 3.0 compatibility with a 2.1 fallback. Check startup output and the Graphics screen. Intel HD 3000 should report accelerated hardware rendering. `llvmpipe`, `softpipe` and `swrast` indicate software rendering. See [SDL/OpenGL troubleshooting](installation.md#sdl-or-opengl-fails) for diagnosis and [commander creation/login](installation.md#8-create-a-commander-and-play) with the TEST invitation password.

For a DNS connection, verify trust and the expected DNS identity together. For an IP connection use `-verify_ip` against an IP SAN. These diagnostic examples use documentation destinations and the previously trusted certificate.

```sh
openssl s_client -connect compaq-test.example.invalid:4242 -servername compaq-test.example.invalid \
  -CAfile "$HOME/.config/helion/compaq-test-ca.crt" -verify_return_error -verify_hostname compaq-test.example.invalid
openssl s_client -connect 192.0.2.10:4242 \
  -CAfile "$HOME/.config/helion/compaq-test-ca.crt" -verify_return_error -verify_ip 192.0.2.10
```

Distinguish timeout/refusal from TLS failure. Inspect private routing/DNS, listening socket and firewall for reachability. Inspect dates, SANs, expected identity and trust anchor for TLS. Never disable certificate verification. Review [connection troubleshooting](installation.md#the-client-cannot-connect) and [lock contention](installation.md#the-server-says-the-data-file-is-already-in-use). Confirm an uninvited account is rejected and a roster-bound account can create/login and receives a TEST profile.

## TEST backup, recovery and upgrade

Stop the TEST service and confirm it has exited before taking a consistent backup or invoking offline recovery. Use the [TEST snapshot/recovery contract](private-test-admin.md#offline-recovery-and-snapshots), including a rostered existing DEV_ADMIN password on standard input. Repeat the marker's economy policy. The following future-reference snapshot command uses the portable binary and example administrator account.

```sh
sudo -u helion-test /opt/helion-test/usr/bin/helion_server 4242 /srv/helion-test/universe.db \
  --environment test --test-economy production-like \
  --access-file /srv/helion-test/access --cert /srv/helion-test/server.crt --key /srv/helion-test/server.key \
  --operator administrator --test-recovery TEST SNAPSHOT before-upgrade
```

Offline recovery binds no network socket. For an approved restore, use the same options with `--test-recovery TEST RESTORE <approved-unused-snapshot-id>` after compatibility and account checks. Snapshot/recovery IDs are one-use. Snapshots are sensitive, protected files in `.helion-test-snapshots`. The roster and audit files are outside snapshot restoration, and restore revokes companion tokens. Preserve the independent TEST certificate/key, roster, audit history, environment marker and matching approved executable through the owner-approved protected backup process. Verify restoration into an isolated TEST recovery copy before relying on a backup. A local snapshot alone does not establish independent disaster recovery.

For upgrades, retain the previous package, manifest and verified compatible TEST snapshot. Check [persistence compatibility](release-deployment.md#persistence-and-migration-contract), [upgrade rehearsal](release-deployment.md#backup-before-upgrade-and-bounded-upgrade-workflow) and [restore boundaries](release-deployment.md#recovery-and-restore-boundary). Those general release sections include Production workflows. Apply their identity/compatibility principles here through TEST commands only. Rehearse the exact candidate in independent TEST storage, validate state, installation, TLS/admission, readiness, gameplay persistence and restart before installing it on this TEST host. Preserve the claimed instance/economy, and review the updated TEST service path. Binary rollback is permitted only with compatible state. A format change needs an explicitly approved migration/recovery plan and isolated restore rehearsal. Package removal must preserve TEST state, credentials and client preferences.

## Physical acceptance

Record actual Compaq compatibility, installed artifact identities, client renderer, private TLS identity, admission failures/success, restart/reconnect, persisted progression and isolated recovery observations. Observe two independently controlled clients on distinct physical devices, mutual contacts and authoritative progression. Compaq plus one EliteBook client cannot establish multiplayer acceptance. Use the [Alpha Readiness gates](development/ALPHA_READINESS.md#proposed-milestone-charter) for the remaining operations, performance and player evaluation scope. Physical deployment and this procedure remain unverified until separately authorized and observed.
