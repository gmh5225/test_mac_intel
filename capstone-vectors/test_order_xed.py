"""Reproduce XED member-order drift using small, locally built object files."""

import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).with_name("order_xed.py").resolve()


@unittest.skipUnless(shutil.which("llvm-ar") and shutil.which("clang"), "needs llvm-ar and clang")
class XedOrderTests(unittest.TestCase):
    def setUp(self):
        self.scratch = tempfile.TemporaryDirectory()
        self.addCleanup(self.scratch.cleanup)
        self.root = Path(self.scratch.name)

    def ar(self, *args):
        return subprocess.check_output(["llvm-ar", *args], cwd=self.root)

    def order(self, source, output, *, success=True):
        p = subprocess.run([sys.executable, SCRIPT, source, output], cwd=self.root,
                           text=True, capture_output=True)
        if success:
            self.assertEqual(p.returncode, 0, p.stderr)
            return json.loads(p.stdout)
        self.assertNotEqual(p.returncode, 0)
        return p.stderr

    def test_only_member_order_changes(self):
        names = ["xed-enum.o", "xed-instruction-table-0.o", "xed-z.o"]
        for i, name in enumerate(names):
            subprocess.run(["clang", "-target", "x86_64-linux-gnu", "-c", "-x", "c",
                            "-", "-o", name], input=f"int entry{i}(void) {{ return {i}; }}",
                           text=True, check=True, cwd=self.root)
        self.ar("rcsD", "a.a", *reversed(names))
        self.ar("rcsD", "b.a", *names[1:], names[0])
        originals = [(self.root / path).read_bytes() for path in ("a.a", "b.a")]
        self.assertNotEqual(*originals)
        for source, target, original in zip(("a.a", "b.a"), ("x.a", "y.a"), originals):
            meta = self.order(source, target)
            self.assertEqual((self.root / source).read_bytes(), original)
            self.assertEqual(meta["source_sha256"], hashlib.sha256(original).hexdigest())
            result = (self.root / target).read_bytes()
            self.assertEqual(meta["ordered_sha256"], hashlib.sha256(result).hexdigest())
            self.assertEqual(self.ar("t", target).decode().splitlines(), names)
            for name in names:
                expected = (self.root / name).read_bytes()
                self.assertEqual(self.ar("p", target, name), expected)
                self.assertEqual(meta["members"][name], hashlib.sha256(expected).hexdigest())
        self.assertEqual((self.root / "x.a").read_bytes(), (self.root / "y.a").read_bytes())
        self.assertIn("exists", self.order("a.a", "a.a", success=False))
        self.assertEqual((self.root / "a.a").read_bytes(), originals[0])

    def test_rejects_ambiguous_archives_before_writing(self):
        (self.root / "a.o").write_bytes(b"one")
        self.ar("qcD", "duplicates.a", "a.o", "a.o")
        self.ar("rcsDT", "thin.a", "a.o")
        for name, problem in (("duplicates.a", "duplicate"), ("thin.a", "regular")):
            with self.subTest(name=name):
                self.assertIn(problem, self.order(name, "out.a", success=False))
                self.assertFalse((self.root / "out.a").exists())


if __name__ == "__main__":
    unittest.main()
