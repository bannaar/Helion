#!/usr/bin/env python3
"""G3 authoritative transactions on disposable loopback TLS state only.

Near-completion and position fixtures are edited offline, never by a shipping
clock override. The separate graphical route exercises real extraction and time.
"""
import argparse
import concurrent.futures
import json
import pathlib
import subprocess
import tempfile
import time
from inventory_integration import Peer, fields, seal
from tls_integration import certificate, start_server, stop

PASSWORD = 'Fixture-G3-Route-2026'

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--server', required=True); args = ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g3-native-') as d:
        root = pathlib.Path(d); cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        db = root/'g3.db'; process = None
        def start(): return start_server(args.server, root, cert, key, db.name)
        def peer(binary=False, user='pilot'):
            p = Peer(port, cert, binary); p.request('LOGIN '+user+' '+PASSWORD, 'OK LOGIN'); return p
        def rows(): return [r.split('\t') for r in db.read_text().splitlines()]
        def stable(): return sorted(r for r in rows() if r[0] in ('H','S','I','J','Q','O','W'))
        def profile(user='pilot'): return next(r for r in rows() if r[:2] == ['H',user])
        def seq(p):
            response = p.request('INVENTORY LIST 0', 'INVENTORY END')
            return int(fields(next(r for r in response if r.startswith('INVENTORY META ')))['next'])
        def op(p, text, success=True):
            n = seq(p); out = p.request(f'INVENTORY {n} '+text)
            if success:
                answer = next((r for r in out if r.startswith('OK INVENTORY ')), None)
                assert answer, (text,out)
                return n, answer
            assert any(r.startswith('ERR ') for r in out), (text,out)
            return n,out
        def jobs(): return [r for r in rows() if r[:3] == ['W','pilot','JOB']]
        def complete(p, recipe, bp=''):
            nonlocal process, port
            _, answer = op(p, 'START '+recipe+(' '+bp if bp else '')); identity = fields(answer)['job']
            p.close(); stop(process)
            before = db.read_text().splitlines(); changed = []
            for line in before:
                f = line.split('\t')
                if f[:4] == ['W','pilot','JOB',identity]:
                    assert f[6] == 'active' and int(f[7]) > 0; f[7] = '1'; line = '\t'.join(f)
                changed.append(line)
            db.write_text(seal(changed)); db.chmod(0o600)
            process, port = start(); p = peer(); time.sleep(.03)
            op(p, 'CLAIM '+identity)
            return p, identity
        process, port = start()
        try:
            p = Peer(port, cert); p.request('CREATE pilot '+PASSWORD+' G3Pilot', 'OK CREATED')
            p.request('INDUSTRY LIST 0', 'INDUSTRY END')
            before = stable(); op(p,'START casing',False); assert stable() == before
            _, answer = op(p,'BLUEPRINT COPY'); bp = fields(answer)['blueprint']; assert profile()[6] == '1450'
            # Exercise the authoritative extraction command and shared cooldown,
            # with only position/docking setup supplied by an offline fixture.
            p.close(); stop(process)
            for item, x, y, amount in [('ferrous-ore',-240,-160,2),('copper-ore',-280,-80,3),('silicate-ore',-280,0,3)]:
                saved = []
                for row in rows():
                    if row[:2] == ['S','pilot']:
                        row[5:10] = [str(x),str(y),'0','0','0']; row[10] = '0'
                    saved.append('\t'.join(row))
                db.write_text(seal(saved)); db.chmod(0o600); process, port = start(); p = peer()
                for n in range(amount):
                    operation, answer = op(p,'EXTRACT '+item)
                    original = stable()
                    replay = p.request(f'INVENTORY {operation} EXTRACT '+item)
                    assert answer in replay and stable() == original
                    if n+1 < amount: time.sleep(1.6)
                p.close(); stop(process)
            # Actual physical traversal is checked by the graphical acceptance.
            saved = []
            for row in rows():
                if row[:2] == ['S','pilot']: row[5:10]=['0','0','0','0','0']; row[10]='1'
                saved.append('\t'.join(row))
            db.write_text(seal(saved)); db.chmod(0o600); process,port=start();p=peer()
            for item in ['ferrous-ore','copper-ore','silicate-ore']: op(p,'STORE_MATERIAL '+item+' ALL')
            assert profile()[6:9] == ['1450','0','0']
            for recipe,n in [('refine-alloy',2),('refine-conductive',3),('refine-glass',1),('refine-ceramic',1),('refine-silicon',1),('casing',2),('optical-assembly',1),('capacitor',2),('control-circuitry',1),('thermal-exchanger',1),('conductive-assembly',2)]:
                for _ in range(n): p,_=complete(p,recipe)
            p,laser_job=complete(p,'pulse-laser',bp)
            assert profile()[6:9] == ['1393','0','0']
            assets=[r for r in rows() if r[:2]==['J','pilot']]
            laser=next(r[2] for r in assets if r[3]=='pulse-laser');assert len(assets)==4
            station=next(r for r in rows() if r[:4]==['W','pilot','STATION','KEPLER'])
            assert list(map(int,station[4:]))==[0,0,0,0,1,2,2,3,0,0,0,0,0,0]
            op(p,'FIT '+laser+' hardpoint.1'); before=stable()
            op(p,'CLAIM '+laser_job,False);op(p,'START pulse-laser '+bp,False);assert stable()==before
            # Foreign account and repeated claims must not obtain another output.
            other=Peer(port,cert,True);other.request('CREATE other '+PASSWORD+' Other','OK CREATED')
            other_before=stable();op(other,'CLAIM '+laser_job,False);op(other,'FIT '+laser+' hardpoint.1',False);assert stable()==other_before;other.close()
            # Same operation ID over simultaneous sessions has exactly one debit.
            number=seq(p);p.close();before_credits=int(profile()[6])
            def buy(binary):
                a=peer(binary)
                try:return a.request(f'INVENTORY {number} BLUEPRINT COPY')
                finally:a.close()
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool: answers=list(pool.map(buy,[False,True]))
            receipts=[next(r for r in out if r.startswith('OK INVENTORY BLUEPRINT ')) for out in answers]
            assert receipts[0]==receipts[1] and int(profile()[6])==before_credits-50
            before=stable();stop(process);committed=stable();time.sleep(.2);process,port=start()
            for binary in (False,True):
                a=peer(binary);assert receipts[0] in a.request(f'INVENTORY {number} BLUEPRINT COPY');a.close()
            assert stable()==committed
            print('PASS G3 native TLS extraction/cooldown, route, purchased copy, surplus, fitting, ownership, concurrent replay and restart')
        finally:
            if process is not None and process.poll() is None: stop(process)

if __name__ == '__main__': main()
