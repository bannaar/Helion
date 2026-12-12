#!/usr/bin/env python3
"""Offline G4 migration on synthetic preimages; never operational state."""
import argparse
import pathlib
import subprocess
import tempfile
import time
from inventory_integration import Peer, fields, seal
from tls_integration import certificate, free_port, start_server, stop


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--server', required=True)
    parser.add_argument('--previous-server')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g4-migration-') as directory:
        root = pathlib.Path(directory)
        cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        db = root / 'state.db'
        password = 'G4-Migration-Synthetic-2026'
        process, port = start_server(args.server, root, cert, key, db.name)
        try:
            peer = Peer(port, cert)
            peer.request('CREATE alice ' + password + ' SyntheticAlice', 'OK CREATED')
            peer.request('CREATE bob ' + password + ' SyntheticBob', 'OK CREATED')
            peer.close()
        finally:
            stop(process)
        rows = [line.split('\t') for line in db.read_text().splitlines()]
        for row in rows:
            if row[:2] == ['H', 'alice']:
                row[6] = '50000'  # explicitly funded disposable fixture
            if row[:3] == ['W', 'alice', 'META']:
                row[12] = '1'
        index = next(i for i, row in enumerate(rows) if row[:3] == ['W', 'alice', 'END'])
        rows.insert(index, ['W', 'alice', 'STATION', 'KEPLER'] + ['0'] * 8 + ['2', '1', '2', '1', '1', '2'])
        db.write_text(seal(['\t'.join(row) for row in rows])); db.chmod(0o600)
        process, port = start_server(args.server, root, cert, key, db.name)
        try:
            peer = Peer(port, cert)
            peer.request('LOGIN alice ' + password, 'OK LOGIN')
            def operation(command):
                sequence = fields(peer.request('INVENTORY LIST 0')[0])['next']
                lines = peer.request('INVENTORY ' + sequence + ' ' + command, 'OK INVENTORY')
                return fields(next(line for line in lines if line.startswith('OK INVENTORY ')))
            original = operation('BLUEPRINT ORIGINAL')['blueprint']
            copied = operation('BLUEPRINT COPY')['blueprint']
            operation('START pulse-laser ' + copied)
            operation('START copy-pulse-laser ' + original)
            issued = []
            for _ in range(2):
                answers = peer.request('COMPANION ISSUE')
                result = next((line for line in answers if line.startswith('OK COMPANION ISSUED ')), '')
                assert result, 'synthetic companion issuance failed'
                issued.append(fields(result))
            expired_id, expired_bearer = issued[0]['id'], issued[0]['token']
            live_id, live_bearer = issued[1]['id'], issued[1]['token']
            peer.close()
        finally:
            stop(process)
        # Construct exactly the old serializer's record layout. The fixture has
        # only level-zero G3 jobs/assets; no research or live provenance is erased.
        rows = [line.split('\t') for line in db.read_text().splitlines()]
        for index, row in enumerate(rows):
            if row[:2] == ['V', 'INDUSTRY']: row[2] = '1'
            if row[:1] == ['W'] and row[2] == 'BP': rows[index] = row[:8]
            if row[:1] == ['W'] and row[2] == 'JOB': rows[index] = row[:11]
            if row[:1] == ['T'] and len(row) == 6 and row[1] == expired_id:
                row[4] = '1'  # expired synthetic token must survive conversion
        tokens_before = [row for row in rows if row[0] == 'T' and len(row) == 6]
        assert len(tokens_before) == 2, 'companion preservation fixture incomplete'
        assert any(row[1] == expired_id and row[4] == '1' for row in tokens_before)
        assert any(row[1] == live_id and int(row[4]) > time.time() for row in tokens_before)
        legacy = seal(['\t'.join(row) for row in rows])
        db.write_text(legacy)
        command = [args.server, str(free_port()), str(db), '--cert', str(cert), '--key', str(key)]
        def invoke(*flags, valid=True):
            result = subprocess.run(command + list(flags), capture_output=True, text=True, timeout=15)
            assert (result.returncode == 0) == valid, (flags, result.stdout, result.stderr)
            return result
        # Ordinary startup and validation expose migration need but never convert.
        rejected = invoke(valid=False)
        assert '--research-migration' in rejected.stderr
        assert db.read_text() == legacy and not pathlib.Path(str(db) + '.pre-g4').exists()
        if args.previous_server:
            old_command = [args.previous_server] + command[1:] + ['--validate-state']
            result = subprocess.run(old_command, capture_output=True, text=True, timeout=15)
            assert result.returncode == 0, result.stderr
            assert db.read_text() == legacy
        invoke('--research-migration', 'plan')
        assert db.read_text() == legacy and not pathlib.Path(str(db) + '.pre-g4').exists()
        invoke('--research-migration', 'apply')
        converted = db.read_text()
        assert 'V\tINDUSTRY\t2\n' in converted
        assert pathlib.Path(str(db) + '.pre-g4').read_text() == legacy
        invoke('--research-migration', 'apply')
        assert db.read_text() == converted
        invoke('--validate-state')
        def conserved(text):
            result = []
            for line in text.splitlines():
                row = line.split('\t')
                if row[0] == 'Z' or row[:2] == ['V', 'INDUSTRY']: continue
                if row[0] == 'W' and row[2] == 'BP': row = row[:8]
                if row[0] == 'W' and row[2] == 'JOB': row = row[:11]
                result.append('\t'.join(row))
            return sorted(result)
        assert conserved(converted) == conserved(legacy), 'migration must preserve every old field'
        newrows = [line.split('\t') for line in converted.splitlines()]
        tokens_after = [row for row in newrows if row[0] == 'T' and len(row) == 6]
        assert sorted(tokens_after) == sorted(tokens_before), 'conversion changed companion records'
        for row in newrows:
            if row[0] == 'W' and row[2] == 'BP':
                assert len(row) == 15 and row[8] == '0' and row[11] == 'unknown'
            if row[0] == 'W' and row[2] == 'JOB':
                assert len(row) == 19 and row[11] == '0'
        # A mixed-format save with an accepted legacy P credential row requires
        # its matching predecessor's prerequisite migration. G4 must not emit an
        # H row containing a plaintext legacy credential, even in a valid schema1
        # file. Values below are synthetic and never appear in assertion output.
        prerequisite_rows = [line.split('\t') for line in legacy.splitlines()]
        for row in prerequisite_rows:
            if row[:2] == ['H', 'alice']:
                row[0] = 'P'; row[2] = password
        prerequisite = root / 'legacy-credential.db'
        prerequisite.write_text(seal(['\t'.join(row) for row in prerequisite_rows])); prerequisite.chmod(0o600)
        frozen_prerequisite = prerequisite.read_bytes()
        if args.previous_server:
            result = subprocess.run([args.previous_server, str(free_port()), str(prerequisite), '--cert', str(cert), '--key', str(key), '--validate-state'], capture_output=True, timeout=15)
            assert result.returncode == 0, 'mixed legacy fixture is not valid predecessor input'
            assert prerequisite.read_bytes() == frozen_prerequisite
        for action in ('plan', 'apply'):
            result = subprocess.run([args.server, str(free_port()), str(prerequisite), '--cert', str(cert), '--key', str(key), '--research-migration', action], capture_output=True, timeout=15)
            assert result.returncode != 0, 'G4 accepted unfinished credential prerequisite migration'
            assert prerequisite.read_bytes() == frozen_prerequisite and not pathlib.Path(str(prerequisite) + '.pre-g4').exists()
        # Version, level, reference and conflicting-lock corruption must fail
        # before any authoritative write or conversion preimage creation.
        for kind in ['version', 'level', 'source', 'locks']:
            bad = [row[:] for row in newrows]
            blueprints = [row for row in bad if row[0] == 'W' and row[2] == 'BP']
            jobs = [row for row in bad if row[0] == 'W' and row[2] == 'JOB']
            if kind == 'version': next(row for row in bad if row[:2] == ['V', 'INDUSTRY'])[2] = '99'
            if kind == 'level': blueprints[0][8] = '4'
            if kind == 'source': blueprints[0][10] = 'bp-666f726569676e-1'
            if kind == 'locks': jobs[1][9] = jobs[0][9]
            fixture = root / ('bad-' + kind + '.db')
            fixture.write_text(seal(['\t'.join(row) for row in bad])); fixture.chmod(0o600)
            frozen = fixture.read_bytes()
            result = subprocess.run([args.server, str(free_port()), str(fixture), '--cert', str(cert), '--key', str(key), '--research-migration', 'apply'], capture_output=True, timeout=15)
            assert result.returncode != 0, kind
            assert fixture.read_bytes() == frozen and not pathlib.Path(str(fixture) + '.pre-g4').exists()
        if args.previous_server:
            result = subprocess.run(old_command, capture_output=True, text=True, timeout=15)
            assert result.returncode != 0 and db.read_text() == converted
            # Rehearse matching binary + exact preimage restoration on a new path.
            rollback = root / 'rollback.db'; rollback.write_text(legacy); rollback.chmod(0o600)
            old = [args.previous_server, str(free_port()), str(rollback), '--cert', str(cert), '--key', str(key), '--validate-state']
            assert subprocess.run(old, capture_output=True, timeout=15).returncode == 0
            assert rollback.read_text() == legacy and db.read_text() == converted
        # The migration-only preservation flag must not renew/re-enable expired
        # credentials. Exercise normal startup on a separate disposable copy;
        # bearer values remain in this process and are never put in assertions.
        runtime = root / 'runtime-after-g4.db'
        runtime.write_text(converted); runtime.chmod(0o600)
        process, port = start_server(args.server, root, cert, key, runtime.name)
        try:
            expired = Peer(port, cert)
            try:
                answers = expired.request('COMPANION AUTH ' + expired_bearer)
                assert any(line in ('ERR companion-token-expired', 'ERR invalid-companion-token') for line in answers), 'expired fixture credential became usable'
                assert not any(line.startswith('OK COMPANION AUTH') for line in answers)
            finally:
                expired.close()
            live = Peer(port, cert, True)
            try:
                answers = live.request('COMPANION AUTH ' + live_bearer)
                assert any(line.startswith('OK COMPANION AUTH ') for line in answers), 'unexpired fixture credential stopped working'
                answers = live.request('PROFILE')
                assert any(line.startswith('PROFILE user=alice ') for line in answers), 'unexpired companion scope lost its profile'
            finally:
                live.close()
        finally:
            stop(process)
        runtime_tokens = [row.split('\t') for row in runtime.read_text().splitlines() if row.startswith('T\t') and len(row.split('\t')) == 6]
        assert not any(row[1] == expired_id for row in runtime_tokens), 'normal runtime failed to prune expired fixture credential'
        assert any(row == next(before for before in tokens_before if before[1] == live_id) for row in runtime_tokens), 'normal runtime changed unexpired fixture credential'
        assert db.read_text() == converted, 'runtime fixture touched the migration source'
        print('PASS G4 explicit offline plan/apply/idempotence, exact legacy-field and expired/unexpired credential conservation, normal runtime expiry rejection/live companion authentication, prerequisite legacy-credential rejection, malformed-state no-write rejection and optional matching-binary rollback')


if __name__ == '__main__': main()
