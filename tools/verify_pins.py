#!/usr/bin/env python3
"""Verify dependency pins in cmake/pins.cmake, optional downloaded archives, and vendored trees."""

from __future__ import annotations

import argparse
import hashlib
import re
import sys
from pathlib import Path

PIN_PATTERN = re.compile(r'set\(\s*([A-Z0-9_]+)\s+"([^"]*)"\s*\)')
SHA256_PATTERN = re.compile(r"^[0-9a-f]{64}$")

REQUIRED_KEYS = (
    "SNP_SCINTILLA_VERSION",
    "SNP_SCINTILLA_URL",
    "SNP_SCINTILLA_SHA256",
    "SNP_LEXILLA_VERSION",
    "SNP_LEXILLA_URL",
    "SNP_LEXILLA_SHA256",
    "SNP_LUA_VERSION",
    "SNP_LUA_URL",
    "SNP_LUA_SHA256",
    "SNP_SIMDUTF_VERSION",
    "SNP_SIMDUTF_URL",
    "SNP_SIMDUTF_SHA256",
)


def parse_pins(pins_path: Path) -> dict[str, str]:
    """Parse set(KEY "VALUE") declarations from cmake/pins.cmake."""
    content = pins_path.read_text(encoding="utf-8")
    return {m.group(1): m.group(2) for m in PIN_PATTERN.finditer(content)}


def sha256_file(path: Path) -> str:
    """Compute lowercase hexadecimal SHA-256 digest for a file."""
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        while chunk := handle.read(65536):
            digest.update(chunk)
    return digest.hexdigest()


def verify_pin_values(pins: dict[str, str]) -> list[str]:
    """Validate completeness and syntax of required pin variables."""
    errors: list[str] = []
    for key in REQUIRED_KEYS:
        val = pins.get(key, "")
        if not val or "TRACKED" in val or "VERIFY" in val:
            errors.append(f"Pin {key} is missing or still a placeholder: {val!r}")
    for sha_key in (
        "SNP_SCINTILLA_SHA256",
        "SNP_LEXILLA_SHA256",
        "SNP_LUA_SHA256",
        "SNP_SIMDUTF_SHA256",
    ):
        val = pins.get(sha_key, "")
        if not SHA256_PATTERN.match(val):
            errors.append(f"Pin {sha_key} is not a valid 64-char hex SHA-256: {val!r}")
    return errors


def verify_archives(pins: dict[str, str], archives_dir: Path) -> list[str]:
    """Verify SHA-256 digests of downloaded archives inside archives_dir."""
    errors: list[str] = []
    expected = [
        (
            "Scintilla",
            Path(pins["SNP_SCINTILLA_URL"]).name,
            pins["SNP_SCINTILLA_SHA256"],
        ),
        ("Lexilla", Path(pins["SNP_LEXILLA_URL"]).name, pins["SNP_LEXILLA_SHA256"]),
        ("Lua", Path(pins["SNP_LUA_URL"]).name, pins["SNP_LUA_SHA256"]),
    ]
    for label, filename, target_sha in expected:
        archive = archives_dir / filename
        if not archive.is_file():
            errors.append(f"Missing {label} archive for G0 check: {archive}")
            continue
        actual_sha = sha256_file(archive)
        if actual_sha != target_sha:
            errors.append(
                f"{label} archive SHA-256 mismatch ({archive}): actual={actual_sha} expected={target_sha}"
            )
        else:
            print(f"[PASS] {label} archive SHA-256 verified: {actual_sha}")
    return errors


def verify_vendored_trees(pins: dict[str, str], repo_root: Path) -> list[str]:
    """Verify vendored versions, licenses, and thirdparty/PATCHES.md inside repo_root."""
    errors: list[str] = []
    patches_doc = repo_root / "thirdparty" / "PATCHES.md"
    if not patches_doc.is_file():
        errors.append(f"Missing patch inventory: {patches_doc}")

    scintilla_ver_expected = pins["SNP_SCINTILLA_VERSION"].replace(".", "")
    scintilla_ver_file = repo_root / "thirdparty" / "scintilla" / "version.txt"
    if not scintilla_ver_file.is_file():
        errors.append(f"Missing Scintilla version.txt: {scintilla_ver_file}")
    elif (
        scintilla_ver_file.read_text(encoding="utf-8").strip() != scintilla_ver_expected
    ):
        actual = scintilla_ver_file.read_text(encoding="utf-8").strip()
        errors.append(
            f"Scintilla version mismatch: actual={actual} expected={scintilla_ver_expected}"
        )
    else:
        print(f"[PASS] Vendored Scintilla version.txt == {scintilla_ver_expected}")

    lexilla_ver_expected = pins["SNP_LEXILLA_VERSION"].replace(".", "")
    lexilla_ver_file = repo_root / "thirdparty" / "lexilla" / "version.txt"
    if not lexilla_ver_file.is_file():
        errors.append(f"Missing Lexilla version.txt: {lexilla_ver_file}")
    elif lexilla_ver_file.read_text(encoding="utf-8").strip() != lexilla_ver_expected:
        actual = lexilla_ver_file.read_text(encoding="utf-8").strip()
        errors.append(
            f"Lexilla version mismatch: actual={actual} expected={lexilla_ver_expected}"
        )
    else:
        print(f"[PASS] Vendored Lexilla version.txt == {lexilla_ver_expected}")

    lua_h = repo_root / "thirdparty" / "lua" / "src" / "lua.h"
    if not lua_h.is_file():
        errors.append(f"Missing Lua header: {lua_h}")
    else:
        lua_text = lua_h.read_text(encoding="utf-8")
        parts = pins["SNP_LUA_VERSION"].split(".")
        if len(parts) != 3 or not (
            f"#define LUA_VERSION_MAJOR_N\t{parts[0]}" in lua_text
            and f"#define LUA_VERSION_MINOR_N\t{parts[1]}" in lua_text
            and f"#define LUA_VERSION_RELEASE_N\t{parts[2]}" in lua_text
        ):
            errors.append(
                f"Lua version in {lua_h} does not match {pins['SNP_LUA_VERSION']}"
            )
        else:
            print(f"[PASS] Vendored Lua version == {pins['SNP_LUA_VERSION']}")

    simdutf_ver_file = repo_root / "thirdparty" / "simdutf" / "version.txt"
    if not simdutf_ver_file.is_file():
        errors.append(f"Missing simdutf version.txt: {simdutf_ver_file}")
    elif (
        simdutf_ver_file.read_text(encoding="utf-8").strip()
        != pins["SNP_SIMDUTF_VERSION"]
    ):
        actual = simdutf_ver_file.read_text(encoding="utf-8").strip()
        errors.append(
            f"simdutf version mismatch: actual={actual} expected={pins['SNP_SIMDUTF_VERSION']}"
        )
    else:
        print(f"[PASS] Vendored simdutf version.txt == {pins['SNP_SIMDUTF_VERSION']}")

    for lic_rel in (
        "thirdparty/scintilla/License.txt",
        "thirdparty/lexilla/License.txt",
        "thirdparty/uchardet/COPYING",
        "thirdparty/simdutf/LICENSE-MIT",
        "thirdparty/simdutf/LICENSE-APACHE",
    ):
        lic_path = repo_root / lic_rel
        if not lic_path.is_file():
            errors.append(f"Missing license text: {lic_path}")
        else:
            print(f"[PASS] License file present: {lic_rel}")
    return errors


def main() -> int:
    """CLI entrypoint for dependency pin verification."""
    parser = argparse.ArgumentParser(
        description="Verify SparkNotePad thirdparty dependency pins."
    )
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument(
        "--archives-dir",
        type=Path,
        default=None,
        help="Directory holding downloaded archives.",
    )
    parser.add_argument(
        "--check-vendored",
        action="store_true",
        help="Verify vendored tree versions match pins.",
    )
    parser.add_argument(
        "--strict", action="store_true", help="Fail if any check does not pass."
    )
    args = parser.parse_args()

    pins_path = args.repo_root / "cmake" / "pins.cmake"
    if not pins_path.is_file():
        print(f"[FAIL] Missing pins file: {pins_path}", file=sys.stderr)
        return 1

    pins = parse_pins(pins_path)
    errors = verify_pin_values(pins)
    if args.archives_dir is not None:
        errors.extend(verify_archives(pins, args.archives_dir))
    if args.check_vendored:
        errors.extend(verify_vendored_trees(pins, args.repo_root))

    if errors:
        for err in errors:
            print(f"[FAIL] {err}", file=sys.stderr)
        return 1 if args.strict or errors else 0

    print("[PASS] Dependency pins verification succeeded.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
