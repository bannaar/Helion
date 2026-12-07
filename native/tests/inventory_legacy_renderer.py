#!/usr/bin/env python3
"""Real compatibility renderer, SDL console input and native G2 TLS state."""
import argparse
import os
import pathlib
import subprocess
import tempfile
from tls_integration import certificate, start_server, stop
from graphical_acceptance import validate_bmp

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--server', required=True)
    ap.add_argument('--client', required=True)
    ap.add_argument('--output')
    args = ap.parse_args()
    if not args.output and os.environ.get('HELION_G2_CAPTURE_ROOT'):
        args.output = str(pathlib.Path(os.environ['HELION_G2_CAPTURE_ROOT']) / 'legacy-renderer')
    with tempfile.TemporaryDirectory(prefix='helion-g2-legacy-renderer-') as directory:
        root = pathlib.Path(directory)
        cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        for legacy in (False, True):
            db = ('text' if legacy else 'binary') + '.db'
            captures = (pathlib.Path(args.output) if args.output else root) / (db + '-captures')
            process, port = start_server(args.server, root, cert, key, db)
            try:
                cmd = [args.client, 'localhost', str(port), '--ca', str(cert), '--renderer', 'legacy',
                       '--acceptance-run', str(captures), '--acceptance-phase', 'inventory-legacy']
                if legacy: cmd.append('--legacy-protocol')
                run = subprocess.run(cmd, env=dict(os.environ, HELION_ACCEPTANCE='1', SDL_VIDEODRIVER='x11'),
                                     capture_output=True, text=True, timeout=60)
                assert 'Kepler-Accept-2026' not in run.stdout + run.stderr, 'Fixture credential leaked'
                assert run.returncode == 0 and 'ACCEPTANCE PASS phase=inventory-legacy' in run.stdout, (run.stdout, run.stderr)
                expected = 'software' if os.environ.get('HELION_HEADLESS_SOFTWARE_GL') == '1' else 'hardware'
                assert '-compatibility' in run.stdout and 'selected=legacy' in run.stdout and f'renderer-class={expected}' in run.stdout
                for name in ('legacy-independent-fitting', 'legacy-equipment-cargo', 'legacy-station-storage'):
                    validate_bmp(captures / (name + '.bmp'))
            finally: stop(process)
            rows = (root / db).read_text().splitlines()
            profile = next(r.split('\t') for r in rows if r.startswith('H\t'))
            assert profile[6] == '830'
            ship = next(r.split('\t') for r in rows if r.startswith('S\t'))
            assert ship[12] == '1'
            assets = [r.split('\t') for r in rows if r.startswith('J\t')]
            assert len(assets) == 4 and len({a[2] for a in assets}) == 4
            assert next(a for a in assets if a[3] == 'pulse-laser')[4:7] == ['station', '-', 'KEPLER']
        print('PASS actual legacy renderer, SDL G2 console transactions, text/binary TLS, independent fitting/storage and persisted conservation')

if __name__ == '__main__': main()
