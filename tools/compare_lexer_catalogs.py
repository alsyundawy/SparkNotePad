#!/usr/bin/env python3
"""Compare Lexilla source-registered lexers vs pre-strip and post-strip runtime binaries (G3/G6)."""

from __future__ import annotations

import argparse
import re
import subprocess  # nosec B404 - fixed argv probe binary execution
import sys
from pathlib import Path

MODULE_REF_RE = re.compile(r"&(lm\w+)")
LEXER_DEF_RE = re.compile(r'LexerModule\s+(lm\w+)\s*\([^;]*?"([^"]+)"', re.DOTALL)


def extract_source_lexers(repo_root: Path) -> set[str]:
    """Parse Lexilla.cxx and lexers/*.cxx to extract all registered lexer names."""
    lexilla_cxx = (
        repo_root / "thirdparty" / "lexilla" / "src" / "Lexilla.cxx"
    ).read_text(encoding="utf-8")
    modules = MODULE_REF_RE.findall(lexilla_cxx)
    mod_to_name: dict[str, str] = {}
    for cxx in sorted(
        (repo_root / "thirdparty" / "lexilla" / "lexers").glob("Lex*.cxx")
    ):
        text = cxx.read_text(encoding="utf-8", errors="ignore")
        for match in LEXER_DEF_RE.finditer(text):
            mod_to_name[match.group(1)] = match.group(2)

    missing_defs = [m for m in modules if m not in mod_to_name]
    if missing_defs:
        raise RuntimeError(
            f"Unresolved LexerModule symbols in Lexilla.cxx: {missing_defs}"
        )
    return {mod_to_name[m] for m in modules}


def run_list_cmd(cmd: list[str]) -> set[str]:
    """Run a binary that prints one lexer name per line and return the resulting set."""
    res = subprocess.run(
        cmd, capture_output=True, text=True, check=False
    )  # nosec B603 - explicit CLI probe path without shell
    if res.returncode != 0:
        raise RuntimeError(
            f"Command {cmd} failed ({res.returncode}): {res.stderr.strip()}"
        )
    return {line.strip() for line in res.stdout.splitlines() if line.strip()}


def main() -> int:
    """CLI entrypoint for lexer catalog set comparison."""
    parser = argparse.ArgumentParser(
        description="Verify lexer catalog survives dead-code stripping."
    )
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument(
        "--probe", type=Path, required=True, help="Path to lexer_probe binary."
    )
    parser.add_argument(
        "--app-bin", type=Path, required=True, help="Path to SparkNotePad executable."
    )
    parser.add_argument("--min", type=int, default=125, help="Minimum required lexers.")
    args = parser.parse_args()

    source_set = extract_source_lexers(args.repo_root)
    probe_set = run_list_cmd([str(args.probe), "--list-names"])
    app_set = run_list_cmd([str(args.app_bin), "--dump-lexers"])

    print(f"Source Lexilla.cxx lexers : {len(source_set)}")
    print(f"lexer_probe runtime set   : {len(probe_set)}")
    print(f"SparkNotePad --dump-lexers: {len(app_set)}")

    errors = 0
    if source_set != probe_set:
        print(
            f"[FAIL] Source vs lexer_probe mismatch: missing={sorted(source_set - probe_set)} "
            f"extra={sorted(probe_set - source_set)}",
            file=sys.stderr,
        )
        errors += 1
    if source_set != app_set:
        print(
            f"[FAIL] Source vs SparkNotePad app mismatch: missing={sorted(source_set - app_set)} "
            f"extra={sorted(app_set - source_set)}",
            file=sys.stderr,
        )
        errors += 1
    if len(app_set) < args.min:
        print(
            f"[FAIL] Lexer count {len(app_set)} < minimum {args.min}", file=sys.stderr
        )
        errors += 1

    if errors:
        return 1

    print(
        f"[PASS] Exact 1:1 lexer catalog parity verified across source, probe, and stripped app ({len(app_set)} lexers)."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
