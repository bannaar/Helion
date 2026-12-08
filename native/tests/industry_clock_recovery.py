#!/usr/bin/env python3
"""Actual clock isolation and native recovery on disposable TEST fixtures."""
import argparse
import json
import os
import pathlib
import shlex
import subprocess
import tempfile
import time
from inventory_integration import Peer,fields,seal
from tls_integration import certificate,start_server,stop,free_port

PASSWORD='G3-Recovery-Fixture-2026'

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--server',required=True);args=ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g3-clock-') as d:
        root=pathlib.Path(d);cert,key=certificate(root,'identity','DNS:localhost,IP:127.0.0.1');cert.chmod(0o600)
        verifier=subprocess.run([args.server,'--hash-password'],input=PASSWORD+'\n',capture_output=True,text=True,check=True).stdout.strip()
        access=root/'access';access.write_text('HELION_ACCESS_V1 test fixture\nadmin DEV_ADMIN '+verifier+'\npilot INVITED_TESTER '+verifier+'\n');access.chmod(0o600)
        extra=['--environment','test','--access-file',str(access),'--test-economy','production-like'];db=root/'state.db'
        process,port=start_server(args.server,root,cert,key,db.name,extra)
        try:
            p=Peer(port,cert);p.request('CREATE admin '+PASSWORD+' Admin','OK CREATED');p.request('CREATE pilot '+PASSWORD+' Pilot','OK CREATED');p.close()
        finally:stop(process)
        data=[r.split('\t') for r in db.read_text().splitlines()]
        for r in data:
            if r[:3]==['W','pilot','META']:r[12]='1'
        index=next(i for i,r in enumerate(data) if r[:3]==['W','pilot','END']);data.insert(index,['W','pilot','STATION','KEPLER']+['2']+['0']*13)
        db.write_text(seal(['\t'.join(r) for r in data]));db.chmod(0o600)
        # Interpose ONLY realtime on this disposable server process. The
        # shipping executable has no time-override flag or environment hook.
        source=root/'clock.c';library=root/'clock.so';offset=root/'offset';offset.write_text('0')
        source.write_text(r'''
#define _GNU_SOURCE
#include <time.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
int clock_gettime(clockid_t id,struct timespec *ts) {
 int result=syscall(SYS_clock_gettime,id,ts);
 if(result==0 && id==CLOCK_REALTIME) {
  const char *path=getenv("FIXTURE_REALTIME_OFFSET");
  if(path) {int fd=open(path,O_RDONLY);if(fd>=0){char b[40]={0};int n=read(fd,b,39);close(fd);if(n>0)ts->tv_sec+=strtol(b,0,10);}}
 }
 return result;
}
time_t time(time_t *out) {struct timespec ts;if(clock_gettime(CLOCK_REALTIME,&ts))return (time_t)-1;if(out)*out=ts.tv_sec;return ts.tv_sec;}
''')
        subprocess.run(['cc','-shared','-fPIC',str(source),'-o',str(library)],capture_output=True,check=True,timeout=30)
        asan=next((line.split('=>',1)[1].strip().split()[0] for line in subprocess.run(['ldd',args.server],capture_output=True,text=True,check=True).stdout.splitlines() if 'libasan.so' in line and '=>' in line),'')
        preload=(asan+':' if asan else '')+str(library)
        wrapper=root/'server';wrapper.write_text('#!/bin/sh\nexec env LD_PRELOAD='+shlex.quote(preload)+' FIXTURE_REALTIME_OFFSET='+shlex.quote(str(offset))+' '+shlex.quote(args.server)+' "$@"\n');wrapper.chmod(0o700)
        process,port=start_server(str(wrapper),root,cert,key,db.name,extra)
        def op(p,command):
            n=fields(p.request('INVENTORY LIST 0')[0])['next'];answer=p.request('INVENTORY '+n+' '+command)
            return next(r for r in answer if r.startswith('OK INVENTORY '))
        try:
            p=Peer(port,cert,True);p.request('LOGIN pilot '+PASSWORD,'OK LOGIN');answer=op(p,'START refine-alloy');job=fields(answer)['job'];started=time.monotonic()
            offset.write_text('31536000');time.sleep(2)
            future=json.loads(pathlib.Path(str(db)+'.status.json').read_text())['timestamp']
            assert future>time.time()+30000000
            offset.write_text('-31536000');time.sleep(2)
            past=json.loads(pathlib.Path(str(db)+'.status.json').read_text())['timestamp']
            assert past<time.time()-30000000
            view=p.request('INDUSTRY LIST 0');assert any('phase=active' in r for r in view)
            offset.write_text('0')
            while time.monotonic()-started<10.2:time.sleep(.1)
            op(p,'BLUEPRINT COPY') # settle productive time through transaction
            assert any('phase=ready' in r for r in p.request('INDUSTRY LIST 0'))
            p.close()
        finally:stop(process)
        def recovery(action,identity):
            return subprocess.run([args.server,str(free_port()),str(db),*extra,'--cert',str(cert),'--key',str(key),'--test-recovery','TEST',action,identity,'--operator','admin'],input=PASSWORD+'\n',capture_output=True,text=True,timeout=15)
        r=recovery('SNAPSHOT','ready');assert r.returncode==0,(r.stdout,r.stderr)
        snapshot=root/'.helion-test-snapshots/ready.snapshot';assert snapshot.is_file() and snapshot.stat().st_mode&0o777==0o600
        # Matching ledger can restore a controlled non-industrial divergence.
        data=db.read_text().splitlines();changed=[]
        for r in data:
            f=r.split('\t')
            if f[:2]==['H','pilot']:f[6]=str(int(f[6])+1)
            changed.append('\t'.join(f))
        db.write_text(seal(changed));db.chmod(0o600)
        assert recovery('RESTORE','ready').returncode==0
        assert recovery('RESTORE','ready').returncode!=0 # once-only native recovery receipt
        assert recovery('SNAPSHOT','before-claim').returncode==0
        process,port=start_server(args.server,root,cert,key,db.name,extra)
        try:
            p=Peer(port,cert);p.request('LOGIN pilot '+PASSWORD,'OK LOGIN');op(p,'CLAIM '+job);p.close()
        finally:stop(process)
        committed=db.read_bytes();r=recovery('RESTORE','before-claim')
        assert r.returncode!=0 and 'industry-recovery-progress-conflict' in r.stdout+r.stderr,(r.stdout,r.stderr)
        assert db.read_bytes()==committed
        assert recovery('SNAPSHOT','before-new-owner').returncode==0
        access.write_text(access.read_text()+'later INVITED_TESTER '+verifier+'\n')
        process,port=start_server(args.server,root,cert,key,db.name,extra)
        try:
            p=Peer(port,cert);p.request('CREATE later '+PASSWORD+' Later','OK CREATED');op(p,'BLUEPRINT COPY');p.close()
        finally:stop(process)
        committed=db.read_bytes();r=recovery('RESTORE','before-new-owner')
        assert r.returncode!=0 and 'industry-recovery-progress-conflict owner=later' in r.stdout+r.stderr,(r.stdout,r.stderr)
        assert db.read_bytes()==committed
        print('PASS actual forward/backward realtime shifts do not accelerate jobs; native TEST snapshot/restore, once-only recovery, advanced or newly created industrial-owner rollback conflicts leave active fixture unchanged')

if __name__=='__main__':main()
