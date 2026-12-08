#!/usr/bin/env python3
"""Actual SDL original/copy controls with OFFLINE accelerated job fixtures.
Separate from the unaccelerated mining-to-laser acceptance route.
"""
import argparse
import os
import pathlib
import subprocess
import tempfile
import time
from graphical_acceptance import start_server,stop_server,free_port,validate_bmp
from inventory_integration import Peer,seal
from tls_integration import certificate


def main():
    ap=argparse.ArgumentParser();ap.add_argument('--server',required=True);ap.add_argument('--client',required=True);ap.add_argument('--output');args=ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g3-original-sdl-') as d:
        root=pathlib.Path(d);cert,key=certificate(root,'server','DNS:localhost,IP:127.0.0.1');db=root/'state.db';port=free_port()
        captures=pathlib.Path(args.output) if args.output else root/'captures';captures.mkdir(exist_ok=True,parents=True)
        server=start_server(args.server,port,db,cert,key)
        try:
            p=Peer(port,cert);p.request('CREATE g3original Kepler-Accept-2026 Original','OK CREATED');p.close()
        finally:stop_server(server)
        def rows():return [r.split('\t') for r in db.read_text().splitlines()]
        def write(data):db.write_text(seal(['\t'.join(r) for r in data]));db.chmod(0o600)
        data=rows()
        for r in data:
            if r[:2]==['H','g3original']:r[6]='50000'
            if r[:3]==['W','g3original','META']:r[12]='1'
        index=next(i for i,r in enumerate(data) if r[:3]==['W','g3original','END'])
        data.insert(index,['W','g3original','STATION','KEPLER']+['0']*8+['4','2','4','2','2','4']);write(data)
        for step in range(1,5):
            server=start_server(args.server,port,db,cert,key)
            try:
                result=subprocess.run([args.client,'localhost',str(port),'--ca',str(cert),'--renderer','core','--acceptance-run',str(captures),'--acceptance-phase','industry-original','--acceptance-seconds',str(step)],env=dict(os.environ,HELION_ACCEPTANCE='1',SDL_VIDEODRIVER='x11'),capture_output=True,text=True,timeout=100)
                assert 'Kepler-Accept-2026' not in result.stdout+result.stderr
                (captures/f'client-step-{step}.log').write_text(result.stdout+result.stderr)
                assert result.returncode==0 and f'ACCEPTANCE PASS phase=industry-original step={step}' in result.stdout,(step,result.stdout,result.stderr)
            finally:stop_server(server)
            if step<4:
                data=rows();active=[r for r in data if r[:3]==['W','g3original','JOB'] and r[6]=='active'];assert len(active)==1
                active[0][7]='1';write(data) # explicit disposable offline acceleration only
        data=rows();bp=[r for r in data if r[:3]==['W','g3original','BP']];assert len(bp)==1 and bp[0][4]=='1'
        jobs=[r for r in data if r[:3]==['W','g3original','JOB']];assert len(jobs)==3 and all(r[6]=='claimed' for r in jobs)
        lasers=[r for r in data if r[:2]==['J','g3original'] and r[3]=='pulse-laser'];assert len(lasers)==2 and len({r[2] for r in lasers})==2
        assert next(r for r in data if r[:2]==['H','g3original'])[6]=='34870'
        for name in ('industry-original-and-copy','industry-original-copy-fitted'):validate_bmp(captures/(name+'.bmp'))
        print('PASS actual SDL original purchase, copy production, original assembly, copy assembly/exhaustion, distinct claims, fitting and fresh connections; inputs/credits seeded and durations accelerated OFFLINE')

if __name__=='__main__':main()
