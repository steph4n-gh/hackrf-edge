#!/usr/bin/env python3
"""Validate public qualification summaries without third-party dependencies."""

from __future__ import annotations

import argparse
import json
import math
import re
from pathlib import Path
from typing import Any


CANDIDATE_RE = re.compile(r"^[a-z0-9._-]+$")
TOP_LEVEL = {
    "$schema",
    "schema_version",
    "candidate",
    "status",
    "publication",
    "hardware_boundary",
    "results",
    "errata",
    "claims",
    "evidence",
}
HARDWARE_FIELDS = {"hackrf_one", "portapack", "media_tested"}
HACKRF_FIELDS = {"board_family", "rf_transceiver", "devices_tested"}
PORTAPACK_FIELDS = {"model", "devices_tested"}
RESULT_FIELDS = {
    "state_transitions",
    "mode_round_trips",
    "soak_sample_rate_sps",
    "soak_duration_seconds",
    "soak_loss_counters",
    "readback_bytes",
    "readback_exact_match",
    "antenna_bias_word",
    "card_slow_clean_prefix_samples",
}
LOSS_FIELDS = {"stream", "queue", "storage"}
CLAIM_FIELDS = {
    "general_purpose_usb_recorder_published",
    "broad_hardware_support",
    "broad_media_support",
    "calibrated_rf_performance",
    "second_receiver_validation",
    "standalone_full_card_slow_success",
}
EVIDENCE_FIELDS = {
    "private_evidence_retained",
    "independently_public_verifiable",
}


def fail(message: str) -> None:
    raise SystemExit(f"FAIL: {message}")


def load(path: Path) -> dict[str, Any]:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        fail(f"{path}: {exc}")
    if not isinstance(value, dict):
        fail(f"{path}: top-level value must be an object")
    return value


def require_object(value: Any, field: str, expected: set[str]) -> dict[str, Any]:
    if not isinstance(value, dict):
        fail(f"{field} must be an object")
    fields = set(value)
    missing = expected - fields
    extra = fields - expected
    if missing:
        fail(f"{field} missing: {', '.join(sorted(missing))}")
    if extra:
        fail(f"{field} has unsupported fields: {', '.join(sorted(extra))}")
    return value


def require_string(value: Any, field: str) -> None:
    if not isinstance(value, str) or not value:
        fail(f"{field} must be a non-empty string")


def require_bool(value: Any, field: str) -> None:
    if not isinstance(value, bool):
        fail(f"{field} must be a boolean")


def require_int(value: Any, field: str, minimum: int = 0) -> None:
    if isinstance(value, bool) or not isinstance(value, int) or value < minimum:
        fail(f"{field} must be an integer >= {minimum}")


def validate_summary(data: dict[str, Any]) -> None:
    fields = set(data)
    missing = (TOP_LEVEL - {"$schema"}) - fields
    extra = fields - TOP_LEVEL
    if missing:
        fail(f"summary missing: {', '.join(sorted(missing))}")
    if extra:
        fail(f"summary has unsupported fields: {', '.join(sorted(extra))}")
    if data.get("schema_version") != 1:
        fail("schema_version must be 1")
    if "$schema" in data:
        require_string(data["$schema"], "$schema")
    candidate = data.get("candidate")
    if not isinstance(candidate, str) or not CANDIDATE_RE.fullmatch(candidate):
        fail("candidate must use lowercase public identifier characters")
    require_string(data.get("status"), "status")
    if data.get("publication") not in {"metadata-only", "public"}:
        fail("publication must be metadata-only or public")

    hardware = require_object(
        data.get("hardware_boundary"), "hardware_boundary", HARDWARE_FIELDS
    )
    hackrf = require_object(
        hardware["hackrf_one"], "hardware_boundary.hackrf_one", HACKRF_FIELDS
    )
    require_string(hackrf["board_family"], "hackrf_one.board_family")
    require_string(hackrf["rf_transceiver"], "hackrf_one.rf_transceiver")
    require_int(hackrf["devices_tested"], "hackrf_one.devices_tested", 1)
    portapack = require_object(
        hardware["portapack"], "hardware_boundary.portapack", PORTAPACK_FIELDS
    )
    require_string(portapack["model"], "portapack.model")
    require_int(portapack["devices_tested"], "portapack.devices_tested", 1)
    require_int(hardware["media_tested"], "hardware_boundary.media_tested")

    results = require_object(data.get("results"), "results", RESULT_FIELDS)
    for field in (
        "state_transitions",
        "mode_round_trips",
        "readback_bytes",
        "antenna_bias_word",
        "card_slow_clean_prefix_samples",
    ):
        require_int(results[field], f"results.{field}")
    require_int(results["soak_sample_rate_sps"], "results.soak_sample_rate_sps", 1)
    duration = results["soak_duration_seconds"]
    if (
        isinstance(duration, bool)
        or not isinstance(duration, (int, float))
        or not math.isfinite(duration)
        or duration <= 0
    ):
        fail("results.soak_duration_seconds must be a positive number")
    losses = require_object(
        results["soak_loss_counters"], "results.soak_loss_counters", LOSS_FIELDS
    )
    for field in LOSS_FIELDS:
        require_int(losses[field], f"results.soak_loss_counters.{field}")
    require_bool(results["readback_exact_match"], "results.readback_exact_match")
    if results["readback_exact_match"] and results["readback_bytes"] == 0:
        fail("an exact readback match requires nonzero readback_bytes")

    errata = data.get("errata")
    if not isinstance(errata, list):
        fail("errata must be an array")
    for index, value in enumerate(errata):
        require_string(value, f"errata[{index}]")
    if len(errata) != len(set(errata)):
        fail("errata entries must be unique")

    claims = require_object(data.get("claims"), "claims", CLAIM_FIELDS)
    for field in CLAIM_FIELDS:
        require_bool(claims[field], f"claims.{field}")
    if hackrf["devices_tested"] < 2 and claims["broad_hardware_support"]:
        fail("one-device evidence cannot claim broad hardware support")
    if hardware["media_tested"] < 2 and claims["broad_media_support"]:
        fail("one-media evidence cannot claim broad media support")

    evidence = require_object(data.get("evidence"), "evidence", EVIDENCE_FIELDS)
    for field in EVIDENCE_FIELDS:
        require_bool(evidence[field], f"evidence.{field}")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("summary", type=Path)
    args = parser.parse_args()
    data = load(args.summary)
    validate_summary(data)
    print(f"PASS: {args.summary} satisfies qualification-summary-v1")


if __name__ == "__main__":
    main()
