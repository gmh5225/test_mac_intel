"""Regression tests for the completeness and failure checks used on the runner."""

import json
from pathlib import Path
import tempfile
import unittest

from android_qemu import matches
from mobile import ANDROID, PROGRAMS, arguments, validated_rows
from report import validate_desktop, validate_mobile


def basic_rows():
    return [
        dict(case=case, view=view, linked=True,
             runs=[dict(args=[arg] if arg else [], matched=True) for arg in arguments(case)])
        for case in ("scalar", "defer", "pinned")
        for view in ("high", "llvm")
    ]


class ReceiptTests(unittest.TestCase):
    def test_complete_matrix(self):
        self.assertEqual(len(PROGRAMS), 22)
        self.assertEqual(sum(len(arguments(case)) for case in PROGRAMS.values()), 42)
        rows = validated_rows("basic", "iphonesimulator", basic_rows())
        self.assertEqual(sum(row["comparisons"] for row in rows.values()), 10)

    def test_missing_or_duplicate_projection(self):
        rows = basic_rows()
        for bad in (rows[:-1], rows[:-1] + [rows[0]]):
            with self.assertRaises(ValueError):
                validated_rows("basic", "iphonesimulator", bad)

    def test_wrong_arguments_or_failed_match(self):
        for change in ({"args": []}, {"matched": False}, {"matched": "true"}):
            rows = basic_rows()
            rows[-1]["runs"][1].update(change)
            with self.assertRaises(ValueError):
                validated_rows("basic", "x86_64-linux-android", rows)

    def test_link_only_cannot_claim_execution(self):
        with self.assertRaises(ValueError):
            validated_rows("basic", "iphoneos", basic_rows())

    def test_abort_requires_hook_and_signal(self):
        self.assertTrue(matches("abort", "panic", (134, "hook\na"), (134, "hook\nb")))
        for status, output in [(1, "hook"), (134, "error")]:
            self.assertFalse(matches("abort", "panic", (status, output), (status, output)))

    def test_repeated_qemu_path_cannot_replace_a_missing_one(self):
        programs = {label: dict(case=case, comparisons=len(arguments(case)))
                    for label, case in PROGRAMS.items()}
        rows = [dict(label=label, arg=arg, match=True)
                for label, case in PROGRAMS.items() for arg in arguments(case)]
        rows[-1] = rows[0]
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "comparisons.json").write_text(json.dumps(dict(results=rows, source="test", no_new_privs=True)))
            with self.assertRaisesRegex(ValueError, "QEMU"):
                validate_mobile(ANDROID, folder,
                                dict(revision="test", programs=programs, comparisons=len(rows)))

    def test_desktop_summary_needs_all_suites(self):
        with self.assertRaises(ValueError):
            validate_desktop("windows-arm64", Path("."), dict(suites={"fatal": 8}))


if __name__ == "__main__":
    unittest.main()
