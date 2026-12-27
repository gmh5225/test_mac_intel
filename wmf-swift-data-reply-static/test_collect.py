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
        self.assertEqual(c.digest(c.CLIENT.encode()), 'b3b21841b3d4cadd7d539b307230984f7ccec5fc947cc3fca2e7bcd291938bec')
        self.assertNotIn('@main', c.CLIENT)
        imports = [q for q in c.CLIENT.splitlines() if 'import ' in q]
        self.assertEqual(imports, ['import Foundation'])
        self.assertEqual(c.CLIENT.count('@inline(never)'), 12)
        self.assertEqual(c.CLIENT.count('record(selected, weight, failure)'), 2)
        self.assertEqual(c.CLIENT.count('guard let selected = key'), 2)
        self.assertEqual(c.CLIENT.count('if self.omit(info)'), 2)
        self.assertIn('deliver(bytes, info, self, failure, selected, success)', c.CLIENT)
        self.assertIn('alternate(bytes, info, self, success, selected, failure)', c.CLIENT)
        self.assertIn('reply(bytes, info)', c.CLIENT)
        self.assertIn('-> (Data, URLResponse) -> Void', c.CLIENT)
        self.assertIn('shelf.attach(key, weight, failure, success)', c.CLIENT)
        self.assertIn('deliver(bytes, info, shelf, failure, key, success)', c.CLIENT)
        self.assertIn('public func makeReply(', c.CLIENT)
        self.assertIn('public func direct(', c.CLIENT)
        self.assertNotIn('URLSession', c.CLIENT)
        self.assertNotIn('URLRequest', c.CLIENT)
        self.assertNotIn('http:', c.CLIENT)
        self.assertNotIn('https:', c.CLIENT)

    def test_four_targets_and_three_modes(self):
        jobs = list(c.requests(self.roots, self.out))
        self.assertEqual({p[1] for p in c.PROFILES}, set(c.KINDS))
        self.assertEqual(len({p[2] for p in c.PROFILES}), 4)
        self.assertEqual(set(dict(c.MODES)), {'ir', 'sil', 'assembly'})
        self.assertEqual(set(c.OPTIMIZATIONS), {'-O', '-Osize', '-O-coverage'})
        self.assertEqual(len(jobs), 36)
        self.assertEqual(len({j[-1] for j in jobs}), 36)
        for job in jobs:
            self.assertTrue(c.allowed(job, self.roots, self.out))
            self.assertEqual(job[:2], ['xcrun', 'swiftc'])
            self.assertIn('-parse-as-library', job)
            self.assertIn('-whole-module-optimization', job)
            self.assertNotIn('-emit-executable', job)
            self.assertNotIn('-emit-object', job)
            self.assertEqual(len([x for x in job if x.endswith('.swift')]), 1)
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

    def test_coverage_is_a_separate_profile(self):
        covered = []
        for job in c.requests(self.roots, self.out):
            present = '-profile-generate' in job
            self.assertEqual(present, '-profile-coverage-mapping' in job)
            self.assertEqual(present, '-O-coverage.' in job[-1])
            if present:
                covered.append(job)
                self.assertIn('-O', job)
                self.assertNotIn('-Osize', job)
        self.assertEqual(len(covered), 12)

    def test_refuse_symbolic_output(self):
        def redirect(cmd, **kwargs):
            if '-o' in cmd:
                Path(cmd[-1]).symlink_to(self.out / 'Client.swift')
                return subprocess.CompletedProcess(cmd, 0, '', '')
            return self.fake(cmd, **kwargs)
        with self.assertRaisesRegex(ValueError, 'missing compiler output'):
            c.collect(self.out, redirect)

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
        self.assertEqual(len(r['files']), 36)
        self.assertEqual(len(r['commands']), 39)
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
        self.assertEqual((self.out / 'stderr-04.txt').read_text(), 'diagnostic')


if __name__ == '__main__':
    unittest.main()
