#!/usr/bin/env python3
"""Real SDL/TLS HUD acceptance on synthetic local TEST state only.

Default is a short CI smoke. Use --seconds 305 --performance for a sustained
native-resolution comparison; never point this harness at an existing server.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import signal
import socket
import struct
import subprocess
import tempfile
import time


def main():
    parser = argparse.ArgumentParser()
    for key in ('server', 'client', 'cert-helper'):
        parser.add_argument('--' + key, required=True)
    parser.add_argument('--output')
    parser.add_argument('--seconds', type=float, default=5)
    parser.add_argument('--performance', action='store_true')
    parser.add_argument('--phase', choices=('hud', 'art', 'scene'), default='hud')
    args = parser.parse_args()
    if args.phase == 'scene' and args.performance:
        parser.error('Scene functional route is separate from sustained HUD performance')
    if not 1 <= args.seconds <= 600:
        parser.error('HUD duration must be 1..600 seconds')
    os.umask(0o077)
    with tempfile.TemporaryDirectory(prefix='helion-hud-test-') as directory:
        root = Path(directory)
        captures = Path(args.output).resolve() if args.output else root / 'captures'
        captures.mkdir(parents=True, exist_ok=True, mode=0o700)
        subprocess.run([args.cert_helper, str(root / 'tls')], check=True,
                       capture_output=True, timeout=30)
        for name in ('server.crt', 'server.key'):
            (root / name).write_bytes((root / 'tls' / name).read_bytes())
            (root / name).chmod(0o600)
        password = 'Kepler-Accept-2026'  # Public fixture; never operational authentication.
        verifier = subprocess.run([args.server, '--hash-password'], input=password + '\n',
                                  text=True, capture_output=True, check=True).stdout.strip()
        roster = root / 'access'
        roster.write_text('HELION_ACCESS_V1 test hud-fixture\nhudpilot INVITED_TESTER ' + verifier + '\n')
        roster.chmod(0o600)
        with socket.socket() as sock:
            sock.bind(('127.0.0.1', 0))
            port = sock.getsockname()[1]
        with (root / 'server.log').open('w') as server_log:
            server = subprocess.Popen([args.server, str(port), str(root / 'world.db'),
                '--environment', 'test', '--test-economy', 'production-like',
                '--bind', '127.0.0.1', '--access-file', str(roster), '--max-clients', '4',
                '--cert', str(root / 'server.crt'), '--key', str(root / 'server.key')],
                stdout=server_log, stderr=subprocess.STDOUT)
            client = None
            try:
                deadline = time.monotonic() + 10
                while time.monotonic() < deadline:
                    if server.poll() is not None:
                        raise AssertionError('Disposable TEST server failed to start')
                    with socket.socket() as sock:
                        if sock.connect_ex(('127.0.0.1', port)) == 0:
                            break
                    time.sleep(.1)
                else:
                    raise AssertionError('Disposable TEST listen timeout')
                env = dict(os.environ, HELION_ACCEPTANCE='1', SDL_VIDEODRIVER='x11')
                env.pop('SSLKEYLOGFILE', None)
                if args.performance:
                    env.update(GALLIUM_HUD='frametime+fps', GALLIUM_HUD_PERIOD='0.001',
                               GALLIUM_HUD_VISIBLE='false', GALLIUM_HUD_DUMP_DIR=str(captures))
                command = [args.client, 'localhost', str(port), '--ca', str(root / 'server.crt'),
                           '--renderer', 'core', '--acceptance-run', str(captures),
                           '--acceptance-phase', args.phase, '--acceptance-seconds', str(args.seconds)]
                # The native driver flushes benchmark markers; no terminal credentials.
                frames = captures / 'frametime_(ms)'
                count = lambda: len(frames.read_text().splitlines()) if frames.exists() else 0
                markers = {}; samples = []
                with (captures / 'client.log').open('w') as log:
                    client = subprocess.Popen(command, env=env, stdout=log, stderr=subprocess.STDOUT)
                    deadline = time.monotonic() + args.seconds + (300 if args.phase == 'scene' else 180)
                    while client.poll() is None:
                        if time.monotonic() > deadline:
                            raise AssertionError('Bounded HUD acceptance deadline exceeded')
                        text = (captures / 'client.log').read_text()
                        now = time.monotonic()
                        for marker in ('START', 'END'):
                            if 'HUD BENCHMARK ' + marker in text and marker not in markers:
                                markers[marker] = {'monotonic': now, 'frame': count()}
                        status = Path(f'/proc/{client.pid}/status')
                        if status.exists():
                            data = status.read_text()
                            match = re.search(r'^VmRSS:\s+(\d+)\s+kB', data, re.M)
                            if match:
                                samples.append({'monotonic': now, 'rss_kib': int(match[1]),
                                                'frames_observed': count() if args.performance else 0})
                        time.sleep(.25)
                text = (captures / 'client.log').read_text()
                if password in text:
                    raise AssertionError('Public fixture credential unexpectedly appeared in output')
                if client.returncode != 0 or 'ACCEPTANCE PASS phase=' + args.phase not in text:
                    raise AssertionError('Native HUD route failed; inspect client.log')
                if args.phase == 'scene':
                    markers['END'] = {'monotonic': time.monotonic(), 'frame': count()}
                if 'END' not in markers:
                    markers['END'] = {'monotonic': time.monotonic(), 'frame': count()}
                expected = ('station-min', 'fitting-min', 'inventory-min', 'industry-min',
                            'station-native', 'fitting-native', 'inventory-native', 'industry-native',
                            'flight-native-normal', 'flight-native-target', 'flight-native-details',
                            'flight-min-normal', 'flight-min-details', 'flight-benchmark-start',
                            'flight-benchmark-end')
                if args.phase == 'art':
                    expected += ('art-damage-native', 'art-thrust-turn-native', 'art-thrust-min')
                if args.phase == 'scene':
                    expected = expected[:-2] + ('scene-grid-off-native', 'scene-grid-on-native',
                        'scene-grid-off-min', 'scene-grid-on-min', 'scene-dock-range-warning-native',
                        'scene-damage-native', 'scene-damage-min', 'scene-thrust-native',
                        'scene-asteroids-native', 'scene-collision-native', 'scene-asteroids-min',
                        'scene-thrust-min', 'scene-approach-min', 'scene-dock-marker-min',
                        'scene-dock-marker-native', 'scene-docked-native')
                    for marker in ('SCENE DOCK rejected-outside=1', 'SCENE COLLISION observed=1',
                                   'SCENE DOCK accepted-inside=1', 'SCENE DAMAGE natural=1'):
                        if marker not in text:
                            raise AssertionError('Scene behavior observation missing: ' + marker)
                capture_dimensions = {}
                for name in expected:
                    image = captures / (name + '.bmp')
                    if not image.exists() or image.stat().st_size < 1024:
                        raise AssertionError('Missing genuine capture: ' + name)
                    data = image.read_bytes()
                    dimensions = struct.unpack_from('<ii', data, 18)
                    capture_dimensions[name] = dimensions
                    if name.endswith('-min') and dimensions != (960, 600):
                        raise AssertionError('Wrong minimum capture dimensions: ' + name)
                    if args.phase == 'scene' and name.endswith('-native'):
                        match = re.search(r'SCENE VIEWPORT width=(\d+) height=(\d+)', text)
                        if not match or dimensions != tuple(map(int, match.groups())):
                            raise AssertionError('Wrong native capture dimensions: ' + name)
                elapsed = (0.0 if args.phase == 'scene' else
                           float(re.search(r'HUD BENCHMARK END elapsed=([\d.]+)', text)[1]))
                if args.phase != 'scene' and elapsed < args.seconds:
                    raise AssertionError('Incomplete productive benchmark duration')
                stats = {'status': 'PASS', 'duration_requested': args.seconds,
                         'phase': args.phase, 'performance_claim': args.phase == 'hud' and args.seconds >= 300,
                         'elapsed_native': elapsed, 'markers': markers, 'memory_samples': samples,
                         'client_sha256': hashlib.sha256(Path(args.client).read_bytes()).hexdigest(),
                         'renderer': next(line for line in text.splitlines() if line.startswith('GRAPHICS requested=')),
                         'scene_observations': [line for line in text.splitlines() if line.startswith('SCENE ')],
                         'flight_telemetry': [line for line in text.splitlines() if line.startswith('HUD FLIGHT ')],
                         'capture_dimensions': capture_dimensions, 'captures': list(expected), 'errors': [line for line in text.splitlines()
                             if 'ACCEPTANCE FAIL' in line or 'CORE RENDER ERROR' in line or 'OpenGL error' in line]}
                if args.performance:
                    values = [float(x) for x in frames.read_text().splitlines()]
                    stats['frame_ms'] = values[markers['START']['frame']:markers['END']['frame']]
                    if not stats['frame_ms']:
                        raise AssertionError('Driver frame telemetry unavailable; no performance claim')
                (captures / 'receipt.json').write_text(json.dumps(stats, indent=2))
                print('PASS genuine SDL/TLS HUD route; native flight seconds=' + str(elapsed))
            finally:
                for process in (client, server):
                    if process is not None and process.poll() is None:
                        process.send_signal(signal.SIGTERM)
                        try:
                            process.wait(timeout=10)
                        except subprocess.TimeoutExpired:
                            process.kill(); process.wait()


if __name__ == '__main__':
    main()
