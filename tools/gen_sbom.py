#!/usr/bin/env python3
"""Generate deterministic CycloneDX 1.5 JSON SBOM for SparkNotePad (Gate G11)."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path
from typing import Any

PIN_RE = re.compile(r'set\(\s*(SNP_[A-Z0-9_]+)\s+"([^"]+)"\s*\)')


def parse_pins(pins_path: Path) -> dict[str, str]:
    """Read upstream version and SHA-256 pins from cmake/pins.cmake."""
    pins: dict[str, str] = {}
    for line in pins_path.read_text(encoding="utf-8").splitlines():
        m = PIN_RE.search(line)
        if m:
            pins[m.group(1)] = m.group(2)
    return pins


def sha256_file(path: Path) -> str:
    """Compute hex SHA-256 digest of a file."""
    return hashlib.sha256(path.read_bytes()).hexdigest()


def build_sbom(repo_root: Path) -> dict[str, Any]:
    """Build CycloneDX 1.5 SBOM dictionary from verified repository pins and files."""
    version = (repo_root / "VERSION").read_text(encoding="utf-8").strip()
    pins = parse_pins(repo_root / "cmake/pins.cmake")

    components = [
        {
            "type": "library",
            "name": "scintilla",
            "version": pins["SNP_SCINTILLA_VERSION"],
            "licenses": [{"license": {"id": "HPND"}}],
            "hashes": [{"alg": "SHA-256", "content": pins["SNP_SCINTILLA_SHA256"]}],
            "externalReferences": [
                {
                    "type": "distribution",
                    "url": "https://www.scintilla.org/scintilla570.tgz",
                }
            ],
        },
        {
            "type": "library",
            "name": "lexilla",
            "version": pins["SNP_LEXILLA_VERSION"],
            "licenses": [{"license": {"id": "HPND"}}],
            "hashes": [{"alg": "SHA-256", "content": pins["SNP_LEXILLA_SHA256"]}],
            "externalReferences": [
                {
                    "type": "distribution",
                    "url": "https://www.scintilla.org/lexilla560.tgz",
                }
            ],
        },
        {
            "type": "library",
            "name": "lua",
            "version": f"{pins['SNP_LUA_VERSION']}+patches.1-4",
            "licenses": [{"license": {"id": "MIT"}}],
            "hashes": [{"alg": "SHA-256", "content": pins["SNP_LUA_SHA256"]}],
            "externalReferences": [
                {
                    "type": "distribution",
                    "url": "https://www.lua.org/ftp/lua-5.5.1.tar.gz",
                }
            ],
        },
        {
            "type": "library",
            "name": "simdutf",
            "version": f"{pins['SNP_SIMDUTF_VERSION']}-amalgamated-utf8-utf16-ascii",
            "licenses": [
                {"license": {"id": "MIT"}},
                {"license": {"id": "Apache-2.0"}},
            ],
            "hashes": [{"alg": "SHA-256", "content": pins["SNP_SIMDUTF_SHA256"]}],
            "externalReferences": [
                {
                    "type": "distribution",
                    "url": pins["SNP_SIMDUTF_URL"],
                }
            ],
        },
        {
            "type": "library",
            "name": "uchardet",
            "version": "vendored",
            "licenses": [{"license": {"id": "MPL-1.1"}}],
            "hashes": [
                {
                    "alg": "SHA-256",
                    "content": sha256_file(repo_root / "thirdparty/uchardet/COPYING"),
                }
            ],
        },
        {
            "type": "library",
            "name": "qt-advanced-docking-system",
            "version": "5.1.1",
            "licenses": [{"license": {"id": "LGPL-2.1-only"}}],
        },
        {
            "type": "library",
            "name": "SingleApplication",
            "version": "3.5.6",
            "licenses": [{"license": {"id": "MIT"}}],
        },
        {
            "type": "library",
            "name": "editorconfig-core-qt",
            "version": "ab62f0554abf2bbe4d45427b36a8b2f81ca7b4ab",
            "licenses": [{"license": {"id": "MIT"}}],
        },
        {
            "type": "framework",
            "name": "Qt6",
            "version": "6.12.0",
            "licenses": [{"license": {"id": "LGPL-3.0-only"}}],
        },
        {
            "type": "library",
            "name": "OpenSSL-libcrypto",
            "version": "system-linked",
            "licenses": [{"license": {"id": "Apache-2.0"}}],
        },
    ]

    return {
        "bomFormat": "CycloneDX",
        "specVersion": "1.5",
        "version": 1,
        "metadata": {
            "component": {
                "type": "application",
                "name": "SparkNotePad",
                "version": version,
                "licenses": [{"license": {"id": "GPL-3.0-or-later"}}],
            }
        },
        "components": components,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate CycloneDX SBOM JSON.")
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()

    sbom = build_sbom(args.repo_root.resolve())
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(sbom, indent=2) + "\n", encoding="utf-8")
    print(
        f"[OK] Wrote CycloneDX 1.5 SBOM with {len(sbom['components'])} components -> {args.out}"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
