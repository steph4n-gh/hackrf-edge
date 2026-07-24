#!/usr/bin/env python3
"""Tests for public qualification-summary policy."""

from __future__ import annotations

import copy
import json
import unittest
from pathlib import Path

from verify_qualification import validate_summary


ROOT = Path(__file__).resolve().parents[1]


class QualificationPolicyTests(unittest.TestCase):
    def summary(self) -> dict:
        return json.loads(
            (ROOT / "qualification/prxq0016/summary.json").read_text(
                encoding="utf-8"
            )
        )

    def assert_rejected(self, data: dict, contains: str) -> None:
        with self.assertRaisesRegex(SystemExit, contains):
            validate_summary(data)

    def test_checked_in_summary_is_valid(self) -> None:
        validate_summary(self.summary())

    def test_missing_nested_result_is_rejected(self) -> None:
        data = self.summary()
        del data["results"]["soak_loss_counters"]
        self.assert_rejected(data, "results missing")

    def test_claims_must_be_booleans(self) -> None:
        data = self.summary()
        data["claims"]["calibrated_rf_performance"] = "false"
        self.assert_rejected(data, "must be a boolean")

    def test_single_device_cannot_claim_broad_hardware_support(self) -> None:
        data = self.summary()
        data["claims"]["broad_hardware_support"] = True
        self.assert_rejected(data, "one-device evidence")

    def test_single_medium_cannot_claim_broad_media_support(self) -> None:
        data = self.summary()
        data["claims"]["broad_media_support"] = True
        self.assert_rejected(data, "one-media evidence")

    def test_exact_readback_requires_nonzero_length(self) -> None:
        data = self.summary()
        data["results"]["readback_bytes"] = 0
        self.assert_rejected(data, "nonzero readback_bytes")

    def test_duplicate_errata_is_rejected(self) -> None:
        data = self.summary()
        data["errata"].append(copy.copy(data["errata"][0]))
        self.assert_rejected(data, "must be unique")

    def test_unknown_top_level_field_is_rejected(self) -> None:
        data = self.summary()
        data["release_authority"] = True
        self.assert_rejected(data, "unsupported fields")


if __name__ == "__main__":
    unittest.main()
