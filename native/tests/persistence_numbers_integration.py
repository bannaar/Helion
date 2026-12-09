#!/usr/bin/env python3
"""G3-HOTFIX-001: numeric save/load/restart/recovery on disposable TLS state."""
import argparse
import pathlib
import subprocess
import sys
import tempfile
import time

from inventory_integration import Peer, seal
from tls_integration import certificate, free_port, start_server, stop

PASSWORD = 'synthetic-numeric-fixture-password'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--server', required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-numeric-') as directory:
        root = pathlib.Path(directory)
        cert, key = certificate(root, 'identity', 'DNS:localhost,IP:127.0.0.1')
        cert.chmod(0o600)
        verifier = subprocess.run([args.server, '--hash-password'], input=PASSWORD + '\n',
                                  capture_output=True, text=True, check=True).stdout.strip()
        access = root / 'access'
        access.write_text('HELION_ACCESS_V1 test numeric-fixture\nadmin DEV_ADMIN ' + verifier +
                          '\npilot INVITED_TESTER ' + verifier + '\n')
        access.chmod(0o600)
        extra = ['--environment', 'test', '--test-economy', 'production-like',
                 '--access-file', str(access), '--bind', '127.0.0.1']
        db = root / 'numeric.db'
        process, port = start_server(args.server, root, cert, key, db.name, extra)
        try:
            peer = Peer(port, cert)
            peer.request('CREATE admin ' + PASSWORD + ' Admin', 'OK CREATED')
            peer.request('CREATE pilot ' + PASSWORD + ' Pilot', 'OK CREATED')
            peer.close()
        finally:
            stop(process)
        baseline = [line.split('\t') for line in db.read_text().splitlines()]
        # Fixture placement is local only; it avoids NPC/asteroid interactions
        # while testing ordinary unmodified native damping and persistence.
        for row in baseline:
            if row[:2] == ['H', 'pilot']:
                row[11:13] = ['-500', '-400']
                row[16] = '0'
            if row[:2] == ['S', 'pilot']:
                row[5:7] = ['-500', '-400']
                row[10] = '0'

        def write_fixture(changes):
            rows = [row.copy() for row in baseline]
            for kind, index, value in changes:
                next(row for row in rows if row[:2] == [kind, 'pilot'])[index] = value
            db.write_text(seal(['\t'.join(row) for row in rows]))
            db.chmod(0o600)

        def offline(flags, success=True, secret=''):
            before = db.read_bytes()
            result = subprocess.run([args.server, str(free_port()), str(db), *extra,
                                     '--cert', str(cert), '--key', str(key), *flags],
                                    input=secret + '\n', capture_output=True, text=True, timeout=15)
            assert (result.returncode == 0) == success, (flags, result.returncode,
                                                        result.stdout, result.stderr)
            if '--validate-state' in flags or not success:
                assert db.read_bytes() == before, 'validation/rejection changed the save'
            return result

        valid = ['2.9643938750474793e-323', '-2.9643938750474793e-323',
                 '4.9406564584124654e-324', '-4.9406564584124654e-324',
                 '0', '-0', '+0', '1e-300', '-0.125']
        invalid = ['bad', '1x', '1.5junk', '1e', '--1', '+-1', ' 1', '1 ',
                   'nan', 'NaN', 'inf', '-infinity', '1e309', '-1e309',
                   '1e-9999', '-1e-9999', '1e-324', '1,5', '0x1p-1074']
        # Exercise both readers independently; an invalid H value must not be
        # hidden by a subsequent authoritative S record.
        for kind, index in [('H', 13), ('S', 7)]:
            for value in valid:
                write_fixture([(kind, index, value)])
                offline(['--validate-state'])
            for value in invalid:
                write_fixture([(kind, index, value)])
                offline(['--validate-state'], success=False)
        write_fixture([('H', 13, '')])
        offline(['--validate-state'])  # Retain the legacy empty-field default.
        write_fixture([('S', 7, '')])
        offline(['--validate-state'], success=False)  # Required owned-ship value.

        def holdings():
            return sorted(line for line in db.read_text().splitlines()
                          if line.startswith(('H\t', 'S\t', 'I\t', 'J\t', 'Q\t', 'O\t', 'W\t', 'T\t')))

        exact = '2.9643938750474793e-323'
        write_fixture([('H', 13, exact), ('H', 14, '-' + exact),
                       ('S', 7, exact), ('S', 8, '-' + exact)])
        expected = holdings()
        for cycle in range(3):
            process, port = start_server(args.server, root, cert, key, db.name, extra)
            try:
                peer = Peer(port, cert, binary=cycle % 2 == 1)
                peer.request('LOGIN pilot ' + PASSWORD, 'OK LOGIN')
                peer.request('FLIGHT')
                peer.close()
            finally:
                stop(process)
            assert holdings() == expected, 'restart changed holdings or the exact failing velocities'
            offline(['--validate-state'])

        # Real server ticks turn a small NORMAL velocity into a nonzero
        # subnormal, checkpoint it, and then reload it across a native restart.
        write_fixture([('H', 13, '1e-307'), ('H', 14, '-1e-307'),
                       ('S', 7, '1e-307'), ('S', 8, '-1e-307')])
        process, port = start_server(args.server, root, cert, key, db.name, extra)
        try:
            peer = Peer(port, cert)
            peer.request('LOGIN pilot ' + PASSWORD, 'OK LOGIN')
            peer.request('INPUT 0 0 1')
            time.sleep(2)
            peer.close()
        finally:
            stop(process)
        ship = next(line.split('\t') for line in db.read_text().splitlines()
                    if line.startswith('S\tpilot\t'))
        assert all(0 < abs(float(ship[index])) < sys.float_info.min for index in (7, 8)), ship[7:9]
        before = holdings()
        process, port = start_server(args.server, root, cert, key, db.name, extra)
        stop(process)
        after = holdings()
        # Only ordinary velocity decay may advance in this deliberately flying fixture.
        def without_velocity(lines):
            result = []
            for line in lines:
                row = line.split('\t')
                if row[:2] == ['H', 'pilot']:
                    row[13:15] = ['velocity', 'velocity']
                if row[:2] == ['S', 'pilot']:
                    row[7:9] = ['velocity', 'velocity']
                result.append(row)
            return result
        assert without_velocity(before) == without_velocity(after), 'damping/restart changed other holdings'
        offline(['--validate-state'])

        # Native TEST recovery preserves the same numeric values and credentials.
        offline(['--operator', 'admin', '--test-recovery', 'TEST', 'SNAPSHOT', 'numeric'], secret=PASSWORD)
        expected = holdings()
        rows = [line.split('\t') for line in db.read_text().splitlines()]
        next(row for row in rows if row[:2] == ['H', 'pilot'])[6] = '1501'
        db.write_text(seal(['\t'.join(row) for row in rows]))
        recovery = ['--operator', 'admin', '--test-recovery', 'TEST', 'RESTORE', 'numeric']
        offline(recovery, secret=PASSWORD)
        assert holdings() == expected, 'native recovery changed numeric or economic holdings'
        offline(recovery, success=False, secret=PASSWORD)
        offline(['--validate-state'])
        print('Both numeric readers, strict rejection, exact restart cycles, native damping and TEST recovery passed')


if __name__ == '__main__':
    main()
