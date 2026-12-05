#!/usr/bin/env python3
"""Bounded persisted history, transactional eviction rollback, and oversized load rejection."""
import argparse
import pathlib
import json
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
from binary_tls_integration import peer
from companion_tls_integration import Session
from tls_integration import certificate, free_port, start_server, stop
from operations_integration import await_condition


def exercise(server, root, cert, key, binary):
    data = root / ('binary.db' if binary else 'legacy.db')
    process, port = start_server(server, root, cert, key, data.name)
    try:
        with peer(port, cert, binary) as connection:
            Session(connection, binary).command('CREATE pilot synthetic-password Pilot', 'OK CREATED')
    finally:
        stop(process)
    # An existing compatible save may contain more historical chat. The loader
    # validates the full file but only retains the bounded newest history.
    rows = data.read_text().splitlines()[:-1]
    rows += ['M\tpilot\told-' + str(i) for i in range(300)]
    data.write_text('\n'.join(rows) + '\nZ\tGALAXY_END\t200\t1\t' + str(len(rows)) + '\n')
    process, port = start_server(server, root, cert, key, data.name)
    try:
        with peer(port, cert, binary) as connection:
            session = Session(connection, binary)
            session.command('LOGIN pilot synthetic-password', 'OK LOGIN')
            session.command('STATE', 'STATE profiles=1 messages=256')
            saved = data.with_suffix('.preserved')
            data.rename(saved)
            data.mkdir()  # deterministic pre-rename save failure, disposable state only
            try:
                session.command('CHAT must-rollback', 'ERR persistence-failed')
            finally:
                data.rmdir()
                saved.rename(data)
            session.command('CHAT committed', 'CHAT user=pilot text=committed')
            session.command('STATE', 'STATE profiles=1 messages=256')
    finally:
        stop(process)
    messages = [row for row in data.read_text().splitlines() if row.startswith('M\t')]
    assert len(messages) == 256 and messages[0] == 'M\tpilot\told-45'
    assert messages[-1] == 'M\tpilot\tcommitted'
    assert not any('must-rollback' in row for row in messages)
    process, port = start_server(server, root, cert, key, data.name)
    try:
        def idle():
            return json.loads(pathlib.Path(str(data) + '.status.json').read_text())['connections'] == 0
        await_condition(idle)
        initial_fds = len(list(pathlib.Path(f'/proc/{process.pid}/fd').iterdir()))
        with peer(port, cert, binary) as connection:
            Session(connection, binary).command('STATE', 'STATE profiles=1 messages=256')
        # Reuse listener slots and OS descriptors repeatedly, through both
        # transports, without restarting the process or sharing fixture state.
        for cycle in range(16):
            mode = bool(cycle % 2)
            with peer(port, cert, mode) as connection:
                session = Session(connection, mode)
                session.command('LOGIN pilot synthetic-password', 'OK LOGIN')
                session.command('PROFILE', 'PROFILE user=pilot')
                session.command('QUIT', 'OK BYE')
        await_condition(idle)
        assert len(list(pathlib.Path(f'/proc/{process.pid}/fd').iterdir())) <= initial_fds + 1
    finally:
        stop(process)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--server', required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='helion-chat-retention-') as directory:
        root = pathlib.Path(directory)
        cert, key = certificate(root, 'trusted', 'DNS:localhost,IP:127.0.0.1')
        for binary in (True, False):
            exercise(args.server, root, cert, key, binary)
        oversized = root / 'oversized.db'
        with oversized.open('wb') as output:
            output.truncate(64 * 1024 * 1024 + 1)
        oversized.chmod(0o600)
        result = subprocess.run([args.server, str(free_port()), str(oversized),
                                 '--environment', 'production', '--cert', str(cert), '--key', str(key),
                                 '--validate-state'], capture_output=True, timeout=8)
        assert result.returncode != 0 and b'persistence size limit exceeded' in result.stderr
        assert oversized.stat().st_size == 64 * 1024 * 1024 + 1
    print('binary/legacy retention, rollback, restart,32 session churn and oversized Production load passed')


if __name__ == '__main__':
    main()
