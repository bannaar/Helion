#!/usr/bin/env python3
"""G4 authoritative boundaries on disposable loopback TEST worlds.

This is ACCELERATED fixture evidence, not normal research/assembly timing.
Funding/materials/location are seeded only while the synthetic server is stopped.
Completion fixtures shorten only an active job's remaining milliseconds, leaving
its accepted fee, duration, research level, identities and provenance untouched.
The separate native graphical route supplies full-duration level-one evidence.
"""
import argparse
import concurrent.futures
import pathlib
import shlex
import socket
import subprocess
import tempfile
import time

from inventory_integration import Peer, fields, seal
from tls_integration import certificate, free_port, stop


PASSWORD = 'G4-Disposable-Research-Fixture-2026'
SOURCE = pathlib.Path(__file__).parent
INITIAL_CASH = 50000
INITIAL_STOCK = [8, 8, 8, 40, 40, 40, 40, 40, 8, 4, 8, 4, 4, 8]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--server', required=True)
    args = parser.parse_args()
    server = str(pathlib.Path(args.server).resolve())
    with tempfile.TemporaryDirectory(prefix='helion-g4-research-') as directory:
        root = pathlib.Path(directory)
        root.chmod(0o700)
        cert, key = certificate(root, 'server', 'DNS:localhost,IP:127.0.0.1')
        cert.chmod(0o600)
        verifier = subprocess.run([server, '--hash-password'], input=PASSWORD+'\n',
                                  capture_output=True, text=True, check=True).stdout.strip()
        access = root/'access'
        access.write_text('HELION_ACCESS_V1 test research-fixture\n'+''.join(
            name+' INVITED_TESTER '+verifier+'\n' for name in ('pilot', 'other', 'poor')))
        access.chmod(0o600)
        options = ['--environment', 'test', '--test-economy', 'production-like',
                   '--access-file', str(access), '--cert', str(cert), '--key', str(key)]
        database = root/'state.db'
        fault = root/'fail-save'
        library = root/'save-fault.so'
        subprocess.run(['c++', '-std=c++17', '-shared', '-fPIC',
                        str(SOURCE/'migration_fault.cpp'), '-o', str(library), '-ldl'],
                       capture_output=True, check=True, timeout=30)
        linked = subprocess.run(['ldd', server], capture_output=True, text=True, check=True).stdout
        asan = next((line.split('=>', 1)[1].strip().split()[0]
                     for line in linked.splitlines() if 'libasan.so' in line and '=>' in line), '')
        wrapper = root/'fixture-server'
        wrapper.write_text('#!/bin/sh\nexec env LD_PRELOAD='+shlex.quote(
            (asan+':' if asan else '')+str(library))+
            ' HELION_TEST_MIGRATION_DESTINATION='+shlex.quote(str(database))+
            ' HELION_TEST_MIGRATION_AFTER_BACKUP='+shlex.quote(str(fault))+
            ' '+shlex.quote(server)+' "$@"\n')
        wrapper.chmod(0o700)
        process = None
        port = None

        def start():
            nonlocal process, port
            port = free_port()
            log = root/'server.log'
            with log.open('ab') as output:
                process = subprocess.Popen([str(wrapper), str(port), str(database), *options],
                                           stdout=output, stderr=subprocess.STDOUT)
            for _ in range(150):
                assert process.poll() is None, 'Disposable G4 server exited at startup: '+log.read_text()
                try:
                    with socket.create_connection(('127.0.0.1', port), timeout=.05):
                        return
                except OSError:
                    time.sleep(.02)
            raise AssertionError('Disposable G4 server did not start')

        def halt(*peers):
            nonlocal process
            for peer in peers:
                peer.close()
            stop(process)
            process = None

        def rows():
            return [row.split('\t') for row in database.read_text().splitlines()]

        def write(data):
            assert process is None, 'Offline fixture editing requires a stopped server'
            database.write_text(seal(['\t'.join(row) for row in data]))
            database.chmod(0o600)

        def ledger():
            return [row for row in rows() if row[0] in ('H', 'I', 'J', 'Q', 'O', 'W')]

        def cash(owner='pilot'):
            return int(next(row[6] for row in rows() if row[:2] == ['H', owner]))

        def blueprint(identity, owner='pilot'):
            return next(row for row in rows() if row[:4] == ['W', owner, 'BP', identity])

        def job(identity):
            return next(row for row in rows() if row[:4] == ['W', 'pilot', 'JOB', identity])

        def sunk():
            return int(next(row[5] for row in rows() if row[:3] == ['W', 'pilot', 'META']))

        def connect(binary=False, owner='pilot', negotiate=True):
            peer = Peer(port, cert, binary)
            peer.request('LOGIN '+owner+' '+PASSWORD, 'OK LOGIN')
            if negotiate:
                peer.request('INDUSTRY CAPABILITY g4-time1', 'OK INDUSTRY CAPABILITY g4-time1')
            return peer

        def sequence(peer):
            return int(fields(next(row for row in peer.request('INVENTORY LIST 0')
                                   if row.startswith('INVENTORY META ')))['next'])

        def operation(peer, command, success=True, number=None, error=None):
            number = sequence(peer) if number is None else number
            answer = peer.request(f'INVENTORY {number} '+command)
            result = next((row for row in answer if row.startswith('OK INVENTORY ')), None)
            if success:
                assert result is not None, (command, answer)
            else:
                assert result is None and any(row.startswith('ERR ') for row in answer), (command, answer)
                if error:
                    assert any(error in row for row in answer), (command, error, answer)
            return number, result if success else answer

        def identity(answer, kind='job'):
            return fields(answer)[kind]

        def industry_view(peer):
            result = []
            offset = '0'
            while True:
                page = peer.request('INDUSTRY LIST '+offset, 'INDUSTRY END')
                result.extend(page)
                meta = fields(next(row for row in page if row.startswith('INDUSTRY META ')))
                offset = meta['next-page']
                if offset == 'end':
                    return result

        def accelerate(peer, identity, negotiate=True):
            halt(peer)
            data = rows()
            current = next(row for row in data if row[:4] == ['W', 'pilot', 'JOB', identity])
            assert current[6] == 'active' and int(current[7]) > 0
            accepted = current[11:]
            current[7] = '1'
            write(data)
            assert job(identity)[11:] == accepted
            start()
            peer = connect(negotiate=negotiate)
            time.sleep(.04)
            return peer

        def copied(peer, original):
            _, answer = operation(peer, 'START copy-pulse-laser '+original)
            copying = identity(answer)
            accepted = job(copying)
            assert accepted[11] == '1' and accepted[15:18] == ['50', '60000', original]
            peer = accelerate(peer, copying)
            operation(peer, 'CLAIM '+copying)
            created = job(copying)[10]
            child = blueprint(created)
            assert child[4:7] == ['0', '1', '1'] and child[7] == original
            assert child[8:12] == ['1', '1', original, copying]
            return peer, created

        start()
        try:
            for name in ('pilot', 'other', 'poor'):
                peer = Peer(port, cert)
                peer.request('CREATE '+name+' '+PASSWORD+' '+name.title(), 'OK CREATED')
                peer.close()
            halt()
            seeded = rows()
            assert ['V', 'INDUSTRY', '2'] in seeded
            for row in seeded:
                if row[:2] == ['H', 'pilot']:
                    row[6] = str(INITIAL_CASH)
                if row[:2] == ['H', 'poor']:
                    row[6] = '15000'
                if row[:3] == ['W', 'pilot', 'META']:
                    row[12] = '1'
            end = next(n for n, row in enumerate(seeded) if row[:3] == ['W', 'pilot', 'END'])
            seeded.insert(end, ['W', 'pilot', 'STATION', 'KEPLER']+list(map(str, INITIAL_STOCK)))
            write(seeded)
            start()

            # Old peers retain G3 level-zero operations but cannot opt into G4
            # merely by sending a newly recognized inventory action.
            peer = connect(negotiate=False)
            _, answer = operation(peer, 'BLUEPRINT ORIGINAL')
            original = identity(answer, 'blueprint')
            _, answer = operation(peer, 'BLUEPRINT COPY')
            vendor = identity(answer, 'blueprint')
            # Retain real level-zero legacy intents before the original changes.
            # Their durable results must remain replayable even when today's
            # blueprint/capability state would reject a fresh identical command.
            legacy_intents = []
            command = 'START copy-pulse-laser '+original
            number, answer = operation(peer, command)
            legacy_copy_job = identity(answer)
            legacy_intents.append((number, command, answer))
            peer = accelerate(peer, legacy_copy_job, negotiate=False)
            command = 'CLAIM '+legacy_copy_job
            number, answer = operation(peer, command)
            legacy_intents.append((number, command, answer))
            legacy_child = job(legacy_copy_job)[10]
            assert blueprint(legacy_child)[8] == '0'
            command = 'START pulse-laser '+original
            number, answer = operation(peer, command)
            legacy_manufacturing = identity(answer)
            legacy_intents.append((number, command, answer))
            assert job(legacy_manufacturing)[15:17] == ['40', '720000']
            command = 'CANCEL '+legacy_manufacturing
            number, answer = operation(peer, command)
            legacy_intents.append((number, command, answer))
            assert all('capability=' not in result for _, _, result in legacy_intents)
            before = ledger()
            operation(peer, 'RESEARCH '+original+' 0 1', False, error='research-capability-required')
            assert ledger() == before
            number = sequence(peer)
            peer.request('INDUSTRY CAPABILITY g4-time1', 'OK INDUSTRY CAPABILITY g4-time1')
            assert sequence(peer) == number, 'Capability negotiation must not consume an inventory sequence'
            assert blueprint(original)[8:11] == ['0', '1', original]
            assert blueprint(vendor)[8:11] == ['0', '1', '-']

            poor = connect(True, 'poor')
            _, answer = operation(poor, 'BLUEPRINT ORIGINAL')
            poor_original = identity(answer, 'blueprint')
            assert cash('poor') == 0
            before = ledger()
            operation(poor, 'RESEARCH '+poor_original+' 0 1', False, error='insufficient-credits')
            operation(poor, 'RESEARCH '+original+' 0 1', False)
            operation(peer, 'RESEARCH '+poor_original+' 0 1', False)
            assert ledger() == before
            poor.close()
            for suffix in ('0 2', '1 2', '0 0', '0 4', '-1 1', '18446744073709551616 1'):
                before = ledger()
                operation(peer, 'RESEARCH '+original+' '+suffix, False)
                assert ledger() == before
            operation(peer, 'RESEARCH '+vendor+' 0 1', False)

            # The original is Kepler-held: even its owner cannot research from
            # another facility. This is an offline location fixture, no movement.
            halt(peer)
            moved = rows()
            for row in moved:
                if row[:2] == ['S', 'pilot']:
                    row[5:10] = ['650', '0', '0', '0', '0']
                    row[10], row[14] = '1', '1'
            write(moved)
            start()
            peer = connect()
            before = ledger()
            operation(peer, 'RESEARCH '+original+' 0 1', False, error='kepler-facility-required')
            assert ledger() == before
            halt(peer)
            moved = rows()
            for row in moved:
                if row[:2] == ['S', 'pilot']:
                    row[5:10] = ['0', '0', '0', '0', '0']
                    row[10], row[14] = '1', '0'
            write(moved)
            start()
            peer = connect()

            # Shared lane: queued cancellation refunds only reserved money;
            # active cancellation consumes the fee exactly once and upgrades none.
            _, answer = operation(peer, 'START refine-alloy')
            blocker = identity(answer)
            baseline_sunk = sunk()
            _, answer = operation(peer, 'RESEARCH '+original+' 0 1')
            queued = identity(answer)
            assert job(queued)[6:9] == ['queued', '600000', '0']
            assert sunk() == baseline_sunk
            operation(peer, 'START refine-conductive', False, error='queue-full')
            held = cash()
            operation(peer, 'CANCEL '+queued)
            assert cash() == held+250 and blueprint(original)[8] == '0'
            operation(peer, 'CANCEL '+queued, False)
            operation(peer, 'CANCEL '+blocker)
            before = ledger()
            number = sequence(peer)
            fault.touch()
            operation(peer, 'RESEARCH '+original+' 0 1', False, number=number)
            assert ledger() == before, 'Failed acceptance must preserve fee/ID/lock/receipt/progress'
            fault.unlink()
            _, answer = operation(peer, 'RESEARCH '+original+' 0 1', number=number)
            cancelled = identity(answer)
            charged = cash(), sunk()
            _, replay = operation(peer, 'RESEARCH '+original+' 0 1', number=number)
            assert replay == answer and (cash(), sunk()) == charged
            operation(peer, 'RESEARCH '+original+' 0 2', False, number=number,
                      error='operation-id-reused')
            operation(peer, 'START copy-pulse-laser '+original, False, error='blueprint-locked')
            operation(peer, 'START pulse-laser '+original, False, error='blueprint-locked')
            operation(peer, 'RESEARCH '+original+' 0 1', False, error='blueprint-locked')
            operation(peer, 'CANCEL '+cancelled)
            assert (cash(), sunk()) == charged and blueprint(original)[8] == '0'
            assert blueprint(original)[12:15] == ['-', '-', '-']

            _, answer = operation(peer, 'RESEARCH '+original+' 0 1')
            first = identity(answer)
            assert job(first)[11:18] == ['0', '0', '1', '1', '250', '600000', original]
            halt(peer)
            committed = job(first)[7]
            time.sleep(.2)  # Real downtime must add no research progress.
            start()
            peer = connect()
            assert job(first)[7] == committed
            peer = accelerate(peer, first)
            # Ordinary transactional work settles the shortened fixture to READY.
            operation(peer, 'BLUEPRINT COPY')
            assert job(first)[6] == 'ready' and blueprint(original)[8] == '0'
            operation(peer, 'CANCEL '+first, False, error='job-not-cancellable')
            operation(peer, 'START copy-pulse-laser '+original, False, error='blueprint-locked')
            visible = industry_view(peer)
            original_view = fields(next(row for row in visible if row.startswith('INDUSTRY BLUEPRINT ') and fields(row)['id'] == original))
            assert original_view['level'] == '0' and original_view['locked'] == '1'
            old_peer = connect(True, negotiate=False)
            before = ledger()
            operation(old_peer, 'CLAIM '+first, False, error='research-capability-required')
            operation(old_peer, 'CANCEL '+first, False, error='research-capability-required')
            assert ledger() == before
            old_peer.close()

            # A failed save cannot upgrade. Two authenticated transports retry
            # the same durable claim intent, which applies its level/event once.
            claimers = [connect(False), connect(True)]
            number = sequence(peer)
            before = ledger()
            fault.touch()
            operation(peer, 'CLAIM '+first, False, number=number)
            assert ledger() == before and blueprint(original)[8] == '0'
            fault.unlink()
            peer.close()
            def claim(connection):
                try:
                    return connection.request(f'INVENTORY {number} CLAIM '+first)
                finally:
                    connection.close()
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
                answers = list(pool.map(claim, claimers))
            receipts = [next(row for row in answer if row.startswith('OK INVENTORY ')) for answer in answers]
            assert receipts[0] == receipts[1]
            assert blueprint(original)[8] == '1' and blueprint(original)[12:15] == [first, '-', '-']
            peer = connect()
            operation(peer, 'CLAIM '+first, False)
            halt(peer)
            start()
            peer = connect(True)
            assert receipts[0] in peer.request(f'INVENTORY {number} CLAIM '+first)
            assert blueprint(original)[8] == '1' and blueprint(original)[12:15] == [first, '-', '-']
            old_peer = connect(negotiate=False)
            before = ledger()
            for old_number, command, expected_receipt in legacy_intents:
                _, replay = operation(old_peer, command, number=old_number)
                assert replay == expected_receipt, 'Legacy receipt changed after original research'
            assert ledger() == before
            old_peer.close()

            # Old-copy level0 stays immutable. Copies inherit the parent's level
            # at acceptance, while copy fee/time/runs stay50GSC/60s/one run.
            peer, kept_copy = copied(peer, original)
            peer, assembly_copy = copied(peer, original)
            assert blueprint(vendor)[8] == '0'
            operation(peer, 'RESEARCH '+kept_copy+' 1 2', False)
            operation(peer, 'START copy-pulse-laser '+kept_copy, False)
            old_peer = connect(True, negotiate=False)
            before = ledger()
            operation(old_peer, 'START copy-pulse-laser '+original, False, error='research-capability-required')
            operation(old_peer, 'START pulse-laser '+kept_copy, False, error='research-capability-required')
            assert ledger() == before
            old_peer.close()

            # Parent research can finish before an already accepted child-copy
            # manufacture starts. The queued assembly keeps its684s snapshot.
            _, answer = operation(peer, 'RESEARCH '+original+' 1 2')
            second = identity(answer)
            assert job(second)[12:17] == ['1', '2', '1', '500', '1200000']
            _, answer = operation(peer, 'START pulse-laser '+assembly_copy)
            manufacturing = identity(answer)
            accepted = job(manufacturing)[11:]
            assert job(manufacturing)[6:9] == ['queued', '684000', '0']
            assert job(manufacturing)[11] == '1' and job(manufacturing)[15:18] == ['40', '684000', original]
            peer = accelerate(peer, second)
            operation(peer, 'CLAIM '+second)
            assert blueprint(original)[8] == '2'
            assert blueprint(kept_copy)[8] == '1' and blueprint(vendor)[8] == '0'
            assert job(manufacturing)[11:] == accepted and job(manufacturing)[6] == 'active'
            peer = accelerate(peer, manufacturing)
            operation(peer, 'CLAIM '+manufacturing)
            output = job(manufacturing)[10]
            assert len([row for row in rows() if row[:3] == ['J', 'pilot', output]]) == 1
            assert len([row for row in rows() if row[:2] == ['J', 'pilot'] and row[3] == 'pulse-laser']) == 1
            operation(peer, 'CLAIM '+manufacturing, False)

            _, answer = operation(peer, 'RESEARCH '+original+' 2 3')
            third = identity(answer)
            assert job(third)[12:17] == ['2', '3', '1', '1000', '2400000']
            peer = accelerate(peer, third)
            # Competing fresh sequence numbers cannot apply the upgrade twice,
            # regardless of whether the future sequence arrives before its turn.
            number = sequence(peer)
            competing = [(connect(False), number), (connect(True), number+1)]
            peer.close()
            def fresh_claim(request):
                connection, operation_number = request
                try:
                    return connection.request(f'INVENTORY {operation_number} CLAIM '+third)
                finally:
                    connection.close()
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
                answers = list(pool.map(fresh_claim, competing))
            assert sum(any(row.startswith('OK INVENTORY ') for row in answer) for answer in answers) == 1
            assert sum(any(row.startswith('ERR ') for row in answer) for answer in answers) == 1
            peer = connect()
            assert blueprint(original)[8] == '3' and blueprint(original)[12:15] == [first, second, third]
            assert blueprint(kept_copy)[8] == '1' and blueprint(vendor)[8] == '0'
            assert job(manufacturing)[11:] == accepted
            operation(peer, 'RESEARCH '+original+' 3 4', False)
            operation(peer, 'RESEARCH '+original+' 2 3', False)
            _, answer = operation(peer, 'START copy-pulse-laser '+original)
            cancelled_copy = identity(answer)
            assert job(cancelled_copy)[11] == '3' and job(cancelled_copy)[15:17] == ['50', '60000']
            operation(peer, 'CANCEL '+cancelled_copy)

            # Independent conservation expectations: research250 forfeited +
            # 250/500/1000 applied,3G4copy fees +1legacy copy,2vendor copies,
            # 1claimed assembly +1forfeited legacy assembly, and1cancelled-active
            # refinery batch. No material or progression reward.
            assert cash() == INITIAL_CASH-15000-2000-200-100-80-1
            assert sunk() == 15000+2000+200+100+80+1
            stored = next(row for row in rows() if row[:4] == ['W', 'pilot', 'STATION', 'KEPLER'])
            expected = INITIAL_STOCK.copy()
            expected[0] -= 1
            for index, count in ((8, 2), (9, 1), (10, 2), (11, 1), (12, 1), (13, 2)):
                expected[index] -= count*2
            assert list(map(int, stored[4:])) == expected
            assert next(row[7:9] for row in rows() if row[:2] == ['H', 'pilot']) == ['0', '0']
            halt(peer)
            committed = database.read_bytes()
            start()
            peer = connect()
            assert blueprint(original)[8] == '3' and blueprint(kept_copy)[8] == '1'
            assert job(manufacturing)[11:] == accepted
            halt(peer)
            assert database.read_bytes() == committed

            # Malformed persistent G4 facts are rejected before writes. These
            # copies are never started and cannot affect the valid fixture.
            baseline = rows()
            for kind in ('level', 'source', 'duration'):
                bad = [row.copy() for row in baseline]
                if kind in ('level', 'source'):
                    row = next(row for row in bad if row[:4] == ['W', 'pilot', 'BP', original])
                    row[8 if kind == 'level' else 10] = '4' if kind == 'level' else poor_original
                else:
                    row = next(row for row in bad if row[:4] == ['W', 'pilot', 'JOB', manufacturing])
                    row[16] = '1'
                path = root/('bad-'+kind+'.db')
                path.write_text(seal(['\t'.join(row) for row in bad]))
                path.chmod(0o600)
                untouched = path.read_bytes()
                result = subprocess.run([server, str(free_port()), str(path), *options, '--validate-state'],
                                        capture_output=True, text=True, timeout=15)
                assert result.returncode != 0 and path.read_bytes() == untouched
            assert database.read_bytes() == committed

            # The128-receipt window outlives the32-job terminal history. Prune
            # both old level-zero jobs without expiring their original receipts;
            # replay must still precede present-day G4 capability/lock checks.
            start()
            peer = connect()
            before_cash, before_sunk = cash(), sunk()
            for _ in range(33):
                _, answer = operation(peer, 'START copy-pulse-laser '+original)
                operation(peer, 'CANCEL '+identity(answer))
            assert cash() == before_cash-33*50 and sunk() == before_sunk+33*50
            retained = [row for row in rows() if row[:3] == ['W', 'pilot', 'JOB']]
            assert len(retained) == 32
            assert legacy_copy_job not in {row[3] for row in retained}
            assert legacy_manufacturing not in {row[3] for row in retained}
            assert all(sequence(peer)-old_number <= 128 for old_number, _, _ in legacy_intents)
            old_peer = connect(True, negotiate=False)
            before = ledger()
            for old_number, command, expected_receipt in legacy_intents:
                _, replay = operation(old_peer, command, number=old_number)
                assert replay == expected_receipt, 'Legacy receipt changed after terminal-history pruning'
            assert ledger() == before
            halt(peer, old_peer)
            start()
            old_peer = connect(negotiate=False)
            before = ledger()
            for old_number, command, expected_receipt in legacy_intents:
                _, replay = operation(old_peer, command, number=old_number)
                assert replay == expected_receipt, 'Pruned-job legacy replay changed after restart'
            assert ledger() == before
            assert blueprint(original)[8] == '3' and blueprint(legacy_child)[8] == '0'
            halt(old_peer)
            print('PASS ACCELERATED synthetic G4 levels1/2/3, capability/ownership/location/copy rejection, '
                  'queue/locks/cancellation, concurrent cross-transport claims/replay, save rollback, '
                  'restart/downtime, immutable old/inherited copies and accepted manufacturing snapshots; '
                  'exact currency/material/run/output/progression conservation, malformed-state rejection, '
                  'and byte-exact unacknowledged legacy receipt replay after research/history pruning/restart')
        finally:
            if process is not None and process.poll() is None:
                stop(process)


if __name__ == '__main__':
    main()
