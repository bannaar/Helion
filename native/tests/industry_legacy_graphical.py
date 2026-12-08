#!/usr/bin/env python3
"""Actual legacy SDL console against seeded disposable TLS holdings.
This is a renderer/protocol/cancellation check, not the timed production route.
"""
import argparse
import os
import pathlib
import subprocess
import tempfile
from graphical_acceptance import validate_bmp
from inventory_integration import Peer,seal
from tls_integration import certificate,start_server,stop


def main():
    ap=argparse.ArgumentParser();ap.add_argument('--server',required=True);ap.add_argument('--client',required=True);ap.add_argument('--output');args=ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-g3-legacy-sdl-') as d:
        root=pathlib.Path(d);cert,key=certificate(root,'server','DNS:localhost,IP:127.0.0.1');db=root/'state.db';captures=pathlib.Path(args.output) if args.output else root/'captures';captures.mkdir(exist_ok=True,parents=True)
        process,port=start_server(args.server,root,cert,key,db.name)
        try:
            p=Peer(port,cert);p.request('CREATE g3legacy Kepler-Accept-2026 Legacy','OK CREATED');p.close()
        finally:stop(process)
        rows=[r.split('\t') for r in db.read_text().splitlines()]
        for r in rows:
            if r[:3]==['W','g3legacy','META']:r[12]='1'
        index=next(i for i,r in enumerate(rows) if r[:3]==['W','g3legacy','END']);rows.insert(index,['W','g3legacy','STATION','KEPLER']+['1']+['0']*13)
        db.write_text(seal(['\t'.join(r) for r in rows]));db.chmod(0o600)
        process,port=start_server(args.server,root,cert,key,db.name)
        try:
            result=subprocess.run([args.client,'localhost',str(port),'--ca',str(cert),'--renderer','legacy','--legacy-protocol','--acceptance-run',str(captures),'--acceptance-phase','industry-legacy'],env=dict(os.environ,HELION_ACCEPTANCE='1',SDL_VIDEODRIVER='x11'),capture_output=True,text=True,timeout=90)
            assert 'Kepler-Accept-2026' not in result.stdout+result.stderr
            (captures/'client.log').write_text(result.stdout+result.stderr)
            assert result.returncode==0 and 'ACCEPTANCE PASS phase=industry-legacy' in result.stdout,(result.stdout,result.stderr)
            assert 'selected=legacy' in result.stdout and 'compatibility' in result.stdout,result.stdout
            validate_bmp(captures/'industry-legacy-console.bmp')
        finally:stop(process)
        print('PASS actual legacy SDL console/text TLS job start/cancel and blueprint ownership; offline input fixture, not accelerated timed-route evidence')

if __name__=='__main__':main()
