#!/usr/bin/env python3
"""Optional-art absence/corruption must preserve a working core renderer."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--client', required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-art-fallback-') as directory:
        root = Path(directory)
        client = root / 'bin' / 'helion_client'
        client.parent.mkdir()
        shutil.copy2(args.client, client)
        asset = client.parent / 'assets' / 'driftjack-v1.bmp'
        for mode in ('missing', 'corrupt', 'oversized'):
            if mode != 'missing':
                asset.parent.mkdir(exist_ok=True)
                asset.write_bytes(b'BM' + bytes(100 if mode == 'corrupt' else 100000))
            result = subprocess.run([str(client), '--renderer', 'core', '--render-check',
                str(root / (mode + '.bmp')), '--render-state', 'normal'],
                env=dict(os.environ, SDL_VIDEODRIVER='x11'), text=True,
                capture_output=True, timeout=15)
            assert result.returncode == 0, result.stdout + result.stderr
            for expected in ('SHIP ART status=fallback', 'draw-calls=4', 'ship-draw-calls=0',
                             'ship-bytes=0', 'textures=1', 'text-draw-calls=1'):
                assert expected in result.stdout, (mode, expected, result.stdout)
            assert (root / (mode + '.bmp')).stat().st_size > 1024
    print('missing, corrupt and oversized art: core geometry/font fallback passed')


if __name__ == '__main__':
    main()
