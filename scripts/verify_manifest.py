#!/usr/bin/env python3
"""Validate HackRF Edge component-manifest release boundaries."""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from typing import Any
from urllib.parse import urlparse


COMMIT_RE = re.compile(r"^[0-9a-f]{40}$")
SHA256_RE = re.compile(r"^[0-9a-f]{64}$")
REQUIRED_COMPONENT_FIELDS = {
    "id",
    "release_requirement",
    "upstream",
    "edge_repository",
    "edge_commit",
    "publication_status",
}
REQUIRED_ARTIFACT_FIELDS = {
    "name",
    "role",
    "bytes",
    "sha256",
    "download_url",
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


def require_public_https_url(value: Any, field: str) -> None:
    if not isinstance(value, str) or not value:
        fail(f"{field} must be a non-empty HTTPS URL")
    parsed = urlparse(value)
    if (
        parsed.scheme != "https"
        or not parsed.netloc
        or parsed.username is not None
        or parsed.password is not None
        or parsed.query
        or parsed.fragment
    ):
        fail(f"{field} must be a public HTTPS URL without credentials or query")


def validate_candidate(data: dict[str, Any]) -> None:
    if data.get("schema_version") != 1:
        fail("schema_version must be 1")
    if not isinstance(data.get("candidate"), str) or not data["candidate"]:
        fail("candidate must be a non-empty string")

    components = data.get("components")
    if not isinstance(components, list) or not components:
        fail("components must be a non-empty array")

    seen: set[str] = set()
    for index, component in enumerate(components):
        if not isinstance(component, dict):
            fail(f"component {index} must be an object")
        missing = REQUIRED_COMPONENT_FIELDS - component.keys()
        if missing:
            fail(f"component {index} missing: {', '.join(sorted(missing))}")
        component_id = component["id"]
        if not isinstance(component_id, str) or not component_id:
            fail(f"component {index} has invalid id")
        if component_id in seen:
            fail(f"duplicate component id: {component_id}")
        seen.add(component_id)
        if component["release_requirement"] not in {"required", "optional"}:
            fail(
                f"component {component_id} release_requirement must be "
                "required or optional"
            )

    state = data.get("state")
    distribution = data.get("distribution")
    if not isinstance(distribution, dict):
        fail("distribution must be an object")

    if state == "qualification-metadata-only":
        if data.get("release_authority") is not False:
            fail("metadata-only candidate must set release_authority false")
        if data.get("public_release") is not None:
            fail("metadata-only candidate cannot name a public release")
        if distribution.get("authorized") is not False:
            fail("metadata-only candidate cannot authorize distribution")
        if distribution.get("artifacts") != []:
            fail("metadata-only candidate cannot list artifacts")
        for component in components:
            if component["publication_status"] != "pending":
                fail("metadata-only components must remain pending")
            if component["edge_repository"] is not None:
                fail("metadata-only edge_repository must remain null")
            if component["edge_commit"] is not None:
                fail("metadata-only edge_commit must remain null")
        return

    if state != "release":
        fail(f"unsupported state: {state!r}")
    if data.get("release_authority") is not True:
        fail("release manifest must explicitly authorize release")
    if not isinstance(data.get("public_release"), str) or not data["public_release"]:
        fail("release manifest must name a public release")
    if distribution.get("authorized") is not True:
        fail("release manifest must explicitly authorize distribution")
    artifacts = distribution.get("artifacts")
    if not isinstance(artifacts, list) or not artifacts:
        fail("release manifest must list at least one artifact")
    artifact_names: set[str] = set()
    for index, artifact in enumerate(artifacts):
        if not isinstance(artifact, dict):
            fail(f"artifact {index} must be an object")
        missing = REQUIRED_ARTIFACT_FIELDS - artifact.keys()
        if missing:
            fail(f"artifact {index} missing: {', '.join(sorted(missing))}")
        name = artifact["name"]
        if (
            not isinstance(name, str)
            or not name
            or name in {".", ".."}
            or "/" in name
            or "\\" in name
        ):
            fail(f"artifact {index} name must be one safe basename")
        if name in artifact_names:
            fail(f"duplicate artifact name: {name}")
        artifact_names.add(name)
        if not isinstance(artifact["role"], str) or not artifact["role"]:
            fail(f"artifact {index} role must be non-empty")
        if (
            isinstance(artifact["bytes"], bool)
            or not isinstance(artifact["bytes"], int)
            or artifact["bytes"] <= 0
        ):
            fail(f"artifact {index} bytes must be a positive integer")
        if (
            not isinstance(artifact["sha256"], str)
            or not SHA256_RE.fullmatch(artifact["sha256"])
        ):
            fail(f"artifact {index} sha256 must be 64 lowercase hex characters")
        require_public_https_url(
            artifact["download_url"], f"artifact {index} download_url"
        )
    for component in components:
        status = component["publication_status"]
        requirement = component["release_requirement"]
        if status == "pending":
            if requirement == "required":
                fail(f"required release component is pending: {component['id']}")
            if (
                component["edge_repository"] is not None
                or component["edge_commit"] is not None
            ):
                fail("pending optional component pins must remain null")
            continue
        if status != "published":
            fail(f"unsupported component publication_status: {status!r}")
        require_public_https_url(
            component["edge_repository"],
            f"component {component['id']} edge_repository",
        )
        if not isinstance(component["edge_commit"], str) or not COMMIT_RE.fullmatch(
            component["edge_commit"]
        ):
            fail("release component edge_commit must be a 40-character SHA")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    data = load(args.manifest)
    validate_candidate(data)
    print(f"PASS: {args.manifest} respects {data['state']} policy")


if __name__ == "__main__":
    main()
