#!/usr/bin/env python3
"""G2 transactions and offline migration; disposable loopback TLS state only."""
import argparse
import concurrent.futures
import hashlib
import json
import os
import pathlib
import shutil
import socket
import ssl
import subprocess
import tempfile
import time

from tls_integration import certificate, free_port, stop


class Peer:
    inventory_latencies = []
    def __init__(self, port, cert, binary=False):
        self.sock = ssl.create_default_context(cafile=str(cert)).wrap_socket(
            socket.create_connection(('127.0.0.1', port), timeout=5), server_hostname='localhost')
        self.file = self.sock.makefile('rb')
        self.sequence = 0
        self.binary = binary
        assert self.file.readline().startswith(b'WELCOME Helion/2')
        assert self.file.readline().startswith(b'INFO ')
        if binary:
            self.sock.sendall(b'PROTOCOL BINARY 1\n')
            assert self.file.readline().startswith(b'OK PROTOCOL BINARY 1')

    def frame(self):
        import struct
        h = self.file.read(14)
        assert len(h) == 14 and h[:3] == b'HB\x01', h
        size = struct.unpack('!I', h[6:10])[0]
        payload = self.file.read(size)
        assert len(payload) == size
        if h[3] == 2:  # textResponse
            return payload.decode()
        return 'BINARY FLIGHT'

    def request(self, text, end=None):
        started = time.monotonic()
        if self.binary:
            import struct
            data = text.encode(); self.sequence += 1
            self.sock.sendall(b'HB\x01\x01\x00\x00' + struct.pack('!II', len(data), self.sequence) + data)
        else:
            self.sock.sendall(text.encode() + b'\n')
        out = []
        # STATE is a FIFO barrier for the entire preceding multi-line reply.
        barrier = 'STATE'
        if self.binary:
            import struct
            self.sequence += 1
            self.sock.sendall(b'HB\x01\x01\x00\x00' + struct.pack('!II', len(barrier), self.sequence) + barrier.encode())
        else:
            self.sock.sendall(b'STATE\n')
        while True:
            line = self.frame() if self.binary else self.file.readline().decode().strip()
            assert line, 'Disconnected before barrier'
            if line.startswith('STATE '):
                break
            out.append(line)
        if end:
            assert any(end in line for line in out), (text, end, out)
        if text.startswith('INVENTORY '): self.inventory_latencies.append((time.monotonic()-started)*1000)
        return out

    def close(self):
        self.file.close(); self.sock.close()


def fields(line):
    return dict(word.split('=', 1) for word in line.split() if '=' in word)


def view(peer):
    lines = peer.request('INVENTORY LIST 0', 'INVENTORY END')
    meta = fields(next(x for x in lines if x.startswith('INVENTORY META ')))
    assets = [fields(x) for x in lines if x.startswith('INVENTORY ASSET ')]
    return meta, assets


def seal(rows):
    rows = [r for r in rows if r and not r.startswith('Z\t')]
    profiles = sum(r.startswith(('H\t', 'P\t')) for r in rows)
    return '\n'.join(rows + [f'Z\tGALAXY_END\t200\t{profiles}\t{len(rows)}']) + '\n'


def edit_ship(db, owner="pilot", **changes):
    indexes = {'x': 5, 'y': 6, 'docked': 10, 'ore': 11, 'food': 12, 'parts': 13, 'station': 14}
    rows = db.read_text().splitlines()
    for n, row in enumerate(rows):
        if row.startswith('S\t') and row.split('\t')[1] == owner:
            f = row.split('\t')
            for k, v in changes.items(): f[indexes[k]] = str(v)
            rows[n] = '\t'.join(f)
    db.write_text(seal(rows)); db.chmod(0o600)


def recovery_checks(server, parent):
    root = parent / 'recovery'; root.mkdir(mode=0o700)
    cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1'); cert.chmod(0o600)
    password = 'Fixture-G2-Recovery-2026'
    verifier = subprocess.run([server, '--hash-password'], input=password+'\n', capture_output=True, text=True, check=True).stdout.strip()
    visitor_password = 'Fixture-G2-Visitor-2026'
    visitor_verifier = subprocess.run([server, '--hash-password'], input=visitor_password+'\n', capture_output=True, text=True, check=True).stdout.strip()
    roster = root / 'access'; roster.write_text('HELION_ACCESS_V1 test inventory-recovery\noperator DEV_ADMIN '+verifier+'\nvisitor INVITED_TESTER '+visitor_verifier+'\n'); roster.chmod(0o600)
    options = ['--environment', 'test', '--test-economy', 'production-like', '--access-file', str(roster)]
    from tls_integration import start_server
    def start(): return start_server(server, root, cert, key, 'state.db', options)
    def peer(port):
        p = Peer(port, cert); p.request('LOGIN operator '+password, 'OK LOGIN'); return p
    def offline(action, identity, success=True):
        command = [server, '4242', str(root/'state.db'), '--cert', str(cert), '--key', str(key), *options,
                   '--test-recovery', 'TEST', action, identity, '--operator', 'operator']
        r = subprocess.run(command, input=password+'\n', capture_output=True, text=True, timeout=20)
        assert (r.returncode == 0) == success, (r.stdout, r.stderr)
    process, port = start()
    try:
        p = Peer(port, cert); p.request('CREATE operator '+password+' Operator', 'OK CREATED')
        p.request('INVENTORY 1 BUY pulse-laser', 'OK INVENTORY BUY')
        operator_laser = next(a['id'] for a in view(p)[1] if a['definition'] == 'pulse-laser'); p.close()
        v = Peer(port, cert); v.request('CREATE visitor '+visitor_password+' Visitor', 'OK CREATED')
        assert operator_laser not in {a['id'] for a in view(v)[1]}
        v.request('INVENTORY 1 FIT '+operator_laser+' hardpoint.1', 'asset-not-owned')
        v.request('ACCEPT', 'OK MISSION ACCEPTED'); v.close()
    finally: stop(process)
    edit_ship(root/'state.db', owner='visitor', x=0, y=280, docked=0)
    process, port = start()
    try:
        v = Peer(port, cert); v.request('LOGIN visitor '+visitor_password, 'OK LOGIN')
        v.request('MINE', 'OK MINED'); v.close()
    finally: stop(process)
    edit_ship(root/'state.db', owner='visitor', x=650, y=0, station=1, docked=0)
    process, port = start()
    try:
        v = Peer(port, cert); v.request('LOGIN visitor '+visitor_password, 'OK LOGIN')
        v.request('DOCK', 'ore-retained=1')
        answer = v.request('INVENTORY 1 SELL ore ALL', 'credits=75 experience=5')
        assert view(v)[0]['delivered'] == '0', 'Cinder sale is not a Kepler mission delivery'
        v.request('TURNIN', 'objective-incomplete')
        v.request('INVENTORY 2 BUY pulse-laser', 'OK INVENTORY BUY')
        own_laser = next(a['id'] for a in view(v)[1] if a['definition'] == 'pulse-laser')
        v.request('INVENTORY 3 FIT '+own_laser+' hardpoint.1', 'OK INVENTORY FIT')
        v.request('INVENTORY 4 UNFIT '+operator_laser+' hardpoint.1', 'asset-not-owned')
        assert next(a for a in view(v)[1] if a['id'] == own_laser)['slot'] == 'hardpoint.1'
        v.close()
    finally: stop(process)
    offline('SNAPSHOT', 'checkpoint')
    process, port = start()
    try:
        p = peer(port); p.request('INVENTORY 2 BUY pulse-laser', 'OK INVENTORY BUY')
        _, assets = view(p); old_laser = [a['id'] for a in assets if a['definition'] == 'pulse-laser'][-1]
        p.request('INVENTORY 3 FIT '+old_laser+' hardpoint.2', 'OK INVENTORY FIT'); p.close()
    finally: stop(process)
    offline('RESTORE', 'checkpoint')
    offline('RESTORE', 'checkpoint', False)
    process, port = start()
    try:
        p = peer(port); meta, assets = view(p); assert len(assets) == 4 and meta['next'] == '4'
        p.request('INVENTORY 2 BUY pulse-laser', 'OK INVENTORY BUY')
        p.request('INVENTORY 3 FIT '+old_laser+' hardpoint.2', 'OK INVENTORY FIT')
        assert len(view(p)[1]) == 4, 'Restored receipt replay must not allocate/fit twice'
        answer = p.request('INVENTORY 4 BUY pulse-laser', 'OK INVENTORY BUY')
        created = fields(next(x for x in answer if x.startswith('OK INVENTORY BUY')))['asset']
        assert created != old_laser, 'Native recovery must never reissue an identity'
        p.close()
    finally: stop(process)
    offline('RESET', 'reseed')
    process, port = start()
    try:
        p = peer(port); meta, assets = view(p); assert len(assets) == 3 and meta['next'] == '5'
        assert created not in {a['id'] for a in assets} and old_laser not in {a['id'] for a in assets}
        p.request('INVENTORY 4 BUY pulse-laser', 'OK INVENTORY BUY')
        assert len(view(p)[1]) == 3, 'Reset retains consumed sequences'
        p.close()
    finally: stop(process)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--server', required=True)
    ap.add_argument('--legacy-server')
    args = ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g2-') as directory:
        root = pathlib.Path(directory); root.chmod(0o700)
        cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        db = root / 'universe.db'
        command = [args.server, '4242', str(db), '--cert', str(cert), '--key', str(key)]
        def offline(action, path=db, success=True):
            cmd = command.copy(); cmd[2] = str(path)
            r = subprocess.run(cmd + ['--inventory-migration', action], capture_output=True, text=True, timeout=15)
            assert (r.returncode == 0) == success, (r.stdout, r.stderr)
            return r
        def start(binary=args.server, path=db):
            cmd = command.copy(); cmd[0] = binary; cmd[1] = str(free_port()); cmd[2] = str(path)
            p = subprocess.Popen(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
            for _ in range(150):
                if p.poll() is not None: raise AssertionError(p.stderr.read())
                try:
                    with socket.create_connection(('127.0.0.1', int(cmd[1])), timeout=.05):
                        return p, int(cmd[1])
                except OSError: time.sleep(.02)
            raise AssertionError('Server not ready')
        def connect(port, binary=False):
            p = Peer(port, cert, binary)
            p.request('LOGIN pilot password-for-local-fixture', 'OK LOGIN')
            return p
        process, port = start()
        try:
            a = Peer(port, cert)
            a.request('INVENTORY LIST 0', 'ERR login-required')
            a.request('CREATE pilot password-for-local-fixture Pilot', 'OK CREATED')
            a.request('ACCEPT', 'OK MISSION ACCEPTED')
            meta, initial = view(a); assert meta['equipment'] == '3' and meta['next'] == '1'
            a.request('INVENTORY 1 BUY pulse-laser', 'OK INVENTORY BUY')
            first = a.request('INVENTORY 1 BUY pulse-laser', 'OK INVENTORY BUY')
            a.request('INVENTORY 1 BUY mining-mk2', 'operation-id-reused')
            b = connect(port, binary=True)
            with concurrent.futures.ThreadPoolExecutor(2) as pool:
                results = list(pool.map(lambda p: p.request('INVENTORY 2 BUY pulse-laser', 'OK INVENTORY BUY'), [a, b]))
            assert next(x for x in results[0] if x.startswith('OK INVENTORY')) == next(x for x in results[1] if x.startswith('OK INVENTORY'))
            meta, assets = view(a); assert meta['equipment'] == '5' and meta['next'] == '3'
            lasers = [e['id'] for e in assets if e['definition'] == 'pulse-laser']; assert len(set(lasers)) == 2
            a.request(f'INVENTORY 3 FIT {lasers[0]} hardpoint.1', 'OK INVENTORY FIT')
            a.request(f'INVENTORY 4 FIT {lasers[1]} hardpoint.2', 'OK INVENTORY FIT')
            a.request('OUTFIT FIT pulse-laser', 'CLIENT_UPDATE_REQUIRED')
            a.request('INVENTORY 5 WITHDRAW ore -1', 'inventory-rejected')
            a.request('INVENTORY 5 FIT foreign-asset hardpoint.1', 'asset-not-owned')
            a.request(f'INVENTORY 5 UNFIT {lasers[1]} hardpoint.2', 'OK INVENTORY UNFIT')
            a.request(f'INVENTORY 6 WITHDRAW_ASSET {lasers[1]}', 'OK INVENTORY WITHDRAW_ASSET')
            a.request('INVENTORY 7 BUY_RESOURCE food 8', 'inventory-rejected')
            a.request('INVENTORY 7 STORE ore 18446744073709551616', 'inventory-rejected')
            # A failed native pre-commit save must return no payment/ID/receipt.
            before = db.read_bytes(); root.chmod(0o500)
            try: a.request('INVENTORY 7 BUY engine-basic', 'persistence-failed')
            finally: root.chmod(0o700)
            assert db.read_bytes() == before
            a.request('INVENTORY 7 BUY engine-basic', 'OK INVENTORY BUY')
            assert view(a)[0]['next'] == '8'
            a.close(); b.close()
        finally:
            root.chmod(0o700); stop(process)
        # Seed position only; the real MINE command must set the acceptance flag.
        edit_ship(db, x=0, y=280, docked=0)
        process, port = start()
        try:
            a = connect(port)
            a.request('MINE', 'OK MINED')
            a.close()
        finally: stop(process)
        edit_ship(db, x=0, y=0, docked=0)
        process, port = start()
        try:
            a = connect(port); a.request('DOCK', 'ore-retained=1')
            assert view(a)[0]['next'] == '8'
            a.request('TURNIN', 'objective-incomplete')
            a.request('INVENTORY 8 STORE ore ALL', 'OK INVENTORY STORE')
            a.request('INVENTORY 9 WITHDRAW ore ALL', 'OK INVENTORY WITHDRAW')
            b = connect(port, binary=True)
            with concurrent.futures.ThreadPoolExecutor(2) as pool:
                results = list(pool.map(lambda p: p.request('INVENTORY 10 SELL ore ALL', 'OK INVENTORY SELL'), [a, b]))
            assert view(a)[0]['delivered'] == '1'
            with concurrent.futures.ThreadPoolExecutor(2) as pool:
                claims = list(pool.map(lambda p: p.request('TURNIN'), [a, b]))
            assert sum(x.startswith('OK MISSION COMPLETE') for lines in claims for x in lines) == 1
            assert sum('ERR mission-not-active' in x for lines in claims for x in lines) == 1
            a.request('TURNIN', 'mission-not-active')
            a.request('INVENTORY 10 SELL ore ALL', 'OK INVENTORY SELL')
            profile = a.request('PROFILE', 'PROFILE ')
            assert any('mission-stage=2' in x for x in profile)
            a.close(); b.close()
        finally: stop(process)
        saved = db.read_text(); h = next(x.split('\t') for x in saved.splitlines() if x.startswith('H\t'))
        assert int(h[6]) == 510 and int(h[7]) == 30, h[:9] # 1500 - 1300 + 60 + 250; 5 + 25 XP.
        from urllib.parse import unquote
        assert 'corp.orion=10:' in unquote(h[35]) and 'authority.kepler=5:' in unquote(h[35])
        original_reputation = h[35]
        edit_ship(db, ore=1)
        process, port = start()
        try:
            a = connect(port)
            a.request('INVENTORY 10 SELL ore ALL', 'OK INVENTORY SELL')
            a.request('TURNIN', 'mission-not-active')
            assert view(a)[0]['next'] == '11'
            cargo = a.request('INVENTORY LIST 0', 'INVENTORY END')
            assert any('location=cargo resource=ore quantity=1' in x for x in cargo), 'Old sell-all cannot consume newly held ore'
            # Exercise bounded persisted receipts, not just the shared model.
            for sequence in range(11, 141):
                a.request(f'INVENTORY {sequence} BUY engine-basic', 'OK INVENTORY BUY')
            a.request('INVENTORY 1 BUY pulse-laser', 'operation-expired-no-replay')
            a.close()
        finally: stop(process)
        assert next(x.split('\t')[35] for x in db.read_text().splitlines() if x.startswith('H\t')) == original_reputation
        assert next(x.split('\t')[6:8] for x in db.read_text().splitlines() if x.startswith('H\t')) == ['510', '30']
        # Reload an already-evicted window through the real strict loader. Both
        # old purchase and sell-all intents must remain expired after restart,
        # while the oldest/newest retained receipts replay without new assets.
        def replay_holdings():
            rows = [line.split('\t') for line in db.read_text().splitlines()]
            profile = next(row for row in rows if row[0] == 'H')
            return (sorted(tuple(row) for row in rows if row[0] in ('I', 'J', 'Q', 'O')),
                    profile[6:9], profile[23], profile[35],
                    sorted((row[2], *row[11:14]) for row in rows if row[0] == 'S'))
        before_replay = replay_holdings()
        receipts = {int(row[2]): unquote(row[4]) for row in
                    (line.split('\t') for line in db.read_text().splitlines()) if row[0] == 'O'}
        assert sorted(receipts) == list(range(13, 141)), 'Exactly 128 successful receipts must survive eviction'
        for _ in range(2):
            process, port = start()
            try:
                for binary in (False, True):
                    a = connect(port, binary=binary)
                    meta, _ = view(a)
                    assert meta['next'] == '141' and meta['equipment'] == '136'
                    for expired in ('1 BUY pulse-laser', '10 SELL ore ALL', '12 BUY engine-basic'):
                        a.request('INVENTORY ' + expired, 'ERR inventory-rejected reason=operation-expired-no-replay')
                    for retained in (13, 140):
                        answer = a.request(f'INVENTORY {retained} BUY engine-basic', receipts[retained])
                        assert next(line for line in answer if line.startswith('OK INVENTORY ')) == receipts[retained]
                    a.request('INVENTORY 140 BUY pulse-laser', 'operation-id-reused')
                    meta, _ = view(a)
                    assert meta['next'] == '141' and meta['equipment'] == '136'
                    cargo = a.request('INVENTORY LIST 0', 'INVENTORY END')
                    assert any('location=cargo resource=ore quantity=1' in line for line in cargo)
                    a.close()
            finally: stop(process)
            assert replay_holdings() == before_replay, 'Restarted replay/expiry must preserve all identities, locations, counts, receipts, credits, XP and reputation'
        print('PASS G2 128-receipt window: evicted purchases/sale rejected and retained boundaries replay unchanged over text/binary across two restarts')
        # Legacy boundary: remove only the new schema/records, preserve the real
        # fleet and redundant H projection. Inventory is rebuilt from S once.
        legacy_rows = [x for x in db.read_text().splitlines() if not x.startswith(('V\tINVENTORY', 'I\t', 'J\t', 'Q\t', 'O\t'))]
        # Synthetic legacy holdings have one instance per definition per ship;
        # this fixture is not an exporter/downgrade for unrepresentable G2 assets.
        for n, row in enumerate(legacy_rows):
            if row.startswith(('H\t', 'S\t')):
                f = row.split('\t'); idx = 25 if f[0] == 'H' else 23
                f[idx] += ',engine-efficient'; legacy_rows[n] = '\t'.join(f)
        legacy = seal(legacy_rows)
        db.write_text(legacy); db.chmod(0o600)
        original = db.read_bytes()
        rejected = subprocess.run(command, capture_output=True, text=True, timeout=10)
        assert rejected.returncode != 0 and 'offline G2 migration required' in rejected.stderr, rejected.stderr
        assert db.read_bytes() == original
        planned = offline('plan'); assert db.read_bytes() == original and not pathlib.Path(str(db) + '.pre-g2').exists()
        moves = [json.loads(x) for x in planned.stdout.splitlines() if 'spare-relocation' in x]
        assert moves and all(m['original_ship'] and m['destination_station'] == 'KEPLER' for m in moves)
        offline('apply'); assert pathlib.Path(str(db) + '.pre-g2').read_bytes() == original
        migrated = db.read_bytes(); offline('apply'); assert db.read_bytes() == migrated
        ids1 = [x.split('\t')[2] for x in db.read_text().splitlines() if x.startswith('J\t')]
        clone = root / 'clone.db'; clone.write_bytes(original); clone.chmod(0o600)
        offline('apply', clone)
        assert ids1 == [x.split('\t')[2] for x in clone.read_text().splitlines() if x.startswith('J\t')]
        # Valid legacy shapes that the G2 physical/capacity contract cannot map.
        base_rows = original.decode().splitlines()
        record = next(r.split('\t') for r in base_rows if r.startswith('S\t'))
        mule = record.copy(); mule[3] = 'TITAN_MULE'; mule[16] = '120'; mule[18] = '130'
        bad = root / 'bad.db'; bad.write_text(seal(['\t'.join(mule) if r.startswith('S\t') else r for r in base_rows])); bad.chmod(0o600)
        checksum = hashlib.sha256(bad.read_bytes()).digest()
        conflict = offline('apply', bad, success=False)
        assert 'migration-incompatible ship=' in conflict.stderr and 'module=pulse-laser slot=hardpoint.1' in conflict.stderr
        assert hashlib.sha256(bad.read_bytes()).digest() == checksum and not pathlib.Path(str(bad) + '.pre-g2').exists()
        overflow = root / 'overflow.db'; many = []
        for n in range(60):
            f = record.copy(); f[2] = 'legacy-extra-'+str(n); f[30] = '1'; f[31] = '0'; f[11:14] = ['0','0','0']
            many.append('\t'.join(f))
        overflow.write_text(seal(base_rows+many)); overflow.chmod(0o600)
        content = overflow.read_bytes(); conflict = offline('apply', overflow, success=False)
        assert 'migration-equipment-limit ship=' in conflict.stderr and 'current=256 requested=1 limit=256' in conflict.stderr
        assert overflow.read_bytes() == content and not pathlib.Path(str(overflow)+'.pre-g2').exists()
        # An undocked zero-cargo hull's last recorded station remains authoritative.
        raptor = record.copy(); raptor[3] = 'ASTER_RAPTOR'; raptor[10] = '0'; raptor[11:14] = ['0','0','0']; raptor[14] = '1'
        raptor[15:19] = ['80','80','72','72']; raptor[27] = ''
        zero = root/'zero-cargo.db'; zero.write_text(seal(['\t'.join(raptor) if r.startswith('S\t') else r for r in base_rows])); zero.chmod(0o600)
        zero_plan = offline('plan', zero)
        zero_moves = [json.loads(x) for x in zero_plan.stdout.splitlines() if 'spare-relocation' in x]
        assert len(zero_moves) == 2 and all(x['original_ship'] == record[2] and x['destination_station'] == 'CINDER' for x in zero_moves)
        offline('apply', zero)
        # A legacy already-earned turn-in entitlement imports without a second
        # ore payment, then completes exactly once across reconnect/restart.
        entitlement_rows = []
        for row in base_rows:
            if row.startswith('H\t'):
                f = row.split('\t')[:35]; f[6:9] = ['260','5','1']; f[23] = '1'; row = '\t'.join(f)
            elif row.startswith('S\t'):
                f = row.split('\t'); f[11] = '0'; row = '\t'.join(f)
            entitlement_rows.append(row)
        entitled = root/'entitled.db'; entitled.write_text(seal(entitlement_rows)); entitled.chmod(0o600)
        offline('apply', entitled)
        ent = next(r.split('\t') for r in entitled.read_text().splitlines() if r.startswith('H\t'))
        assert ent[6:9] == ['260','5','1'], 'Import must not pay for a historical delivery'
        process, port = start(path=entitled)
        try:
            a = connect(port); assert view(a)[0]['delivered'] == '1'
            a.request('TURNIN', 'OK MISSION COMPLETE'); a.request('TURNIN', 'mission-not-active'); a.close()
        finally: stop(process)
        process, port = start(path=entitled)
        try:
            a = connect(port); a.request('TURNIN', 'mission-not-active'); a.close()
        finally: stop(process)
        ent = next(r.split('\t') for r in entitled.read_text().splitlines() if r.startswith('H\t'))
        assert ent[6:9] == ['510','30','2'] and 'corp.orion=10:' in unquote(ent[35]) and 'authority.kepler=5:' in unquote(ent[35])
        # Held ore without the accepted mission's mining proof cannot qualify.
        no_proof = []
        for row in entitlement_rows:
            if row.startswith('H\t'):
                f = row.split('\t'); f[23] = '0'; row = '\t'.join(f)
            elif row.startswith('S\t'):
                f = row.split('\t'); f[11] = '1'; row = '\t'.join(f)
            no_proof.append(row)
        unqualified = root/'unqualified.db'; unqualified.write_text(seal(no_proof)); unqualified.chmod(0o600)
        offline('apply', unqualified)
        process, port = start(path=unqualified)
        try:
            a = connect(port); assert view(a)[0]['delivered'] == '0'
            a.request('INVENTORY 1 SELL ore ALL', 'OK INVENTORY SELL'); assert view(a)[0]['delivered'] == '0'
            a.request('TURNIN', 'objective-incomplete'); a.close()
        finally: stop(process)
        if args.legacy_server:
            failed = subprocess.run([args.legacy_server, '4242', str(db), '--validate-state', '--cert', str(cert), '--key', str(key)], capture_output=True, timeout=10)
            assert failed.returncode != 0, 'Old binary must reject G2 schema'
            rollback = root / 'rollback.db'; shutil.copyfile(str(db) + '.pre-g2', rollback); rollback.chmod(0o600)
            passed = subprocess.run([args.legacy_server, '4242', str(rollback), '--validate-state', '--cert', str(cert), '--key', str(key)], capture_output=True, timeout=10)
            assert passed.returncode == 0, passed.stderr
        recovery_checks(args.server, root)
        latencies = sorted(Peer.inventory_latencies)
        print('G2_LOCAL_LATENCY '+json.dumps({'commands':len(latencies),'p50_ms':round(latencies[len(latencies)//2],3),'p95_ms':round(latencies[int((len(latencies)-1)*.95)],3),'p99_ms':round(latencies[int((len(latencies)-1)*.99)],3)}))
        print('PASS G2 TLS text/binary, concurrent once-only sale/allocation, failed-save rollback, restart, ore/mission conservation, offline migration and compatible rollback')


if __name__ == '__main__': main()
