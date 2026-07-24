#!/usr/bin/env python3
"""Tests for fail-closed component-manifest policy."""

from __future__ import annotations

import copy
import json
import unittest
from pathlib import Path

from verify_manifest import validate_candidate


ROOT = Path(__file__).resolve().parents[1]


class ManifestPolicyTests(unittest.TestCase):
    def candidate(self) -> dict:
        return json.loads(
            (ROOT / "manifests/prxq0016-candidate.json").read_text(
                encoding="utf-8"
            )
        )

    def release(self) -> dict:
        data = self.candidate()
        data["state"] = "release"
        data["release_authority"] = True
        data["public_release"] = "v0.1.0-alpha.1"
        data["distribution"] = {
            "authorized": True,
            "artifacts": [
                {
                    "name": "hackrf-edge-example.dfu",
                    "role": "example-test-artifact",
                    "bytes": 4096,
                    "sha256": "a" * 64,
                    "download_url": (
                        "https://github.com/steph4n-gh/hackrf-edge/"
                        "releases/download/v0.1.0-alpha.1/"
                        "hackrf-edge-example.dfu"
                    ),
                }
            ],
        }
        for component in data["components"]:
            component["edge_repository"] = (
                "https://github.com/steph4n-gh/example-"
                + component["id"]
            )
            component["edge_commit"] = "b" * 40
            component["publication_status"] = "published"
        return data

    def checked_in_release(self) -> dict:
        return json.loads(
            (ROOT / "manifests/v0.1.0-alpha.1.json").read_text(
                encoding="utf-8"
            )
        )

    def assert_rejected(self, data: dict, contains: str) -> None:
        with self.assertRaisesRegex(SystemExit, contains):
            validate_candidate(data)

    def test_checked_in_candidate_is_valid_metadata_only(self) -> None:
        validate_candidate(self.candidate())

    def test_checked_in_release_is_valid(self) -> None:
        validate_candidate(self.checked_in_release())

    def test_complete_release_shape_is_accepted(self) -> None:
        validate_candidate(self.release())

    def test_candidate_cannot_authorize_distribution(self) -> None:
        data = self.candidate()
        data["distribution"]["authorized"] = True
        self.assert_rejected(data, "cannot authorize distribution")

    def test_release_rejects_non_https_component_url(self) -> None:
        data = self.release()
        data["components"][0]["edge_repository"] = "http://example.invalid/repo"
        self.assert_rejected(data, "public HTTPS URL")

    def test_release_rejects_component_url_with_query(self) -> None:
        data = self.release()
        data["components"][0]["edge_repository"] += "?ref=main"
        self.assert_rejected(data, "without credentials or query")

    def test_release_rejects_non_full_commit(self) -> None:
        data = self.release()
        data["components"][0]["edge_commit"] = "main"
        self.assert_rejected(data, "40-character SHA")

    def test_release_allows_optional_component_to_remain_pending(self) -> None:
        data = self.release()
        optional = next(
            component
            for component in data["components"]
            if component["release_requirement"] == "optional"
        )
        optional["publication_status"] = "pending"
        optional["edge_repository"] = None
        optional["edge_commit"] = None
        validate_candidate(data)

    def test_release_rejects_required_component_pending(self) -> None:
        data = self.release()
        required = next(
            component
            for component in data["components"]
            if component["release_requirement"] == "required"
        )
        required["publication_status"] = "pending"
        required["edge_repository"] = None
        required["edge_commit"] = None
        self.assert_rejected(data, "required release component is pending")

    def test_release_rejects_artifact_path(self) -> None:
        data = self.release()
        data["distribution"]["artifacts"][0]["name"] = "../image.dfu"
        self.assert_rejected(data, "safe basename")

    def test_release_rejects_invalid_digest(self) -> None:
        data = self.release()
        data["distribution"]["artifacts"][0]["sha256"] = "not-a-digest"
        self.assert_rejected(data, "64 lowercase hex")

    def test_release_rejects_duplicate_artifact_names(self) -> None:
        data = self.release()
        duplicate = copy.deepcopy(data["distribution"]["artifacts"][0])
        data["distribution"]["artifacts"].append(duplicate)
        self.assert_rejected(data, "duplicate artifact name")

    def test_release_rejects_zero_length_artifact(self) -> None:
        data = self.release()
        data["distribution"]["artifacts"][0]["bytes"] = 0
        self.assert_rejected(data, "positive integer")


if __name__ == "__main__":
    unittest.main()
