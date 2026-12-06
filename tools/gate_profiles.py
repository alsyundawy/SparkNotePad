#!/usr/bin/env python3
"""Release gate (G3): validate >=125 distinct verified lexer profiles with zero orphaned files."""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

KEYWORDSET_MAX = 8


def main() -> int:
    """Validate evaluated Lua profiles against Lexilla manifest, SciLexer styles, QRC, and disk."""
    parser = argparse.ArgumentParser(
        description="Validate SparkNotePad language profiles (G3)."
    )
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument("--manifest", type=Path, required=True)
    parser.add_argument("--profiles", type=Path, required=True)
    parser.add_argument(
        "--style-map", type=Path, default=Path("migrations/style-id-map-1.5.5.json")
    )
    parser.add_argument("--min", type=int, default=125)
    args = parser.parse_args()

    repo_root = args.repo_root
    manifest = json.loads(
        (
            args.manifest if args.manifest.is_absolute() else repo_root / args.manifest
        ).read_text(encoding="utf-8")
    )
    profiles_data = json.loads(
        (
            args.profiles if args.profiles.is_absolute() else repo_root / args.profiles
        ).read_text(encoding="utf-8")
    )
    style_map = json.loads(
        (
            args.style_map
            if args.style_map.is_absolute()
            else repo_root / args.style_map
        ).read_text(encoding="utf-8")
    )

    valid_lexers = {x["name"] for x in manifest["lexers"]}
    valid_symbols = {k: int(v) for k, v in style_map["symbols"].items()}
    init_text = (repo_root / "src" / "scripts" / "init.lua").read_text(encoding="utf-8")
    qrc_text = (repo_root / "src" / "scripts.qrc").read_text(encoding="utf-8")

    init_mods = set(re.findall(r'require\(["\']([^"\']+)["\']\)', init_text))
    qrc_mods = set(re.findall(r"<file>languages/([^<]+)\.lua</file>", qrc_text))
    disk_mods = {p.stem for p in (repo_root / "src" / "languages").glob("*.lua")}

    errors: list[str] = []
    if disk_mods != init_mods:
        errors.append(
            f"init.lua vs src/languages mismatch: missing={sorted(disk_mods - init_mods)} "
            f"extra={sorted(init_mods - disk_mods)}"
        )
    if disk_mods != qrc_mods:
        errors.append(
            f"scripts.qrc vs src/languages mismatch: missing={sorted(disk_mods - qrc_mods)} "
            f"extra={sorted(qrc_mods - disk_mods)}"
        )

    valid_profiles = 0
    distinct_non_alias_lexers: set[str] = set()
    distinct_all_lexers: set[str] = set()

    for prof in profiles_data["profiles"]:
        dname = prof["displayName"]
        lexer = prof["lexer"]
        is_alias = bool(prof.get("isAlias", False))
        exts = [e for e in prof.get("extensions", []) if e]
        mimes = [m for m in prof.get("mimeTypes", []) if m]
        kw = prof.get("keywords", {})
        no_kw = bool(prof.get("noKeywords", False))
        no_kw_reason = str(prof.get("noKeywordsReason", "")).strip()
        prov = prof.get("provenance")

        prof_errs: list[str] = []
        if lexer not in valid_lexers:
            prof_errs.append(f"invalid/null lexer={lexer!r}")
        if not exts and not mimes:
            prof_errs.append("missing non-empty extensions or mimeTypes")
        if not prov or not prov.get("source") or not prov.get("license"):
            prof_errs.append("missing provenance source/license")

        for k_str in kw:
            idx = int(k_str)
            if idx < 0 or idx > KEYWORDSET_MAX:
                prof_errs.append(
                    f"keyword set index {idx} out of range 0..{KEYWORDSET_MAX}"
                )

        has_nonempty_kw = any(bool(v) for v in kw.values())
        if not has_nonempty_kw and not (no_kw and no_kw_reason):
            prof_errs.append(
                "no non-empty keyword set and missing noKeywords=true + reason"
            )

        if prof_errs:
            errors.append(f"Profile {dname!r}: " + "; ".join(prof_errs))
        else:
            valid_profiles += 1
            distinct_all_lexers.add(lexer)
            if not is_alias:
                distinct_non_alias_lexers.add(lexer)

    # Verify styleMap symbols inside Lua files on disk against SciLexer.h symbols
    stylemap_count = 0
    for lua_path in sorted((repo_root / "src" / "languages").glob("*.lua")):
        text = lua_path.read_text(encoding="utf-8")
        sm = re.search(r"L\.styleMap\s*=\s*\{(.*?)\}", text, re.DOTALL)
        if not sm:
            errors.append(f"{lua_path.name}: missing L.styleMap")
            continue
        entries = re.findall(r'\["([^"]+)"\]\s*=\s*(\d+)', sm.group(1))
        if not entries:
            errors.append(f"{lua_path.name}: empty L.styleMap")
            continue
        stylemap_count += 1
        for sym, raw_id in entries:
            if sym.startswith(("SCE_NAMED_", "SCE_STYLE_")):
                continue
            if sym not in valid_symbols:
                errors.append(f"{lua_path.name}: unknown style symbol {sym}")
            elif valid_symbols[sym] != int(raw_id):
                errors.append(
                    f"{lua_path.name}: style ID drift for {sym}: lua={raw_id} vs SciLexer.h={valid_symbols[sym]}"
                )

    print(f"Total Lua profiles on disk     : {len(disk_mods)}")
    print(f"Valid audited profiles         : {valid_profiles}")
    print(f"Profiles with symbolic styleMap: {stylemap_count}")
    print(f"Distinct Lexilla lexers (all)  : {len(distinct_all_lexers)}")
    print(f"Distinct non-alias lexers      : {len(distinct_non_alias_lexers)}")

    if len(distinct_non_alias_lexers) < args.min:
        errors.append(
            f"Distinct non-alias valid lexers {len(distinct_non_alias_lexers)} < required minimum {args.min}"
        )

    if errors:
        for err in errors:
            print(f"[FAIL] {err}", file=sys.stderr)
        return 1

    print(
        f"[PASS] G3 profile completeness gate passed: "
        f"{len(distinct_non_alias_lexers)} distinct lexers / {valid_profiles} total valid profiles (>= {args.min})."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
