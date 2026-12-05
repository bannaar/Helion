#!/usr/bin/env python3
"""Positive and adversarial dependency declarations, independent of host state."""
import unittest

from package_dependencies import dependency_groups, validate_dependencies


class PackageDependenciesTests(unittest.TestCase):
    def check_client(self, depends, soname='libOpenGL.so.0', kind='client'):
        validate_dependencies(depends, kind, 'amd64', {'libSDL2-2.0.so.0', soname})

    def test_conventional_opengl(self):
        self.check_client('libc6 (>= 2.38), libsdl2-2.0-0, libgl1', 'libGL.so.1')

    def test_glvnd_opengl(self):
        self.check_client('libsdl2-2.0-0 (>= 2.0.18), libopengl0')

    def test_versions_and_architecture_qualifiers(self):
        for operator in ('<<', '<=', '=', '>=', '>>'):
            with self.subTest(operator=operator):
                self.check_client('libsdl2-2.0-0:amd64 (>= 2.0.18), '
                                  f'libopengl0:native ({operator} 1:1.7.0-1build1~test+1)')
        self.assertEqual(dependency_groups('python3:any, libgl1:amd64 (>=1.0)'),
                         ((('python3', 'any'),), (('libgl1', 'amd64'),)))

    def test_missing_opengl(self):
        with self.assertRaisesRegex(AssertionError, 'OpenGL ABI dependency'):
            self.check_client('libsdl2-2.0-0, libc6')

    def test_missing_sdl2(self):
        with self.assertRaisesRegex(AssertionError, 'SDL2 dependency'):
            self.check_client('libopengl0, libc6')

    def test_misleading_names_and_versions(self):
        for name in ('libopengl0-dev', 'fake-libopengl0', 'libgl1-extra', 'libglx0',
                     'libglvnd0', 'unrelated (>= 1.0+libgl1)'):
            with self.subTest(name=name), self.assertRaises(AssertionError):
                self.check_client('libsdl2-2.0-0, '+name)
        for name in ('libsdl1.2debian', 'libsdl2-2.0-0-dev', 'fake-libsdl2-2.0-0'):
            with self.subTest(name=name), self.assertRaises(AssertionError):
                self.check_client(name+', libopengl0')

    def test_provider_must_match_linked_abi(self):
        for soname, provider in (('libOpenGL.so.0', 'libgl1'), ('libGL.so.1', 'libopengl0')):
            with self.subTest(soname=soname), self.assertRaises(AssertionError):
                self.check_client('libsdl2-2.0-0, '+provider, soname)

    def test_wrong_or_any_library_architecture(self):
        for qualifier in ('arm64', 'any'):
            with self.subTest(qualifier=qualifier), self.assertRaises(AssertionError):
                self.check_client('libsdl2-2.0-0, libopengl0:'+qualifier)

    def test_alternatives_must_guarantee_library(self):
        self.check_client('libsdl2-2.0-0, libopengl0 | libopengl0:amd64 (>= 1.0)')
        for depends in ('libsdl2-2.0-0, libopengl0 | unrelated',
                        'libsdl2-2.0-0 | unrelated, libopengl0',
                        'libsdl2-2.0-0, libgl1 | libopengl0'):
            with self.subTest(depends=depends), self.assertRaises(AssertionError):
                self.check_client(depends)

    def test_combined_requires_both_graphics_dependencies(self):
        self.check_client('libsdl2-2.0-0, libopengl0', kind='combined')
        for depends in ('libopengl0', 'libsdl2-2.0-0'):
            with self.subTest(depends=depends), self.assertRaises(AssertionError):
                self.check_client(depends, kind='combined')

    def test_headless_server_restrictions(self):
        validate_dependencies('openssl, python3:any, libc6 (>= 2.38)', 'server', 'amd64', {'libssl.so.3'})
        for name in ('libsdl2-2.0-0', 'libsdl1.2debian', 'libgl1', 'libglx0', 'libglib2.0-0', 'libopengl0'):
            with self.subTest(name=name), self.assertRaisesRegex(AssertionError, 'server graphics'):
                validate_dependencies('openssl, python3 | '+name, 'server', 'amd64', set())
        for soname in ('libOpenGL.so.0', 'libGL.so.1', 'libSDL2-2.0.so.0', 'libX11.so.6'):
            with self.subTest(soname=soname), self.assertRaisesRegex(AssertionError, 'server graphics linkage'):
                validate_dependencies('openssl', 'server', 'amd64', {soname})

    def test_malformed_or_build_only_relations_fail_closed(self):
        for depends in ('libopengl0,', '|libopengl0', 'libopengl0 (1.0)', 'libopengl0 (=> 1.0)',
                        'libopengl0 [amd64]', 'libopengl0 <!nocheck>', 'libopengl0 junk',
                        'libopengl0 (>= 1.0) extra'):
            with self.subTest(depends=depends), self.assertRaises(AssertionError):
                dependency_groups(depends)


if __name__ == '__main__':
    unittest.main(verbosity=2)
