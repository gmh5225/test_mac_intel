"""Exercise the static boundary without invoking any SDK program."""
from pathlib import Path
import json
import subprocess
import tempfile
import unittest
import collect as c


class StaticOnly(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.work = Path(tmp.name)
        self.out = self.work / 'out'
        self.sdk = self.work / 'Test.sdk'
        self.sdk.mkdir()
        self.roots = {kind: self.sdk for kind in c.KINDS}

    def test_exact_sample(self):
        self.assertEqual(c.digest(c.CLIENT.encode()), '8e8872bc8c0ca786e3c0bb09ec4f1ec73f6baaac3c447a46d220e11adadd1230')
        self.assertNotIn('@main', c.CLIENT)
        self.assertEqual(sum(map(len, c.NEED.values())), 15)
        self.assertEqual(len(c.NEED), 7)

    def test_five_targets_and_four_modes(self):
        jobs = list(c.requests(self.roots, self.out))
        self.assertEqual({p[1] for p in c.PROFILES}, set(c.KINDS))
        self.assertEqual(len({p[2] for p in c.PROFILES}), 5)
        self.assertEqual(set(dict(c.MODES)), {'ir', 'sil', 'assembly', 'object'})
        self.assertEqual(set(c.OPTIMIZATIONS), {'-O', '-Onone'})
        self.assertEqual(len(jobs), 40)
        self.assertEqual(len({j[-1] for j in jobs}), 40)
        for job in jobs:
            self.assertTrue(c.allowed(job, self.roots, self.out))
            self.assertEqual(job[:2], ['xcrun', 'swiftc'])
            self.assertIn('-parse-as-library', job)
            self.assertNotIn('-emit-executable', job)

    def test_no_extra_arguments_or_inputs(self):
        job = next(c.requests(self.roots, self.out))
        for arg in ('-emit-executable', '-Onone', '-I', '/other.swift', '-Xlinker'):
            self.assertFalse(c.allowed(job + [arg], self.roots, self.out))
        for pos in range(len(job)):
            changed = job[:]
            changed[pos] += '.other'
            self.assertFalse(c.allowed(changed, self.roots, self.out))

    def test_no_other_process_types(self):
        for args in (['xcrun', 'simctl', 'list'], ['xcrun', 'ld'], ['/bin/sh'],
                     ['xcrun', 'swift'], ['/out/result.o'], ['xcrun', '--sdk', 'other', '--show-sdk-path']):
            self.assertFalse(c.allowed(args, self.roots, self.out))

    def test_invalid_profile(self):
        for profile, opt, mode in ((('new', 'iphoneos', 'arm64-apple-ios18.0'), '-O', 'ir'),
                                   (c.PROFILES[0], '-Ofast', 'sil'),
                                   (c.PROFILES[0], '-O', 'executable')):
            with self.assertRaises(ValueError):
                c.compile_only(profile, self.sdk, opt, mode, self.out)

    def test_catalyst_overlays(self):
        for cmd in c.requests(self.roots, self.out):
            has_overlay = cmd[cmd.index('-target') + 1].endswith('-macabi')
            self.assertEqual('-F' in cmd, has_overlay)
            self.assertEqual('-I' in cmd, has_overlay)
            if has_overlay:
                self.assertIn(str(self.sdk / 'System/iOSSupport/System/Library/Frameworks'), cmd)
                self.assertIn(str(self.sdk / 'System/iOSSupport/usr/lib/swift'), cmd)

    def test_exact_exports_and_target_groups(self):
        tbd = b"""--- !tapi-tbd
install-name: '/System/Example'
exports:
  - targets: [ arm64-ios,
              arm64e-ios ]
    symbols: [ '_sampleLong', '_sample', '_other' ]
  - targets: [ x86_64-ios-simulator ]
    weak-symbols: [ _sample ]
reexports:
  - targets: [ arm64-ios-simulator ]
    symbols: [ _sample ]
...
"""
        rows = c.parse_exports(tbd, ['_sample'])
        self.assertEqual(len(rows), 3)
        self.assertEqual(rows[0]['targets'], ['arm64-ios', 'arm64e-ios'])
        self.assertEqual(rows[1]['kind'], 'weak-symbols')
        self.assertEqual(rows[2]['section'], 'reexports')
        self.assertEqual(rows[2]['install'], '/System/Example')
        self.assertFalse(c.parse_exports(tbd, ['_sam']))

    def test_sdk_link_cannot_escape(self):
        (self.sdk / 'System').symlink_to(self.work, target_is_directory=True)
        with self.assertRaises(ValueError):
            c.sdk_catalog(self.roots)

    def fake(self, cmd, **kwargs):
        self.assertNotIn('shell', kwargs)
        if '--version' in cmd:
            return subprocess.CompletedProcess(cmd, 0, 'test compiler', '')
        if '--show-sdk-path' in cmd:
            return subprocess.CompletedProcess(cmd, 0, str(self.sdk), '')
        Path(cmd[-1]).write_bytes(b'test bytes')
        return subprocess.CompletedProcess(cmd, 0, '', '')

    def test_complete_archive_and_no_replacement(self):
        r = c.collect(self.out, self.fake)
        self.assertTrue(r['passed'] and r['static_only'] and r['no_binding_conclusion'])
        self.assertFalse(any(r[k] for k in ('ran_provider', 'ran_client', 'linked', 'simulator')))
        self.assertEqual(len(r['files']), 40)
        self.assertEqual(len(r['commands']), 44)
        self.assertTrue(all(q['sha256'] == c.digest(b'test bytes') for q in r['files']))
        with self.assertRaises(FileExistsError):
            c.collect(self.out, self.fake)

    def test_refuse_mutated_sample(self):
        def modified(cmd, **kwargs):
            if '--version' in cmd:
                (self.out / 'Client.swift').write_text('changed')
            return self.fake(cmd, **kwargs)
        with self.assertRaisesRegex(ValueError, 'source changed'):
            c.collect(self.out, modified)

    def test_keep_compiler_failure(self):
        def fail(cmd, **kwargs):
            if '-o' in cmd:
                return subprocess.CompletedProcess(cmd, 7, '', 'diagnostic')
            return self.fake(cmd, **kwargs)
        with self.assertRaises(RuntimeError):
            c.collect(self.out, fail)
        record = json.loads((self.out / 'result.json').read_text())
        self.assertFalse(record['passed'])
        self.assertEqual(record['commands'][-1]['status'], 7)
        self.assertEqual((self.out / 'stderr-05.txt').read_text(), 'diagnostic')


if __name__ == '__main__':
    unittest.main()
