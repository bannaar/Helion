#!/usr/bin/env python3
"""Unaccelerated disposable TLS/SDL industrial route; no authoritative fixtures."""
import argparse
import os
import pathlib
import re
import subprocess
import tempfile
import time
from graphical_acceptance import free_port, start_server, stop_server, validate_bmp


def main():
    ap=argparse.ArgumentParser()
    for name in ('server','client','cert-helper'): ap.add_argument('--'+name,required=True)
    ap.add_argument('--output');ap.add_argument('--mining-only',action='store_true');args=ap.parse_args()
    phase='industry-mining' if args.mining_only else 'industry'
    with tempfile.TemporaryDirectory(prefix='helion-industry-sdl-') as d:
        root=pathlib.Path(d);captures=pathlib.Path(args.output) if args.output else root/'captures'
        captures.mkdir(parents=True,exist_ok=True)
        subprocess.run([args.cert_helper,str(root/'tls')],check=True,capture_output=True,timeout=30)
        cert,key=root/'tls/server.crt',root/'tls/server.key';db=root/'industry.db';port=free_port()
        server=start_server(args.server,port,db,cert,key)
        start=time.monotonic()
        try:
            with (captures/'client.log').open('w') as log:
                result=subprocess.run([args.client,'localhost',str(port),'--ca',str(cert),'--renderer','core',
                '--acceptance-run',str(captures),'--acceptance-phase',phase],
                env=dict(os.environ,HELION_ACCEPTANCE='1',SDL_VIDEODRIVER='x11'),
                    stdout=log,stderr=subprocess.STDOUT,text=True,timeout=240 if args.mining_only else 1500)
            output=(captures/'client.log').read_text()
            if 'Kepler-Accept-2026' in output: raise AssertionError('fixture credential leaked')
            assert result.returncode==0 and ('ACCEPTANCE PASS phase='+phase) in output,(result.returncode,output)
            if not args.mining_only:
                blocks=re.split(r'INDUSTRY TIMED start=([\w-]+) at=[\d.]+\n',output)
                assert len(blocks)==37,output
                total=0.0
                for n in range(1,len(blocks),2):
                    recipe,block=blocks[n:n+2]
                    waits=re.findall(r'INDUSTRY TIMED ready='+re.escape(recipe)+r' elapsed=([\d.]+)',block)
                    assert waits,(recipe,block)
                    elapsed=float(waits[0]);assert elapsed >= (720 if recipe=='pulse-laser' else 10)
                    total+=elapsed
                assert total>=890 and time.monotonic()-start>=890
        finally: stop_server(server)
        rows=[r.split('\t') for r in db.read_text().splitlines()]
        if args.mining_only:
            assert next(r for r in rows if r[:2]==['H','g3pilot'])[6]=='1500'
            assert next(r for r in rows if r[:4]==['W','g3pilot','STATION','KEPLER'])[4:]==['2','3','3']+['0']*11
            assert not any(r[:3]==['W','g3pilot','JOB'] for r in rows)
            for name in ('mined','stored'):validate_bmp(captures/f'industry-{name}.bmp')
            print('PASS actual SDL typed mining and storage with unchanged extractor cooldown, eight conserved raw units and no job acceleration')
            return
        profile=next(r for r in rows if r[:2]==['H','g3pilot']);assert profile[6]=='1393',profile
        jobs=[r for r in rows if r[:3]==['W','g3pilot','JOB']];assert len(jobs)==18 and all(r[6]=='claimed' for r in jobs)
        lasers=[r for r in rows if r[:2]==['J','g3pilot'] and r[3]=='pulse-laser'];assert len(lasers)==1 and 'hardpoint.1' in lasers[0],lasers
        assert not any(r[:3]==['W','g3pilot','BP'] for r in rows)
        for name in ('mined','stored','refined','components','laser-claimed','laser-fitted'):validate_bmp(captures/f'industry-{name}.bmp')
        print('PASS actual timed SDL/core TLS route: 8 mined raw, 8 refinery +9 component +720s laser jobs, purchased-copy exhaustion, claim, fitting, 107GSC cost and retained surplus')

if __name__=='__main__':main()
