#!/usr/bin/env python3
"""Offline GL regressions; these are fixtures, never gameplay evidence."""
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
    source = Path(args.client).resolve()
    names = ('kepler', 'asteroid-a', 'asteroid-b', 'asteroid-c')
    with tempfile.TemporaryDirectory(prefix='helion-scene-render-') as directory:
        root = Path(directory)
        client = root / 'helion_client'
        shutil.copy2(source, client)
        assets = root / 'assets'
        shutil.copytree(source.parent / 'assets', assets)

        def render(name, state='normal'):
            output = root / (name + '.bmp')
            result = subprocess.run([str(client), '--renderer', 'core', '--render-check', str(output),
                                     '--render-state', state, '--render-size', '960', '600'],
                                    env=dict(os.environ, SDL_VIDEODRIVER='x11'),
                                    text=True, capture_output=True, timeout=15)
            assert result.returncode == 0, result.stdout + result.stderr
            assert 'OpenGL error' not in result.stdout + result.stderr
            return result.stdout, output.read_bytes()

        valid, plain = render('valid')
        assert 'scene-bytes=458752' in valid and 'textures=6' in valid, valid
        assert 'scene-draw-calls=8' in valid, valid
        assert render('deterministic')[1] == plain, 'static starfield and textures must repeat exactly'
        grid, grid_pixels = render('grid', 'grid')
        assert 'draw-calls=14' in grid and grid_pixels != plain, 'grid toggle must change only local presentation'
        for name in names:
            asset = assets / (name + '-v1.bmp')
            original = asset.read_bytes()
            for mode in ('missing', 'corrupt', 'oversized'):
                if mode == 'missing':
                    asset.unlink()
                else:
                    asset.write_bytes(b'BM' + bytes(100 if mode == 'corrupt' else 300000))
                text, pixels = render(name + '-' + mode)
                assert 'SCENE ART name=' + name + ' status=fallback' in text, text
                expected_bytes = 196608 if name == 'kepler' else 393216
                expected_draws = 7 if name == 'kepler' else 5 if name == 'asteroid-a' else 6
                assert 'scene-bytes=' + str(expected_bytes) in text, text
                assert 'scene-draw-calls=' + str(expected_draws) in text, text
                assert 'textures=5' in text and pixels != plain, text
                asset.write_bytes(original)
        assert render('restored')[1] == plain, 'fallback tests must not contaminate restored art'
    print('PASS deterministic stars/grid and12 individual missing/corrupt/oversized scene asset fallbacks')


if __name__ == '__main__':
    main()
