"""Shared Debian graphics dependency checks for actual linked ELF ABIs."""
import os
import re
import subprocess


# These package/SONAME pairs are provided by the supported Debian/Ubuntu runtime.
OPENGL_PROVIDERS = {'libGL.so.1': 'libgl1', 'libOpenGL.so.0': 'libopengl0'}
SDL2_PROVIDER = 'libsdl2-2.0-0'
RELATION = re.compile(
    r'([a-z0-9][a-z0-9+.-]+)(?::([a-z0-9][a-z0-9-]*))?'
    r'(?:\s*\(\s*(?:<<|<=|=|>=|>>)\s*(?:[0-9]+:)?[0-9][A-Za-z0-9.+~\-]*\s*\))?')


def dependency_groups(depends):
    """Parse binary Depends, retaining alternatives and architecture qualifiers.

    Version relations are syntax-checked, not evaluated against the workstation.
    Build-only architecture/profile restrictions cannot occur in a binary DEB.
    """
    if not depends.strip():
        return ()
    groups = []
    for group in depends.split(','):
        alternatives = []
        for relation in group.split('|'):
            match = RELATION.fullmatch(relation.strip())
            assert match, 'malformed binary dependency relation'
            alternatives.append(match.groups())
        groups.append(tuple(alternatives))
    return tuple(groups)


def elf_needed(binary):
    result = subprocess.run(['readelf', '--dynamic', str(binary)], check=True,
                            capture_output=True, text=True, timeout=10,
                            env=dict(os.environ, LC_ALL='C'))
    return frozenset(re.findall(r'\(NEEDED\)\s+Shared library: \[([^\]]+)\]', result.stdout))


def validate_dependencies(depends, kind, architecture, needed):
    groups = dependency_groups(depends)
    assert kind in ('server', 'client', 'combined'), 'unknown package kind'
    if kind == 'server':
        # Preserve the existing SDL/libgl exclusions, including optional
        # alternatives, and also exclude the GLVND OpenGL provider.
        assert not any('sdl' in name or 'libgl' in name or name == 'libopengl0'
                       for group in groups for name, _ in group), 'server graphics dependency'
        assert not any(name.startswith(('libSDL', 'libGL', 'libOpenGL', 'libX11'))
                       for name in needed), 'server graphics linkage'
        return

    def required(package):
        # Any alternative may satisfy a Depends group. A group only guarantees
        # this ABI when every alternative supplies it for the executable's arch.
        # :any cannot guarantee an architecture-bound ELF library.
        return any(all(name == package and qualifier in (None, architecture, 'native')
                       for name, qualifier in group) for group in groups)

    assert 'libSDL2-2.0.so.0' in needed, 'client SDL2 linkage missing'
    assert required(SDL2_PROVIDER), 'required SDL2 dependency missing'
    opengl = set(needed).intersection(OPENGL_PROVIDERS)
    assert opengl, 'client supported OpenGL linkage missing'
    for soname in opengl:
        assert required(OPENGL_PROVIDERS[soname]), 'required OpenGL ABI dependency missing'
