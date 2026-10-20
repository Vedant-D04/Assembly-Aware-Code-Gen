"""Checks for report arithmetic and generated artifact consistency."""

import json
import statistics
import unittest
from pathlib import Path

from PIL import Image, ImageStat

from create_experiment_report import median, reduction


class ReportTests(unittest.TestCase):
    def test_reduction_direction(self):
        self.assertEqual(reduction(100, 50), 50)
        self.assertEqual(reduction(100, 100), 0)
        self.assertEqual(reduction(100, 200), -100)

    def test_median(self):
        self.assertIsNone(median([]))
        self.assertEqual(median([1, 3, 5]), 3)
        self.assertEqual(median([1, 3]), 2)

    def test_saved_report(self):
        root = Path("reports/experiment_snapshot")
        if not (root / "metrics.json").exists():
            self.skipTest("Generate the report first")
        metrics = json.loads((root / "metrics.json").read_text())
        source = json.loads((root / "runtime_summary.json").read_text())
        self.assertEqual(metrics["runtime_completed"], len(source["problems"]))
        both = [p for p in source["problems"]
                if p["timing_confirmation"]["observed_direction"] == "human_faster"
                and p["fastest_human"]["weighted_count"] < p["llm"]["weighted_instruction_count"]]
        self.assertEqual(metrics["confirmed_faster_and_lower_count"], len(both))
        gaps = [(1 - p["fastest_human"]["weighted_count"] / p["llm"]["weighted_instruction_count"]) * 100
                for p in both]
        self.assertAlmostEqual(metrics["confirmed_both_count_reduction_median_percent"], statistics.median(gaps))
        summary = json.loads((root / "baseline_summary.json").read_text())["all"]
        self.assertEqual(metrics["baseline_passed"], summary["correct"])
        self.assertAlmostEqual(metrics["minimum_count_gap_median_percent"], summary["median_headroom_percent"])
        images = list((root / "figures").glob("*.png"))
        self.assertEqual(len(images), 6)
        for path in images:
            with Image.open(path) as image:
                self.assertGreater(image.width, 1000)
                self.assertGreater(max(ImageStat.Stat(image.convert("RGB")).stddev), 10)
            self.assertTrue(path.with_suffix(".svg").exists())


if __name__ == "__main__":
    unittest.main()
