"""Small synthetic tests; no research data or server connection required."""

import io
import json
import subprocess
import sys
import tarfile
import tempfile
import unittest
from pathlib import Path

from prepare_nyu_transfer import MANIFEST, collect, extract, safe_name, verify


class TransferTests(unittest.TestCase):
    def fixture(self, root):
        def put(name, value):
            path = root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(value)
        put("data/data_prep_meta.json", "{}")
        put("data/weighted_asm_audit.meta.json", "{}")
        put("data/weighted_asm_summary.csv", "problem_id,best_submission_id\np00001,s2\n")
        put("Project_CodeNet/data/p00001/C++/s1.cpp", "int main() {}")
        put("Project_CodeNet/data/p00001/C++/s2.cpp", "int main(){return 0;}")
        put("tests/input.txt", "1\n")
        put("tests/output.txt", "2\n")
        row = {"problem_id": "p00001", "prompt_text": "A statement",
               "baseline_submission_id": "s1", "public_tests": [
                   {"input_path": "tests/input.txt", "output_path": "tests/output.txt"}],
               "private_tests": []}
        put("data/data_prep_index.jsonl", json.dumps(row) + "\n")
        return row

    def archive(self, root, manifest, archive, tamper=False):
        with tarfile.open(archive, "w:gz") as handle:
            payload = json.dumps(manifest).encode()
            info = tarfile.TarInfo(MANIFEST)
            info.size = len(payload)
            handle.addfile(info, io.BytesIO(payload))
            for name in manifest["files"]:
                payload = (root / name).read_bytes()
                if tamper and name == "tests/input.txt":
                    payload = b"9\n"
                info = tarfile.TarInfo(name)
                info.size = len(payload)
                handle.addfile(info, io.BytesIO(payload))

    def test_inventory_and_missing_file(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            manifest = collect(root)
            self.assertEqual(manifest["indexed_problems"], 1)
            self.assertEqual(manifest["test_pairs"], 1)
            self.assertEqual(manifest["categories"]["human_source"], 2)
            (root / "tests/input.txt").unlink()
            with self.assertRaises(FileNotFoundError):
                collect(root)

    def test_roundtrip_and_conflict(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory) / "source"
            self.fixture(root)
            manifest = collect(root)
            archive = root.parent / "bundle.tar.gz"
            self.archive(root, manifest, archive)
            self.assertEqual(verify(archive), manifest)
            destination = root.parent / "destination"
            extract(archive, destination)
            extract(archive, destination)
            self.assertEqual((destination / "tests/input.txt").read_text(), "1\n")
            (destination / "tests/input.txt").write_text("different")
            with self.assertRaisesRegex(ValueError, "Existing file differs"):
                extract(archive, destination)

    def test_checksum_and_paths(self):
        for name in ("../escape", "/absolute", "data/../../escape", "data\\escape"):
            with self.assertRaises(ValueError):
                safe_name(name)
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            archive = root / "bundle.tar.gz"
            self.archive(root, collect(root), archive, tamper=True)
            with self.assertRaisesRegex(ValueError, "Checksum mismatch"):
                verify(archive)

    def test_symlink_escape(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory) / "source"
            self.fixture(root)
            archive = root.parent / "bundle.tar.gz"
            self.archive(root, collect(root), archive)
            destination = root.parent / "destination"
            destination.mkdir()
            outside = root.parent / "outside"
            outside.mkdir()
            (destination / "tests").symlink_to(outside, target_is_directory=True)
            with self.assertRaisesRegex(ValueError, "escapes destination"):
                extract(archive, destination)
            self.assertEqual(list(outside.iterdir()), [])

    def test_command_line_packaging(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            script = Path(__file__).with_name("prepare_nyu_transfer.py")
            command = [sys.executable, str(script), "--root", str(root)]
            run = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(run.returncode, 0, run.stderr)
            archive = root / "transfers/nyu_transfer.tar.gz"
            self.assertEqual(verify(archive)["indexed_problems"], 1)
            repeat = subprocess.run(command, capture_output=True, text=True)
            self.assertNotEqual(repeat.returncode, 0)
            self.assertIn("File exists", repeat.stderr)


if __name__ == "__main__":
    unittest.main()
