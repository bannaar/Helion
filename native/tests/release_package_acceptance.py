#!/usr/bin/env python3
"""Audit produced packages before extraction; rehearse installed TEST/Production upgrades."""
import argparse
import difflib
import hashlib
import io
import json
import os
from pathlib import Path, PurePosixPath
import re
import runpy
import subprocess
import tarfile
import tempfile
import sys
sys.dont_write_bytecode = True
from release_rehearsal import rehearse, run
from package_dependencies import elf_needed, validate_dependencies

SECRET_PATTERNS = (
    rb'-----BEGIN [A-Z ]*PRIVATE KEY-----',
    rb'\$scrypt\$\d+\$\d+\$\d+\$[0-9a-f]{32}\$[0-9a-f]{64}',
    rb'\$sha256\$[0-9a-f]{64}',
    rb'hc1\.[0-9a-f]{16}\.[0-9a-f]{64}',
)
PRIVATE_HOME_PATTERN = rb'/(?:home|Users)/[a-z][a-z0-9_.-]*(?:/|\b)|/root/'


def state_difference(before, after):
    def redacted(data):
        rows=[]
        for line in data.decode().splitlines():
            fields=line.split('\t')
            if fields[0] in ('H','P'):fields[2]='<credential>'
            if fields[0]=='T' and len(fields)==6:fields=['T','<companion-record>']
            rows.append('\t'.join(fields))
        return rows
    return ('record_multiset_equal='+str(sorted(before.splitlines())==sorted(after.splitlines()))+'\n'+
            '\n'.join(list(difflib.unified_diff(redacted(before),redacted(after)))[:50]))


def compatibility_records(payload):
    # M7 stores companion tokens in an unordered_map. Its iteration order is
    # not persistence identity; every byte of each token record still matters.
    tokens=[];ordered=[]
    for row in payload.splitlines():
        (tokens if row.startswith(b'T\t') and len(row.split(b'\t'))==6 else ordered).append(row)
    return ordered,sorted(tokens)


def unpack(package, destination, *, prior_fixture=False):
    content = (subprocess.run(['dpkg-deb','--fsys-tarfile',str(package)],check=True,capture_output=True).stdout
               if package.suffix=='.deb' else package.read_bytes())
    with tarfile.open(fileobj=io.BytesIO(content),mode='r:*') as archive:
        members=archive.getmembers()
        for member in members:
            path=PurePosixPath(member.name)
            assert not path.is_absolute() and '..' not in path.parts, member.name
            assert member.isdir() or member.isfile(), member.name
            assert not member.mode & 0o6022, member.name
            assert path.suffix not in ('.key','.pem','.crt','.db','.snapshot','.bundle'),member.name
            assert path.name not in ('.env','access','access.conf','commander.db'),member.name
            if member.isfile():
                assert member.size<=256*1024*1024
                body=archive.extractfile(member).read()
                assert not any(re.search(pattern,body) for pattern in SECRET_PATTERNS),member.name
                # Old trusted upgrade fixtures retain their historical docs;
                # every candidate is subject to the new distribution rule.
                historical_doc = (prior_fixture and path.parts[:3] == ('usr', 'share', 'doc')
                                  and path.suffix in ('.md', '.txt'))
                if not historical_doc:
                    assert not re.search(PRIVATE_HOME_PATTERN,body),member.name
        for member in members:
            target=destination/member.name
            if member.isdir():
                target.mkdir(parents=True,exist_ok=True);target.chmod(member.mode)
            else:
                target.parent.mkdir(parents=True,exist_ok=True)
                target.write_bytes(archive.extractfile(member).read());target.chmod(member.mode)
    return hashlib.sha256(package.read_bytes()).hexdigest()


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--artifact',action='append',required=True,type=Path)
    parser.add_argument('--previous-server-package',type=Path)
    parser.add_argument('--previous-server-deb',type=Path,
                        help='optional trusted prior DEB for an isolated real dpkg version upgrade/removal')
    parser.add_argument('--report',required=True,type=Path)
    parser.add_argument('--expected-revision', help='require this exact clean committed candidate in every artifact')
    args=parser.parse_args()
    checker=runpy.run_path(str(Path(__file__).resolve().parents[1]/'scripts/helion-release-check'))['inspect']
    report={'artifacts':[], 'previous_package':None}
    with tempfile.TemporaryDirectory(prefix='helion-m8-packages-') as name:
        root=Path(name);installed={};test_server=None
        for i,package in enumerate(args.artifact):
            dest=root/str(i);dest.mkdir()
            sha=unpack(package,dest);prefix=dest/'usr'
            manifests=list((prefix/'share/helion').glob('*/release-manifest.json'))
            assert len(manifests)==1
            manifest=json.loads(manifests[0].read_text());kind=manifest['package_kind']
            assert manifest['build_type'] == 'Release', 'distribution candidates require Release builds'
            if args.expected_revision:
                assert re.fullmatch(r'[0-9a-f]{40}', args.expected_revision)
                assert manifest['git_revision'] == args.expected_revision and manifest['dirty'] is False
                assert manifest['version'] == '0.2.5'
            assert checker(prefix,kind,manifest['release_channel'])==manifest
            for component in manifest['components']:
                # Runtime artifacts must also be independent of build-tree paths.
                body=(prefix/'bin'/('helion_'+component)).read_bytes()
                assert b'/tmp/helion-m9-' not in body
                dependencies=run(['ldd',str(prefix/'bin'/('helion_'+component))]).stdout.lower()
                assert 'not found' not in dependencies
                if component=='server':
                    assert not any(x in dependencies for x in ('libsdl','libgl','libx11'))
            if package.suffix=='.deb':
                package_name=run(['dpkg-deb','-f',str(package),'Package']).stdout.strip()
                assert package_name==('helion' if kind=='combined' else 'helion-'+kind)
                version=run(['dpkg-deb','-f',str(package),'Version']).stdout.strip()
                assert version==manifest['version']+('~test' if manifest['release_channel']=='TEST' else '')
                depends=run(['dpkg-deb','-f',str(package),'Depends']).stdout
                architecture=run(['dpkg-deb','-f',str(package),'Architecture']).stdout.strip()
                component='server' if kind=='server' else 'client'
                validate_dependencies(depends,kind,architecture,elf_needed(prefix/'bin'/('helion_'+component)))
                conflict=run(['dpkg-deb','-f',str(package),'Conflicts']).stdout
                assert ('helion-server' if kind=='combined' else 'helion') in conflict
            if kind=='combined':
                env=dict(os.environ,HELION_DATA_DIR=str(root/f'local-{i}'),HELION_PORT='0')
                from tls_integration import free_port
                env['HELION_PORT']=str(free_port())
                answer=run([str(prefix/'bin/helion-play'),'--check'],env=env)
                assert 'STATE profiles=0' in answer.stdout
            if kind=='server' and manifest['release_channel']=='TEST':test_server=prefix/'bin/helion_server'
            else:installed.setdefault(kind,prefix)
            report['artifacts'].append({'file':str(package),'sha256':sha,'kind':kind,
                'build_id':manifest['build_id'],'channel':manifest['release_channel'],
                'git_revision':manifest['git_revision'],'dirty':manifest['dirty'],
                'version':manifest['version'],'source_sha256':manifest['source_sha256'],
                'configuration_sha256':manifest['configuration_sha256']})
        assert set(installed)=={'server','client','combined'}
        server=installed['server']/'bin/helion_server';client=installed['client']/'bin/helion_client'
        prior=None
        if args.previous_server_package:
            dest=root/'previous';dest.mkdir();sha=unpack(args.previous_server_package,dest,prior_fixture=True)
            prior=dest/'usr/bin/helion_server'
            assert prior.is_file()
            report['previous_package']={'file':str(args.previous_server_package),'sha256':sha}
        state=root/'rehearsal';state.mkdir()
        report['rehearsal']=rehearse(str(server),state,str(client))
        if prior:
            # G3 is an explicit save-version boundary. Prove the matching old
            # snapshot/binary rollback instead of loading new state in an old binary.
            from tls_integration import certificate, start_server, stop, free_port
            from inventory_integration import Peer
            directory=root/'prior-chain';directory.mkdir(mode=0o700)
            cert,key=certificate(directory,'server','DNS:localhost,IP:127.0.0.1')
            data=directory/'state.db'
            process,port=start_server(str(prior),directory,cert,key,data.name)
            try:
                peer=Peer(port,cert);peer.request('CREATE rollback Fixture-Rollback-2026 Rollback','OK CREATED');peer.close()
            finally:stop(process)
            preimage=data.read_bytes()
            command=[str(server),str(free_port()),str(data),'--cert',str(cert),'--key',str(key)]
            run(command+['--industry-migration','plan']);assert data.read_bytes()==preimage
            run(command+['--industry-migration','apply'])
            assert Path(str(data)+'.pre-g3').read_bytes()==preimage
            converted=data.read_bytes()
            old=[str(prior),str(free_port()),str(data),'--cert',str(cert),'--key',str(key),'--validate-state']
            run(old,False);assert data.read_bytes()==converted
            # Revert only this disposable rehearsal, preserving both copies.
            rollback=directory/'rollback.db';rollback.write_bytes(preimage);rollback.chmod(0o600);old[2]=str(rollback)
            run(old);assert rollback.read_bytes()==preimage
            report['prior_binary_boundary']='PASS old binary rejects G3; exact preimage validates with matching old binary'
        if args.previous_server_deb:
            audited=root/'prior-deb-audit';audited.mkdir()
            prior_hash=unpack(args.previous_server_deb,audited,prior_fixture=True)
            candidate=next(Path(item['file']) for item in report['artifacts']
                if item['kind']=='server' and item['channel']=='STABLE' and item['file'].endswith('.deb'))
            previous_version=run(['dpkg-deb','-f',str(args.previous_server_deb),'Version']).stdout.strip()
            next_version=run(['dpkg-deb','-f',str(candidate),'Version']).stdout.strip()
            run(['dpkg','--compare-versions',previous_version,'lt',next_version])
            install_root=root/'dpkg-upgrade';install_root.mkdir()
            data=state/'production/state.db';saved=data.read_bytes()
            retained=install_root/'var/lib/helion/state.db';retained.parent.mkdir(parents=True)
            retained.write_bytes(saved);retained.chmod(0o600)
            base=['dpkg','--root='+str(install_root),'--log='+str(root/'upgrade-dpkg.log'),'--force-not-root']
            def installed_version():
                return run(['dpkg-query','--admindir='+str(install_root/'var/lib/dpkg'),
                            '-W','-f=${Version}','helion-server']).stdout
            run(base+['--force-depends','-i',str(args.previous_server_deb)])
            assert installed_version()==previous_version
            run(base+['--force-depends','-i',str(candidate)])
            assert installed_version()==next_version
            checker(install_root/'usr','server','STABLE')
            assert retained.read_bytes()==saved and data.read_bytes()==saved
            run([str(install_root/'usr/bin/helion_server'),'4242',str(data),'--environment','production',
                 '--cert',str(data.parent/'server.crt'),'--key',str(data.parent/'server.key'),'--validate-state'])
            run(base+['-r','helion-server'])
            assert not (install_root/'usr/bin/helion_server').exists()
            assert retained.read_bytes()==saved and data.read_bytes()==saved
            report['dpkg_prior_upgrade']={'from':previous_version,'to':next_version,
                'prior_sha256':prior_hash,'state_preserved':True,'remove_preserved_state':True}
        if test_server:
            isolated=root/'test-channel';isolated.mkdir()
            report['test_channel_rehearsal']=rehearse(str(test_server),isolated)
        # Deliberately invalid archives are rejected before extraction.
        for payload in (b'invalid-package',):
            bad=root/'bad.tar.gz';bad.write_bytes(payload)
            try:unpack(bad,root/'bad');raise AssertionError('invalid package accepted')
            except tarfile.TarError:pass
        bad=root/'unsafe.tar.gz'
        with tarfile.open(bad,'w:gz') as archive:
            item=tarfile.TarInfo('../escape');item.size=1;archive.addfile(item,io.BytesIO(b'x'))
        try:unpack(bad,root/'bad')
        except AssertionError:pass
        else:raise AssertionError('unsafe path accepted')
        assert not (root/'escape').exists()
        report['invalid_package_rejection']='PASS'
        for index,secret in enumerate((b'-----BEGIN ENCRYPTED PRIVATE KEY-----',
                b'$scrypt$32768$8$1$'+b'a'*32+b'$'+b'b'*64,
                b'$sha256$'+b'a'*64,b'hc1.'+b'a'*16+b'.'+b'b'*64,
                b'/home/developer/private/tls/server.key')):
            bad=root/f'secret-{index}.tar.gz'
            with tarfile.open(bad,'w:gz') as archive:
                item=tarfile.TarInfo('usr/share/leaked.txt');item.mode=0o644;item.size=len(secret)
                archive.addfile(item,io.BytesIO(secret))
            try:unpack(bad,root/f'secret-{index}')
            except AssertionError:pass
            else:raise AssertionError('secret-bearing package accepted')
            # No credential or non-documentation path exception for old inputs.
            try:unpack(bad,root/f'prior-secret-{index}',prior_fixture=True)
            except AssertionError:pass
            else:raise AssertionError('unsafe trusted-prior payload accepted')
        report['secret_fixture_rejection']='5/5 PASS (including private workstation path)'
        prior_doc=root/'prior-doc.tar.gz'
        with tarfile.open(prior_doc,'w:gz') as archive:
            body=b'/home/developer/historical-recovery.bundle'
            item=tarfile.TarInfo('usr/share/doc/helion-server/history.md');item.mode=0o644;item.size=len(body)
            archive.addfile(item,io.BytesIO(body))
        try:unpack(prior_doc,root/'candidate-doc')
        except AssertionError:pass
        else:raise AssertionError('candidate documentation path accepted')
        unpack(prior_doc,root/'trusted-prior-doc',prior_fixture=True)
        report['prior_content_policy']='5 unsafe prior fixtures rejected; historical documentation exception only'
        units=root/'units';units.mkdir()
        examples=installed['server']/'share/doc/helion-server/examples'
        for source in examples.iterdir():
            content=source.read_text().replace('/usr/bin/helion_server',str(server))
            (units/source.name).write_text(content)
        if Path('/usr/bin/systemd-analyze').exists():
            run(['systemd-analyze','verify',*[str(p) for p in units.iterdir()]])
            report['systemd_syntax']='PASS'
    args.report.write_text(json.dumps(report,indent=2)+'\n')
    print('all package contents, secrets, identity, dependencies, installed TLS/client, migration/backup and known rollback checks passed')


if __name__=='__main__':main()
