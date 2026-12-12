#!/usr/bin/env python3
"""G4 TLS/SDL research/copy/manufacture/claim, synthetic TEST worlds only.

--accelerated explicitly uses four fresh GUI connections, shortening only the
active remaining milliseconds while the synthetic server is stopped between them.
Accepted duration/fee/level/provenance stay unchanged. That mode proves UI and
conservation, NEVER full-duration timing. Without this flag, only starting
currency/components are seeded and full normal-duration lower bounds apply.
Reserve the full normal route for the separately authorized physical TEST gate.
"""
import argparse
import contextlib
import hashlib
import json
import os
from pathlib import Path
import re
import socket
import subprocess
import tempfile
import time

from graphical_acceptance import free_port, stop_server, validate_bmp
from inventory_integration import Peer, seal
from tls_integration import certificate


CAPTURES = (
    'research-original-level-zero', 'research-active-level-one',
    'research-ready-level-one', 'research-level-one-claimed',
    'research-copy-ready', 'research-inherited-copy',
    'research-assembly-ready', 'research-laser-claimed',
    'research-laser-claimed-native',
)


def start_test_server(server, port, database, cert, key, roster):
    log = database.parent/'server.log'
    with log.open('ab') as output:
        process = subprocess.Popen([
            server, str(port), str(database), '--bind', '127.0.0.1',
            '--environment', 'test', '--test-economy', 'production-like',
            '--access-file', str(roster), '--cert', str(cert), '--key', str(key),
            '--max-clients', '4',
        ], stdout=output, stderr=subprocess.STDOUT)
    deadline = time.monotonic()+10
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise AssertionError('Disposable TEST server exited at startup: '+log.read_text())
        with socket.socket() as probe:
            if probe.connect_ex(('127.0.0.1', port)) == 0:
                return process
        time.sleep(.05)
    process.terminate()
    process.wait(timeout=10)
    raise AssertionError('Disposable TEST server did not listen within ten seconds')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--server', required=True)
    parser.add_argument('--client', required=True)
    parser.add_argument('--output')
    parser.add_argument('--accelerated', action='store_true', help='Explicit OFFLINE remaining-time fixtures; not normal-duration evidence')
    parser.add_argument('--world-directory', help='Retain a NEW disposable synthetic world, including failures; never an existing state directory')
    args = parser.parse_args()
    if args.world_directory:
        world = Path(args.world_directory).resolve()
        if world.exists():
            raise AssertionError('Refusing an existing world directory')
        world.mkdir(mode=0o700)
        manager = contextlib.nullcontext(str(world))
    else:
        manager = tempfile.TemporaryDirectory(prefix='helion-g4-timed-sdl-')
    with manager as directory:
        root = Path(directory)
        root.chmod(0o700)
        captures = Path(args.output).resolve() if args.output else root/'captures'
        captures.mkdir(parents=True, exist_ok=True)
        if (captures/'client.log').exists() or any(captures.glob('client-step-*.log')):
            raise AssertionError('Refusing to overwrite previous timed evidence; choose a new output directory')
        cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        cert.chmod(0o600)
        key.chmod(0o600)
        verifier = subprocess.run([args.server, '--hash-password'], input='Kepler-Accept-2026\n',
                                  capture_output=True, text=True, check=True).stdout.strip()
        roster = root/'access'
        roster.write_text('HELION_ACCESS_V1 test g4-research-graphical\ng4research INVITED_TESTER '+verifier+'\n')
        roster.chmod(0o600)
        database = root/'state.db'
        port = free_port()
        server = start_test_server(args.server, port, database, cert, key, roster)
        try:
            peer = Peer(port, cert)
            peer.request('CREATE g4research Kepler-Accept-2026 Research', 'OK CREATED')
            peer.close()
        finally:
            stop_server(server)

        # Initial disposable holdings only. This is not an acquisition/economic
        # affordability acceptance and does not alter research or job progress.
        rows = [line.split('\t') for line in database.read_text().splitlines()]
        assert ['V', 'INDUSTRY', '2'] in rows
        assert not any(row[:3] in (['W', 'g4research', 'JOB'], ['W', 'g4research', 'BP']) for row in rows)
        next(row for row in rows if row[:2] == ['H', 'g4research'])[6] = '50000'
        next(row for row in rows if row[:3] == ['W', 'g4research', 'META'])[12] = '1'
        index = next(index for index, row in enumerate(rows) if row[:3] == ['W', 'g4research', 'END'])
        rows.insert(index, ['W', 'g4research', 'STATION', 'KEPLER'] + ['0']*8 + ['2', '1', '2', '1', '1', '2'])
        database.write_text(seal(['\t'.join(row) for row in rows]))
        database.chmod(0o600)
        seeded_hash = hashlib.sha256(database.read_bytes()).hexdigest()

        started = time.monotonic()
        outputs = []
        offline_edits = []
        phase = 'research-fixture' if args.accelerated else 'research'
        for step in range(1, 5 if args.accelerated else 2):
            server = start_test_server(args.server, port, database, cert, key, roster)
            log_path = captures/(f'client-step-{step}.log' if args.accelerated else 'client.log')
            try:
                with log_path.open('w') as log:
                    command = [args.client, 'localhost', str(port), '--ca', str(cert),
                               '--renderer', 'core', '--acceptance-run', str(captures),
                               '--acceptance-phase', phase]
                    if args.accelerated:
                        command.extend(['--acceptance-seconds', str(step)])
                    client = subprocess.Popen(command,
                        env=dict(os.environ, HELION_ACCEPTANCE='1', SDL_VIDEODRIVER='x11'),
                        stdout=log, stderr=subprocess.STDOUT)
                    (root/'ROUTE_PROCESS.json').write_text(json.dumps({'status':'running','step':step,'client_pid':client.pid,'server_pid':server.pid,'port':port,'captures':str(captures),'normal_duration':not args.accelerated,'ACCELERATED':args.accelerated},indent=2)+'\n')
                    try:
                        returncode = client.wait(timeout=120 if args.accelerated else 1800)
                    finally:
                        if client.poll() is None:
                            client.terminate()
                            client.wait(timeout=10)
                output = log_path.read_text()
                assert 'Kepler-Accept-2026' not in output, 'Synthetic password leaked to client output'
                expected_pass = f'ACCEPTANCE PASS phase=research-fixture step={step} ACCELERATED' if args.accelerated else 'ACCEPTANCE PASS phase=research '
                assert returncode == 0 and expected_pass in output, (step, returncode, output)
                outputs.append(output)
            finally:
                stop_server(server)
            if args.accelerated and step < 4:
                assert server.poll() == 0, 'Only a stopped synthetic server permits fixture edits'
                data = [line.split('\t') for line in database.read_text().splitlines()]
                active = [row for row in data if row[:3] == ['W', 'g4research', 'JOB'] and row[6] == 'active']
                assert len(active) == 1
                job = active[0]
                expected_duration = (600000, 60000, 684000)[step-1]
                assert int(job[16]) == expected_duration and int(job[7]) > 1
                pinned = job[:7]+job[8:]
                offline_edits.append({'step':step,'job':job[3],'recipe':job[4],'old_remaining_ms':int(job[7]),'fixture_remaining_ms':1,'accepted_duration_ms':expected_duration,'all_other_job_fields_unchanged':True,'server_stopped':True})
                job[7] = '1'  # Explicitly labelled disposable OFFLINE acceleration ONLY.
                assert pinned == job[:7]+job[8:]
                database.write_text(seal(['\t'.join(row) for row in data]))
                database.chmod(0o600)
                (root/'OFFLINE_FIXTURE_EDITS.json').write_text(json.dumps(offline_edits,indent=2)+'\n')
        elapsed = time.monotonic()-started
        output = '\n'.join(outputs)
        if args.accelerated:
            (captures/'client.log').write_text(output)

        timing = []
        for recipe, duration in [('research-pulse-laser', 600000), ('copy-pulse-laser', 60000), ('pulse-laser', 684000)]:
            if args.accelerated:
                ready = re.findall(r'RESEARCH FIXTURE ACCELERATED ready='+recipe+r' duration-ms=(\d+)', output)
                assert ready == [str(duration)]
                timing.append({'recipe':recipe,'accepted_duration_ms':duration,'ACCELERATED':True,'normal_duration_demonstrated':False})
            else:
                starts = re.findall(r'RESEARCH TIMED start='+recipe+r' at=([\d.]+) duration-ms=(\d+)', output)
                ready = re.findall(r'RESEARCH TIMED ready='+recipe+r' elapsed=([\d.]+) duration-ms=(\d+)', output)
                assert len(starts) == len(ready) == 1, (recipe, starts, ready)
                assert int(starts[0][1]) == int(ready[0][1]) == duration
                assert float(ready[0][0]) >= duration/1000
                timing.append({'recipe': recipe, 'duration_ms': duration, 'observed_elapsed_seconds': float(ready[0][0])})
        if not args.accelerated:
            assert elapsed >= 1344 and sum(item['observed_elapsed_seconds'] for item in timing) >= 1344

        rows = [line.split('\t') for line in database.read_text().splitlines()]
        profile = next(row for row in rows if row[:2] == ['H', 'g4research'])
        assert profile[6] == '34660'
        originals = [row for row in rows if row[:3] == ['W', 'g4research', 'BP']]
        assert len(originals) == 1 and originals[0][4] == '1' and originals[0][8:10] == ['1', '1']
        original = originals[0][3]
        jobs = [row for row in rows if row[:3] == ['W', 'g4research', 'JOB']]
        assert len(jobs) == 3 and all(row[6:9] == ['claimed', '0', '1'] for row in jobs)
        research = next(row for row in jobs if row[4] == 'research-pulse-laser')
        copied = next(row for row in jobs if row[4] == 'copy-pulse-laser')
        assembly = next(row for row in jobs if row[4] == 'pulse-laser')
        assert research[11:17] == ['0', '0', '1', '1', '250', '600000']
        assert originals[0][12] == research[3] and originals[0][13:] == ['-', '-']
        assert copied[11] == assembly[11] == '1' and copied[16] == '60000' and assembly[16] == '684000'
        assert copied[17] == assembly[17] == original and copied[10] == assembly[9]
        assert assembly[18] == copied[3]
        equipment = [row for row in rows if row[:2] == ['J', 'g4research'] and row[3] == 'pulse-laser']
        assert len(equipment) == 1 and equipment[0][2] == assembly[10]
        station = next(row for row in rows if row[:4] == ['W', 'g4research', 'STATION', 'KEPLER'])
        assert station[4:] == ['0']*14
        assert next(row for row in rows if row[:3] == ['W', 'g4research', 'META'])[5] == '15340'
        for name in CAPTURES:
            validate_bmp(captures/(name+'.bmp'))
        evidence = {
            'status': 'PASS', 'evidence': 'genuine native SDL/core/TLS in a disposable synthetic TEST world',
            'server_environment': 'test', 'test_economy': 'production-like',
            'ACCELERATED':args.accelerated,
            'normal_duration_levels_demonstrated': [] if args.accelerated else [1], 'full_duration_levels_two_three': False,
            'initial_seed': {'credits': 50000, 'assembly_component_units': 9, 'offline_before_start_only': True, 'snapshot_sha256': seeded_hash},
            'progress_acceleration_or_post_start_edits': args.accelerated, 'offline_fixture_edits':offline_edits, 'timing': timing,
            'total_wall_seconds': elapsed, 'final_credits': 34660,
            'original_level': 1, 'claimed_jobs': 3, 'consumed_copy': copied[10], 'one_distinct_laser': equipment[0][2],
            'source_original': original, 'final_snapshot_sha256': hashlib.sha256(database.read_bytes()).hexdigest(),
            'captures': {name+'.bmp': hashlib.sha256((captures/(name+'.bmp')).read_bytes()).hexdigest() for name in CAPTURES},
        }
        (captures/'TIMING_AND_CONSERVATION.json').write_text(json.dumps(evidence, indent=2)+'\n')
        (root/'ROUTE_PROCESS.json').write_text(json.dumps({'status':'PASS','client_pid':client.pid,'server_pid':server.pid,'validation_processes_closed':True,'normal_duration':not args.accelerated,'ACCELERATED':args.accelerated},indent=2)+'\n')
        if args.accelerated:
            print('PASS ACCELERATED offline fixture native graphical research/copy/assembly/claim; accepted600000/60000/684000ms unchanged; final34660GSC, originalL1, one laser; NOT normal-duration evidence')
        else:
            print('PASS normal-duration native graphical level1 research600s -> inherited copy60s -> assembly684s -> claim; no job acceleration; final34660GSC, originalL1, one laser; levels2/3 not claimed at full duration')


if __name__ == '__main__':
    main()
