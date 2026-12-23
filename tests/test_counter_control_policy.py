from __future__ import annotations

import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]


class CounterControlPolicyTests(unittest.TestCase):
    def test_counter_control_frames_and_actions(self):
        compiler = os.environ.get("HOST_CC") or shutil.which("cc") or (
            "/tmp/ch592-toolchain-20261122/root/usr/bin/tcc"
        )
        options = []
        if Path(compiler).name == "tcc":
            options.append(
                "-B/tmp/ch592-toolchain-20261122/root/usr/lib/x86_64-linux-gnu/tcc"
            )
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / "test_counter_control_policy"
            subprocess.run(
                [
                    compiler,
                    "-std=c99",
                    "-O2",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    *options,
                    "-I",
                    str(REPO / "APP/include"),
                    str(REPO / "tests/test_counter_control_policy.c"),
                    "-o",
                    str(binary),
                ],
                check=True,
                capture_output=True,
                text=True,
            )
            result = subprocess.run(
                [str(binary)], check=True, capture_output=True, text=True
            )
            self.assertIn("Counter control policy checks passed", result.stdout)


if __name__ == "__main__":
    unittest.main()
