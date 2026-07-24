#!/usr/bin/env python3
"""Fail closed when private or distributable material enters the public tree."""

from __future__ import annotations

import json
import re
import subprocess
from pathlib import Path, PurePosixPath


ROOT = Path(__file__).resolve().parents[1]
SELF = Path(__file__).resolve()
MAX_BYTES = 5 * 1024 * 1024
REQUIRED = {
    ".github/CODEOWNERS",
    ".github/PULL_REQUEST_TEMPLATE.md",
    ".github/workflows/ci.yml",
    "Makefile",
    "README.md",
    "CONTRIBUTING.md",
    "GOVERNANCE.md",
    "LICENSE",
    "SECURITY.md",
    "docs/releases/prxq0016-equivalence.md",
    "docs/releases/v0.1.0-alpha.1.md",
    "manifests/prxq0016-candidate.json",
    "manifests/v0.1.0-alpha.1.json",
    "qualification/prxq0016/summary.json",
    "reference/include/edge_wire_v1.h",
    "reference/include/precision_rx_sidecar_v1.h",
    "reference/include/precision_rx_sidecar_v2.h",
    "reference/tests/test_layout.c",
    "reference/tests/test_precision_rx_layout.c",
    "reference/tests/test_precision_rx_v2_layout.c",
    "scripts/test_verify_manifest.py",
    "scripts/test_verify_qualification.py",
    "scripts/build_v0.1.0-alpha.1.sh",
    "scripts/verify_manifest.py",
    "scripts/verify_qualification.py",
    "spec/edge_wire_v1.md",
    "spec/precision_rx_sidecar_v1.md",
    "spec/precision_rx_sidecar_v2.md",
}
FORBIDDEN_ROOTS = {
    "artifacts",
    "build",
    "captures",
    "private",
    "release",
    "sources",
}
FORBIDDEN_SUFFIXES = {
    ".bin",
    ".c8",
    ".dfu",
    ".img",
    ".ppfw",
    ".ppma",
    ".prx",
    ".tar",
    ".zip",
    ".zst",
}
LOCAL_PATH_RE = re.compile(r"/(?:Users|home|Volumes)/[A-Za-z0-9._-]+/")
WINDOWS_PATH_RE = re.compile(r"[A-Za-z]:\\\\Users\\\\[^\\\\\r\n]+")
DEVICE_ID_RE = re.compile(r"(?<![0-9A-Fa-f])[0-9A-Fa-f]{32}(?![0-9A-Fa-f])")
SECRET_RES = [
    re.compile(r"gh[pousr]_[A-Za-z0-9]{30,}"),
    re.compile(r"AKIA[0-9A-Z]{16}"),
    re.compile(r"-----BEGIN (?:RSA |EC |OPENSSH )?PRIVATE KEY-----"),
]
FORBIDDEN_TOKENS = (
    "LOCAL_" + "ONLY_NONPROMOTABLE",
    "INSTALL_" + "RUNBOOK",
    "workspace-" + "pins.json",
    "ARTIFACTS." + "sha256",
    "9746" + "7896",
    "n_" + "251207",
)


def fail(errors: list[str]) -> None:
    for error in errors:
        print(f"FAIL: {error}")
    raise SystemExit(1)


def tracked_files() -> list[Path]:
    result = subprocess.run(
        ["git", "ls-files", "-z"],
        cwd=ROOT,
        check=True,
        stdout=subprocess.PIPE,
    )
    return [
        ROOT / item.decode("utf-8")
        for item in result.stdout.split(b"\0")
        if item
    ]


def local_markdown_targets(path: Path, text: str) -> list[Path]:
    targets: list[Path] = []
    for raw in re.findall(r"!?\[[^\]]*\]\(([^)]+)\)", text):
        target = raw.strip().split(maxsplit=1)[0].strip("<>")
        if (
            not target
            or target.startswith(("#", "http://", "https://", "mailto:"))
        ):
            continue
        target = target.split("#", 1)[0]
        targets.append((path.parent / target).resolve())
    return targets


def main() -> None:
    errors: list[str] = []
    paths = tracked_files()
    relative = {path.relative_to(ROOT).as_posix() for path in paths}

    for required in sorted(REQUIRED - relative):
        errors.append(f"missing required file: {required}")

    for path in paths:
        rel = path.relative_to(ROOT).as_posix()
        parts = PurePosixPath(rel).parts
        if path.is_symlink():
            errors.append(f"symlink is not allowed: {rel}")
            continue
        if parts and parts[0] in FORBIDDEN_ROOTS:
            errors.append(f"forbidden public root: {rel}")
        suffixes = {suffix.lower() for suffix in path.suffixes}
        if suffixes & FORBIDDEN_SUFFIXES:
            errors.append(f"forbidden binary/archive extension: {rel}")
        try:
            size = path.stat().st_size
        except OSError as exc:
            errors.append(f"cannot stat {rel}: {exc}")
            continue
        if size > MAX_BYTES:
            errors.append(f"file exceeds 5 MiB: {rel}")
            continue
        try:
            raw = path.read_bytes()
            text = raw.decode("utf-8")
        except (OSError, UnicodeDecodeError) as exc:
            errors.append(f"not readable UTF-8 text: {rel}: {exc}")
            continue
        if raw and not raw.endswith(b"\n"):
            errors.append(f"missing final newline: {rel}")
        for line_number, line in enumerate(text.splitlines(), 1):
            if line.rstrip() != line:
                errors.append(f"trailing whitespace: {rel}:{line_number}")

        if path.resolve() != SELF:
            if LOCAL_PATH_RE.search(text):
                errors.append(f"local absolute path found: {rel}")
            if WINDOWS_PATH_RE.search(text):
                errors.append(f"Windows user path found: {rel}")
            if DEVICE_ID_RE.search(text):
                errors.append(f"possible device identifier found: {rel}")
            for token in FORBIDDEN_TOKENS:
                if token in text:
                    errors.append(f"private/internal token found in {rel}")
            for pattern in SECRET_RES:
                if pattern.search(text):
                    errors.append(f"possible secret found: {rel}")

        if path.suffix == ".json":
            try:
                json.loads(text)
            except json.JSONDecodeError as exc:
                errors.append(f"invalid JSON: {rel}:{exc.lineno}:{exc.colno}")
        if path.suffix == ".md":
            for target in local_markdown_targets(path, text):
                if ROOT not in (target, *target.parents):
                    errors.append(f"Markdown link escapes repository: {rel}")
                elif not target.exists():
                    errors.append(
                        f"broken local Markdown link in {rel}: "
                        f"{target.relative_to(ROOT)}"
                    )

    if errors:
        fail(errors)
    print(f"PASS: {len(paths)} tracked public files satisfy repository policy")


if __name__ == "__main__":
    main()
