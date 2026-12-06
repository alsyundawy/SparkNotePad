#!/usr/bin/env python3
"""Inspect every Mach-O executable and library inside a macOS .app bundle using file and lipo."""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess  # nosec B404 - fixed argv gate checks only
import sys
from pathlib import Path

LIPO_FAT_RE = re.compile(r"Architectures in the fat file:\s+.*\s+are:\s+(.+)$")
LIPO_NONFAT_RE = re.compile(r"Non-fat file:\s+.*\s+is architecture:\s+(\S+)")


def parse_lipo_archs(output: str) -> set[str]:
    """Extract architecture slice names from `lipo -info` output."""
    text = output.strip()
    if match := LIPO_FAT_RE.search(text):
        return {tok.strip() for tok in match.group(1).split() if tok.strip()}
    if match := LIPO_NONFAT_RE.search(text):
        return {match.group(1).strip()}
    return set()


def check_bundle(app_path: Path, expected_mode: str) -> int:
    """Walk app_path, inspect all Mach-O binaries, and verify expected architecture slices."""
    if not app_path.is_dir():
        print(f"[FAIL] App bundle not found: {app_path}", file=sys.stderr)
        return 1

    expected_archs = (
        {"arm64", "x86_64"} if expected_mode == "universal2" else {expected_mode}
    )

    macho_count = 0
    non_macho_count = 0
    failures: list[str] = []

    file_bin = shutil.which("file") or "/usr/bin/file"
    lipo_bin = shutil.which("lipo") or "/usr/bin/lipo"
    for path in sorted(app_path.rglob("*")):
        if not path.is_file() or path.is_symlink():
            continue
        file_res = subprocess.run(  # nosec B603 - fixed argv with resolved executable
            [file_bin, "-b", str(path)],
            capture_output=True,
            text=True,
            check=False,
        )
        if "Mach-O" not in file_res.stdout:
            non_macho_count += 1
            continue

        macho_count += 1
        lipo_res = subprocess.run(  # nosec B603 - fixed argv with resolved executable
            [lipo_bin, "-info", str(path)],
            capture_output=True,
            text=True,
            check=False,
        )
        lipo_line = (lipo_res.stdout or lipo_res.stderr).strip()
        found_archs = parse_lipo_archs(lipo_line)
        print(f"[MACHO] {path.relative_to(app_path)} -> {lipo_line}")
        if lipo_res.returncode != 0 or not expected_archs.issubset(found_archs):
            failures.append(
                f"{path}: expected={sorted(expected_archs)} actual={sorted(found_archs)} raw={lipo_line!r}"
            )

    print(
        f"Summary: {macho_count} Mach-O binaries inspected, {non_macho_count} non-Mach-O resources skipped."
    )
    if macho_count == 0:
        print("[FAIL] No Mach-O binaries found inside app bundle!", file=sys.stderr)
        return 1
    if failures:
        for fail in failures:
            print(f"[FAIL] {fail}", file=sys.stderr)
        return 1

    print(
        f"[PASS] All {macho_count} Mach-O binaries satisfy architecture policy '{expected_mode}'."
    )
    return 0


def main() -> int:
    """CLI entrypoint for macOS Mach-O architecture gate (G2)."""
    parser = argparse.ArgumentParser(
        description="Verify macOS bundle Mach-O architecture slices."
    )
    parser.add_argument(
        "--app", type=Path, required=True, help="Path to SparkNotePad.app"
    )
    parser.add_argument(
        "--expect",
        choices=("x86_64", "arm64", "universal2"),
        default="x86_64",
        help="Required architecture policy.",
    )
    args = parser.parse_args()
    return check_bundle(args.app, args.expect)


if __name__ == "__main__":
    raise SystemExit(main())
