#!/usr/bin/env python3
"""Verify single-source SparkNotePad version propagation and block stale version drift."""

from __future__ import annotations

import argparse
import os
import plistlib
import re
import subprocess  # nosec B404 - fixed argv version check binary execution
import sys
from pathlib import Path

STALE_APP_RE = re.compile(r"\b(?:1\.3\.9|1\.4\.7|1\.5\.[0-5])\b")
STALE_ENGINE_RE = re.compile(r"\b(?:5\.6\.9|5\.6\.x|5\.5\.5|5\.5\.x)\b")
PIN_RE = re.compile(r'set\(\s*(SNP_[A-Z0-9_]+)\s+"([^"]+)"\s*\)')

SKIP_DIRS = {
    ".git",
    ".cpm-cache",
    "artifacts",
    "migrations",
    "thirdparty",
    "tasks",
}

SKIP_REL_PREFIXES = (
    "build",
    "src/icons/",
)

HISTORICAL_ALLOWLIST = {
    "CHANGELOG.md",
    "DOCNOTE.md",
    "src/doc/CHANGELOG.txt",
    "src/doc/CHANGELOG_en.txt",
    "src/doc/CHANGELOG_id.txt",
    "src/doc/DOCNOTE.txt",
    "src/doc/DOCNOTE_en.txt",
    "src/doc/DOCNOTE_id.txt",
    "scripts/build-all-local-dmgs.sh",
    "scripts/build_localized_docs.py",
    "tests/test_developer_tools_engine.h",
    "tests/test_v147_features.h",
    "updates.json",
    "deploy/homebrew/Casks/sparknotepad.rb",
    "deploy/homebrew/Formula/sparknotepad.rb",
    ".github/workflows/release.yml",
}


def parse_pins(pins_path: Path) -> dict[str, str]:
    """Parse pinned dependency versions from cmake/pins.cmake."""
    pins: dict[str, str] = {}
    for line in pins_path.read_text(encoding="utf-8").splitlines():
        m = PIN_RE.search(line)
        if m:
            pins[m.group(1)] = m.group(2)
    return pins


def check_positive_assertions(
    repo_root: Path, version: str, pins: dict[str, str], build_dir: Path | None
) -> list[str]:
    """Validate authoritative version and pin values in key project files."""
    errors: list[str] = []

    cmake_txt = (repo_root / "CMakeLists.txt").read_text(encoding="utf-8")
    if 'file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION"' not in cmake_txt:
        errors.append("CMakeLists.txt does not read root VERSION file")

    sonar_txt = (repo_root / "sonar-project.properties").read_text(encoding="utf-8")
    if f"sonar.projectVersion={version}" not in sonar_txt:
        errors.append(
            f"sonar-project.properties missing sonar.projectVersion={version}"
        )

    meta_txt = (
        repo_root / "deploy/linux/io.github.alsyundawy.SparkNotePad.metainfo.xml"
    ).read_text(encoding="utf-8")
    if f'<release version="{version}"' not in meta_txt:
        errors.append(f'metainfo.xml missing <release version="{version}"')

    plist_in_txt = (repo_root / "deploy/macos/info.plist.in").read_text(
        encoding="utf-8"
    )
    for token in (
        "@APP_VERSION@",
        "@SNP_MACOS_BUNDLE_VERSION@",
        "@SNP_MACOS_MIN_VERSION@",
    ):
        if token not in plist_in_txt:
            errors.append(f"deploy/macos/info.plist.in missing placeholder {token}")

    rc_txt = (repo_root / "deploy/windows/version.rc.in").read_text(encoding="utf-8")
    if (
        "@PROJECT_VERSION_MAJOR@,@PROJECT_VERSION_MINOR@,@PROJECT_VERSION_PATCH@"
        not in rc_txt
    ):
        errors.append("deploy/windows/version.rc.in missing @PROJECT_VERSION_PATCH@")

    static_plist = plistlib.loads((repo_root / "deploy/macos/info.plist").read_bytes())
    if static_plist.get("CFBundleShortVersionString") != version:
        errors.append(
            f"deploy/macos/info.plist CFBundleShortVersionString={static_plist.get('CFBundleShortVersionString')!r}"
        )

    if build_dir is not None:
        gen_h = build_dir / "generated/sparknotepad/version.h"
        if not gen_h.exists():
            errors.append(f"Generated version header missing: {gen_h}")
        else:
            gen_txt = gen_h.read_text(encoding="utf-8")
            for macro, expected in (
                ("APP_VERSION", version),
                ("SNP_SCINTILLA_VERSION", pins.get("SNP_SCINTILLA_VERSION", "")),
                ("SNP_LEXILLA_VERSION", pins.get("SNP_LEXILLA_VERSION", "")),
                ("SNP_LUA_VERSION", pins.get("SNP_LUA_VERSION", "")),
            ):
                if expected and f'#define {macro} "{expected}"' not in gen_txt:
                    errors.append(f'{gen_h} missing #define {macro} "{expected}"')

        gen_plist_path = build_dir / "generated/Info.plist"
        is_macos_build = (build_dir / "src/SparkNotePad.app").exists() or (
            sys.platform == "darwin"
        )
        if not gen_plist_path.exists():
            if is_macos_build:
                errors.append(f"Generated Info.plist missing: {gen_plist_path}")
        else:
            gp = plistlib.loads(gen_plist_path.read_bytes())
            if gp.get("CFBundleShortVersionString") != version:
                errors.append(
                    f"{gen_plist_path} CFBundleShortVersionString={gp.get('CFBundleShortVersionString')!r}"
                )
            if not gp.get("CFBundleVersion") or "@" in str(gp.get("CFBundleVersion")):
                errors.append(
                    f"{gen_plist_path} invalid CFBundleVersion={gp.get('CFBundleVersion')!r}"
                )
            if not gp.get("LSMinimumSystemVersion") or "${" in str(
                gp.get("LSMinimumSystemVersion")
            ):
                errors.append(
                    f"{gen_plist_path} invalid LSMinimumSystemVersion={gp.get('LSMinimumSystemVersion')!r}"
                )

        app_bin = build_dir / "src/SparkNotePad.app/Contents/MacOS/SparkNotePad"
        if not app_bin.exists():
            app_bin = build_dir / "src/SparkNotePad"
        if not app_bin.exists():
            errors.append(f"Built SparkNotePad executable missing under {build_dir}")
        else:
            proc = subprocess.run(  # nosec B603 - fixed argv binary version probe
                [str(app_bin), "--version"], capture_output=True, text=True, check=False
            )
            if proc.returncode != 0 or proc.stdout.strip() != f"SparkNotePad {version}":
                errors.append(
                    f"Binary --version returned rc={proc.returncode} stdout={proc.stdout.strip()!r}"
                )

    return errors


def should_skip_line(rel: str, line: str) -> bool:
    """Filter intentional historical, schema, and self-pattern exemptions."""
    if rel in {
        "tools/verify_versions.py",
        "tools/gen_style_names.py",
        "tools/bench_155.py",
    }:
        return True
    if (
        rel == "src/SparkTransferManager.cpp"
        and '"version"' in line
        and '"1.4.7"' in line
    ):
        return True
    if rel == "deploy/linux/io.github.alsyundawy.SparkNotePad.metainfo.xml" and (
        '<release version="1.3.9"' in line
        or "SparkNotePad v1.3.9:" in line
        or '<release version="1.5.5"' in line
        or "SparkNotePad v1.5.5:" in line
    ):
        return True
    if "migrations/style-id-map-1.5.5.json" in line:
        return True
    if rel == "tools/sync_translations.py" and "v1.5.5 Addendum" in line:
        return True
    if rel.startswith("doc/") and (
        "UPGRADE_NOTES" in rel or "BASELINE" in rel or "APPROVED_CHANGES" in rel
    ):
        return True
    if rel.startswith("i18n/") and STALE_ENGINE_RE.search(line):
        # Checked by i18n gate after lupdate in Phase F7
        return True
    return bool("SCHEMA" in line or "PLUGIN_ABI" in line)


def scan_stale_strings(repo_root: Path) -> list[str]:
    """Scan active source, script, build, and deploy files for stale versions."""
    hits: list[str] = []
    scan_roots = (
        "CMakeLists.txt",
        "sonar-project.properties",
        "cmake",
        "src",
        "tools",
        "scripts",
        "deploy",
        "tests",
    )
    candidates: list[Path] = []
    for root_name in scan_roots:
        p = repo_root / root_name
        if p.is_file():
            candidates.append(p)
        elif p.is_dir():
            for dirpath, dirnames, filenames in os.walk(p):
                dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
                for fname in filenames:
                    candidates.append(Path(dirpath) / fname)

    for path in sorted(candidates):
        rel = path.relative_to(repo_root).as_posix()
        if any(rel.startswith(prefix) for prefix in SKIP_REL_PREFIXES):
            continue
        if rel in HISTORICAL_ALLOWLIST:
            continue
        if path.suffix in {
            ".png",
            ".jpg",
            ".icns",
            ".ico",
            ".svg",
            ".qm",
            ".ttf",
            ".woff2",
        }:
            continue
        try:
            text = path.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            continue
        for lineno, line in enumerate(text.splitlines(), 1):
            if should_skip_line(rel, line):
                continue
            matched = STALE_APP_RE.search(line) or STALE_ENGINE_RE.search(line)
            if matched is not None:
                token = matched.group(0)
                hits.append(
                    f"{rel}:{lineno}: stale token {token!r}: {line.strip()[:120]}"
                )
    return hits


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Verify SparkNotePad single-source version synchronization."
    )
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument("--build-dir", type=Path, default=None)
    parser.add_argument("--strict", action="store_true")
    args = parser.parse_args()

    repo_root = args.repo_root.resolve()
    version = (repo_root / "VERSION").read_text(encoding="utf-8").strip()
    pins = parse_pins(repo_root / "cmake/pins.cmake")

    print(f"Authoritative VERSION: {version}")
    print(
        f"Pinned engines: Scintilla={pins.get('SNP_SCINTILLA_VERSION')}, "
        f"Lexilla={pins.get('SNP_LEXILLA_VERSION')}, Lua={pins.get('SNP_LUA_VERSION')}"
    )

    errors = check_positive_assertions(
        repo_root,
        version,
        pins,
        args.build_dir.resolve() if args.build_dir else None,
    )
    stale = scan_stale_strings(repo_root)

    if errors:
        print("\n[FAIL] Positive assertions failed:")
        for e in errors:
            print(f"  - {e}")
    else:
        print("\n[OK] All positive version & pin assertions passed.")

    if stale:
        print(f"\n[FAIL] Found {len(stale)} stale version occurrences:")
        for h in stale:
            print(f"  - {h}")
    else:
        print("[OK] Zero unintended stale version strings found.")

    if errors or (args.strict and stale):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
