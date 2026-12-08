#!/usr/bin/env python3
"""Disposable G3 boundaries. Offline seeded inputs/short jobs are fixtures,
while cadence, interruption, restart and queued timing use real elapsed time.
"""
import argparse
import os
import concurrent.futures
import pathlib
import signal
import shlex
import subprocess
import tempfile
import time
from inventory_integration import Peer,fields,seal
from tls_integration import certificate,start_server,stop,free_port

PASSWORD='G3-Boundary-Fixture-2026'

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--server',required=True);ap.add_argument('--previous-server',default=os.environ.get('HELION_PREVIOUS_SERVER'));a=ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g3-boundaries-') as d:
        root=pathlib.Path(d);cert,key=certificate(root,'server','DNS:localhost,IP:127.0.0.1');db=root/'state.db';process=None
        def rows():return [r.split('\t') for r in db.read_text().splitlines()]
        def write(data):db.write_text(seal(['\t'.join(r) for r in data]));db.chmod(0o600)
        fault=root/'fault-on';library=root/'save-fault.so'
        subprocess.run(['c++','-std=c++17','-shared','-fPIC',str(pathlib.Path(__file__).with_name('migration_fault.cpp')),'-o',str(library),'-ldl'],capture_output=True,check=True,timeout=30)
        dependencies=subprocess.run(['ldd',a.server],capture_output=True,text=True,check=True).stdout
        asan=next((line.split('=>',1)[1].strip().split()[0] for line in dependencies.splitlines() if 'libasan.so' in line and '=>' in line),'')
        wrapper=root/'server';wrapper.write_text('#!/bin/sh\nexec env LD_PRELOAD='+shlex.quote((asan+':' if asan else '')+str(library))+' HELION_TEST_MIGRATION_DESTINATION='+shlex.quote(str(db))+' HELION_TEST_MIGRATION_AFTER_BACKUP='+shlex.quote(str(fault))+' '+shlex.quote(a.server)+' "$@"\n');wrapper.chmod(0o700)
        def start():return start_server(str(wrapper),root,cert,key,db.name)
        def login(binary=False,user='pilot'):
            p=Peer(port,cert,binary);p.request('LOGIN '+user+' '+PASSWORD,'OK LOGIN');return p
        def sequence(p):return int(fields(p.request('INVENTORY LIST 0')[0])['next'])
        def op(p,cmd,ok=True,n=None):
            n=sequence(p) if n is None else n;out=p.request(f'INVENTORY {n} '+cmd)
            assert any(r.startswith('OK INVENTORY ') if ok else r.startswith('ERR ') for r in out),(cmd,out)
            return n,out
        def ledger():return [r for r in rows() if r[0] in ('H','I','J','Q','O','W')]
        def jobs():return [r for r in rows() if r[:3]==['W','pilot','JOB']]
        def jobid(out):return fields(next(r for r in out if r.startswith('OK INVENTORY ')))['job']
        def remaining(identity):return int(next(r for r in jobs() if r[3]==identity)[7])
        def pause(p):
            nonlocal process
            p.close();stop(process);process=None
        def restart():
            nonlocal process,port
            process,port=start();return login()
        def fast(p,identity,claim=True):
            pause(p);data=rows()
            for r in data:
                if r[:4]==['W','pilot','JOB',identity]:r[7]='1'
            write(data);p=restart();time.sleep(.03)
            if claim:op(p,'CLAIM '+identity)
            return p
        process,port=start()
        try:
            p=Peer(port,cert);p.request('CREATE pilot '+PASSWORD+' Pilot','OK CREATED');p.request('CREATE other '+PASSWORD+' Other','OK CREATED');pause(p)
            data=rows()
            for r in data:
                if r[:2]==['H','pilot']:r[6]='50000'
                if r[:3]==['W','pilot','META']:r[12]='1'
            data.insert(-1,['W','pilot','STATION','KEPLER']+list(map(str,[8,8,8,40,40,40,40,40,4,2,4,2,2,4])))
            # Records must precede the owner's END, not the global trailer.
            station=data.pop(-2);idx=next(i for i,r in enumerate(data) if r[:3]==['W','pilot','END']);data.insert(idx,station)
            write(data);p=restart()
            # An open failure must not charge, reserve, allocate or advance ID.
            n=sequence(p);before=ledger();fault.touch()
            op(p,'BLUEPRINT ORIGINAL',False,n);assert ledger()==before
            fault.unlink();_,answer=op(p,'BLUEPRINT ORIGINAL',n=n)
            original=fields(next(r for r in answer if r.startswith('OK ')))['blueprint']
            # Concurrent shared operation across both transports is one copy job.
            n=sequence(p);p.close()
            def request(binary,cmd):
                q=login(binary)
                try:return q.request(f'INVENTORY {n} '+cmd)
                finally:q.close()
            with concurrent.futures.ThreadPoolExecutor(2) as pool:answers=list(pool.map(lambda b:request(b,'START copy-pulse-laser '+original),(False,True)))
            j=jobid(answers[0]);assert j==jobid(answers[1]) and len(jobs())==1
            p=login();op(p,'START copy-pulse-laser '+original,False)
            other=login(True,'other');op(other,'START copy-pulse-laser '+original,False);op(other,'CANCEL '+j,False);op(other,'CLAIM '+j,False);other.close()
            # Failed cancellation preserves active lock and held fee.
            n=sequence(p);before=ledger();fault.touch();op(p,'CANCEL '+j,False,n);assert ledger()==before;fault.unlink()
            op(p,'CANCEL '+j,n=n);op(p,'CANCEL '+j,False)
            _,answer=op(p,'START copy-pulse-laser '+original);j=jobid(answer);p=fast(p,j)
            copied=next(r[3] for r in rows() if r[:3]==['W','pilot','BP'] and r[4]=='0')
            op(p,'START copy-pulse-laser '+copied,False)
            # Purchased/produced copy exhausted at productive start, active cancel
            # loses its run. Original remains reusable after completed assembly.
            _,answer=op(p,'START pulse-laser '+copied);j=jobid(answer);op(p,'CANCEL '+j);op(p,'START pulse-laser '+copied,False)
            _,answer=op(p,'START pulse-laser '+original);j=jobid(answer)
            p=fast(p,j,False)
            n=sequence(p);claimers=[login(False),login(True)]
            before=ledger();fault.touch();op(p,'CLAIM '+j,False,n);assert ledger()==before;fault.unlink()
            # Storage failure correctly closes admission to NEW connections.
            # Already authenticated peers can retry the same durable intent.
            p.close()
            def claim(q):
                try:return q.request(f'INVENTORY {n} CLAIM '+j)
                finally:q.close()
            with concurrent.futures.ThreadPoolExecutor(2) as pool:answers=list(pool.map(claim,claimers))
            assert jobid(answers[0])==jobid(answers[1])==j
            p=login();op(p,'CLAIM '+j,False)
            assert len([r for r in rows() if r[:2]==['J','pilot'] and r[3]=='pulse-laser'])==1
            _,answer=op(p,'START copy-pulse-laser '+original);j=jobid(answer);op(p,'CANCEL '+j)
            # Queued input/fee escrow is refundable, active input/fee is not.
            _,answer=op(p,'START refine-alloy');first=jobid(answer)
            _,answer=op(p,'START refine-conductive');queued=jobid(answer)
            op(p,'START refine-glass',False);queued_row=next(r for r in jobs() if r[3]==queued);assert queued_row[6:9]==['queued','10000','0']
            cash=int(next(r[6] for r in rows() if r[:2]==['H','pilot']));op(p,'CANCEL '+queued)
            assert int(next(r[6] for r in rows() if r[:2]==['H','pilot']))==cash+1
            op(p,'CANCEL '+first);pause(p)
            # Cadence and actual queue timing: begin near the next global commit.
            # No 4 seconds before creation can be assigned to this new job.
            p=restart();time.sleep(4.1);_,answer=op(p,'START refine-alloy');first=jobid(answer)
            _,answer=op(p,'START refine-conductive');second=jobid(answer)
            time.sleep(2);r=remaining(first);assert 7600<=r<=10000,r
            assert remaining(second)==10000
            time.sleep(4.3);r=remaining(first);assert 3000<=r<=7000,r
            assert remaining(second)==10000
            # Kill without graceful flush. Recover exactly the committed time;
            # downtime is never credited, nor the unfinished partial cadence.
            committed=remaining(first);p.close();process.kill();process.wait(timeout=8);process=None
            assert remaining(first)==committed;time.sleep(2);p=restart()
            assert remaining(first)==committed;time.sleep(.25);assert remaining(first)==committed
            # Settle through an ordinary mutation, then queued work gets only
            # the residual AFTER the first job's remaining duration.
            time.sleep(committed/1000+1.0);op(p,'BLUEPRINT COPY')
            assert next(r for r in jobs() if r[3]==first)[6]=='ready'
            rem=remaining(second);assert 8200<=rem<=9700,rem
            # Persisted progress is not saved every frame (observe inode writes
            # while idle docked, without request-driven save activity).
            stamps=set();deadline=time.monotonic()+6
            while time.monotonic()<deadline:
                stamps.add(db.stat().st_mtime_ns);time.sleep(.05)
            assert len(stamps)<=3,len(stamps)
            # Evicted receipts are tombstoned by the durable sequence highwater;
            # an old industrial intent cannot become a fresh purchase after restart.
            for _ in range(65):
                op(p,'BUY_RESOURCE food 1');op(p,'SELL food 1')
            before=ledger();op(p,'BLUEPRINT ORIGINAL',False,1);assert ledger()==before
            pause(p);p=restart();before=ledger()
            for binary in (False,True):
                q=login(binary);answer=q.request('INVENTORY 1 BLUEPRINT ORIGINAL');q.close()
                assert any('operation-expired-no-replay' in r for r in answer),answer
            assert ledger()==before
            pause(p)
            # G2 -> G3 offline migration preserves all existing holdings/IDs,
            # and plan is read-only with exact matching preimage protection.
            g3=db.read_bytes();g2=seal(['\t'.join(r) for r in rows() if r[0]!='W' and r[:2]!=['V','INDUSTRY']])
            migration=root/'migration.db';migration.write_text(g2);migration.chmod(0o600)
            cmd=[a.server,str(free_port()),str(migration),'--cert',str(cert),'--key',str(key)]
            for action in ('plan','apply','apply'):
                result=subprocess.run(cmd+['--industry-migration',action],capture_output=True,text=True,timeout=15)
                assert result.returncode==0,(action,result.stderr)
                if action=='plan':assert migration.read_text()==g2
            assert pathlib.Path(str(migration)+'.pre-g3').read_text()==g2
            kept=lambda text:sorted(r for r in text.splitlines() if r.split('\t')[0] in ('H','S','I','J','Q','O'))
            assert kept(migration.read_text())==kept(g2)
            assert db.read_bytes()==g3
            if a.previous_server:
                old=[a.previous_server,str(free_port()),str(migration),'--cert',str(cert),'--key',str(key),'--validate-state']
                upgraded=migration.read_bytes();rejected=subprocess.run(old,capture_output=True,text=True,timeout=15)
                assert rejected.returncode!=0 and migration.read_bytes()==upgraded
                rollback=root/'rollback.db';rollback.write_text(g2);rollback.chmod(0o600)
                old[2]=str(rollback);accepted=subprocess.run(old,capture_output=True,text=True,timeout=15)
                assert accepted.returncode==0,(accepted.stdout,accepted.stderr)
                assert rollback.read_text()==g2
                print('PASS actual 0.2.3 binary rejects G3 state; matching pre-G3 snapshot/binary validates without changing bytes')
            print('PASS G3 fixture original/copy reuse, active/queued cancellation, ownership, concurrent cross-transport retries, failed-save rollback; real late-creation/queue/cadence/SIGKILL/downtime timing; explicit lossless migration')
        finally:
            if process is not None and process.poll() is None:stop(process)

if __name__=='__main__':main()
