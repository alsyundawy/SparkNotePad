#!/usr/bin/env python3
"""Verify Qt Linguist .ts translation completeness and placeholder parity (Gate G12)."""

from __future__ import annotations

import argparse
import re
import sys
import xml.parsers.expat
from pathlib import Path

PLACEHOLDER_RE = re.compile(r"%(?:[1-9][0-9]?|n)\b")


def _parse_ts_messages(
    ts_path: Path,
) -> tuple[str | None, list[tuple[str, str, str, str, list[str], bool]]]:
    """Parse Qt .ts XML safely using Expat (no external entities/DTD expansion)."""
    root_tag: str | None = None
    stack: list[str] = []
    current_ctx = ""
    msg_source = ""
    msg_type = ""
    msg_numerus = False
    trans_text = ""
    numerus_forms: list[str] = []
    records: list[tuple[str, str, str, str, list[str], bool]] = []
    in_trans = False
    in_numerus = False

    def start_el(name: str, attrs: dict[str, str]) -> None:
        nonlocal root_tag, current_ctx, msg_source, msg_type, msg_numerus
        nonlocal trans_text, numerus_forms, in_trans, in_numerus
        if root_tag is None:
            root_tag = name
        stack.append(name)
        if name == "context":
            current_ctx = ""
        elif name == "message":
            msg_source = ""
            msg_type = ""
            msg_numerus = attrs.get("numerus") == "yes"
            trans_text = ""
            numerus_forms = []
            in_trans = False
        elif name == "translation":
            in_trans = True
            msg_type = attrs.get("type", "")
        elif name == "numerusform" and in_trans:
            in_numerus = True
            numerus_forms.append("")

    def end_el(name: str) -> None:
        nonlocal in_trans, in_numerus
        if name == "numerusform":
            in_numerus = False
        elif name == "translation":
            in_trans = False
        elif name == "message":
            records.append(
                (
                    current_ctx,
                    msg_source,
                    msg_type,
                    trans_text,
                    list(numerus_forms),
                    msg_numerus,
                )
            )
        stack.pop()

    def char_data(data: str) -> None:
        nonlocal current_ctx, msg_source, trans_text
        if not stack:
            return
        if len(stack) >= 2 and stack[-2] == "context" and stack[-1] == "name":
            current_ctx += data
        elif "source" in stack:
            src_idx = len(stack) - 1 - stack[::-1].index("source")
            if src_idx >= 1 and stack[src_idx - 1] == "message":
                msg_source += data
        elif in_numerus and numerus_forms:
            numerus_forms[-1] += data
        elif in_trans:
            trans_text += data

    parser = xml.parsers.expat.ParserCreate()
    parser.SetParamEntityParsing(xml.parsers.expat.XML_PARAM_ENTITY_PARSING_NEVER)
    parser.StartElementHandler = start_el
    parser.EndElementHandler = end_el
    parser.CharacterDataHandler = char_data
    parser.ParseFile(ts_path.open("rb"))
    return root_tag, records


def audit_ts_file(ts_path: Path) -> tuple[dict[tuple[str, str], str], list[str]]:
    """Audit one .ts file for unfinished entries, empty strings, and placeholder parity."""
    errors: list[str] = []
    messages: dict[tuple[str, str], str] = {}

    root_tag, records = _parse_ts_messages(ts_path)
    if root_tag != "TS":
        errors.append(f"{ts_path}: root tag is {root_tag!r}, expected 'TS'")
        return messages, errors

    for ctx_name, source, t_type, trans_text_raw, forms, is_numerus in records:
        if t_type in {"vanished", "obsolete"}:
            continue

        if is_numerus:
            trans_text = "\n".join(forms)
            if t_type == "unfinished" or not forms or any(not f.strip() for f in forms):
                errors.append(
                    f"{ts_path.name} [{ctx_name}] {source!r}: unfinished numerus translation"
                )
        else:
            trans_text = trans_text_raw
            if t_type == "unfinished":
                errors.append(
                    f"{ts_path.name} [{ctx_name}] {source!r}: unfinished translation"
                )
            elif source.strip() and not trans_text.strip():
                errors.append(
                    f"{ts_path.name} [{ctx_name}] {source!r}: empty translation"
                )

        src_ph = sorted(PLACEHOLDER_RE.findall(source))
        if is_numerus:
            for idx, nf_text in enumerate(forms):
                nf_ph = sorted(PLACEHOLDER_RE.findall(nf_text))
                if nf_ph != src_ph:
                    errors.append(
                        f"{ts_path.name} [{ctx_name}] {source!r} form#{idx}: placeholder mismatch {src_ph} vs {nf_ph}"
                    )
        else:
            dst_ph = sorted(PLACEHOLDER_RE.findall(trans_text))
            if dst_ph != src_ph:
                errors.append(
                    f"{ts_path.name} [{ctx_name}] {source!r}: placeholder mismatch {src_ph} vs {dst_ph}"
                )

        messages[(ctx_name, source)] = trans_text

    return messages, errors


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Validate Qt .ts translation catalogs."
    )
    parser.add_argument("--i18n-dir", type=Path, required=True)
    parser.add_argument("--qm-dir", type=Path, default=None)
    args = parser.parse_args()

    ts_files = sorted(args.i18n_dir.glob("*.ts"))
    if not ts_files:
        print(f"[FAIL] No .ts files found in {args.i18n_dir}", file=sys.stderr)
        return 1

    all_errors: list[str] = []
    catalogs: dict[str, dict[tuple[str, str], str]] = {}

    for ts in ts_files:
        msgs, errs = audit_ts_file(ts)
        catalogs[ts.stem] = msgs
        all_errors.extend(errs)
        print(f"Audited {ts.name}: {len(msgs)} active messages, {len(errs)} error(s)")

    # Cross-check message sets across all locales
    stems = list(catalogs.keys())
    if len(stems) >= 2:
        ref_stem = stems[0]
        ref_keys = set(catalogs[ref_stem].keys())
        for other_stem in stems[1:]:
            other_keys = set(catalogs[other_stem].keys())
            missing = ref_keys - other_keys
            extra = other_keys - ref_keys
            for ctx_name, src in sorted(missing):
                all_errors.append(
                    f"{other_stem}.ts missing key from {ref_stem}.ts: [{ctx_name}] {src!r}"
                )
            for ctx_name, src in sorted(extra):
                all_errors.append(
                    f"{other_stem}.ts extra key missing in {ref_stem}.ts: [{ctx_name}] {src!r}"
                )

    if args.qm_dir is not None:
        for ts in ts_files:
            qm = args.qm_dir / f"{ts.stem}.qm"
            if not qm.exists() or qm.stat().st_size == 0:
                all_errors.append(f"Compiled .qm missing or empty: {qm}")
            else:
                print(f"Verified compiled QM: {qm.name} ({qm.stat().st_size} bytes)")

    if all_errors:
        print(
            f"\n[FAIL] G12 i18n gate failed with {len(all_errors)} error(s):",
            file=sys.stderr,
        )
        for err in all_errors[:50]:
            print(f"  - {err}", file=sys.stderr)
        if len(all_errors) > 50:
            print(f"  ... ({len(all_errors) - 50} more)", file=sys.stderr)
        return 1

    print(
        "\n[PASS] G12 i18n gate passed: 0 unfinished strings, 100% key and placeholder parity."
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
