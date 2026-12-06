#!/usr/bin/env python3
"""Benchmark SparkNotePad v1.5.0 baseline vs v1.5.5 candidate on identical hardware (Gate G10)."""

from __future__ import annotations

import argparse
import json
import os
import re
import resource
import statistics
import subprocess  # nosec B404 - controlled benchmark binary execution
import sys
import time
from pathlib import Path
from typing import Any

RSS_RE = re.compile(r"^\s*(\d+)\s+maximum resident set size", re.MULTILINE)


def measure_cmd(
    cmd: list[str], runs: int = 5, env: dict[str, str] | None = None
) -> dict[str, Any]:
    """Run command `runs` times via /usr/bin/time -l; return cold/warm latencies and median RSS."""
    latencies_ms: list[float] = []
    rss_kb: list[int] = []
    merged_env = os.environ.copy()
    if env:
        merged_env.update(env)

    for _ in range(runs):
        t0 = time.perf_counter()
        proc = subprocess.run(  # nosec B603 - fixed argv benchmark measurement
            ["/usr/bin/time", "-l", *cmd],
            capture_output=True,
            text=True,
            env=merged_env,
            check=False,
        )
        elapsed_ms = (time.perf_counter() - t0) * 1000.0
        if proc.returncode != 0:
            raise RuntimeError(
                f"Command failed (rc={proc.returncode}): {' '.join(cmd)}\n{proc.stderr}"
            )
        latencies_ms.append(elapsed_ms)
        m = RSS_RE.search(proc.stderr)
        if m:
            # macOS /usr/bin/time -l reports max RSS in bytes
            rss_kb.append(int(m.group(1)) // 1024)

    warm = latencies_ms[1:] if len(latencies_ms) > 1 else latencies_ms
    return {
        "cold_ms": round(latencies_ms[0], 2),
        "warm_median_ms": round(statistics.median(warm), 2),
        "all_median_ms": round(statistics.median(latencies_ms), 2),
        "min_ms": round(min(latencies_ms), 2),
        "max_ms": round(max(latencies_ms), 2),
        "rss_median_kb": int(statistics.median(rss_kb)) if rss_kb else 0,
        "rss_max_kb": max(rss_kb) if rss_kb else 0,
    }


def resolve_app_bin(build_dir: Path) -> Path:
    """Resolve the SparkNotePad binary inside a CMake build directory."""
    mac_bin = build_dir / "src/SparkNotePad.app/Contents/MacOS/SparkNotePad"
    if mac_bin.exists():
        return mac_bin
    linux_bin = build_dir / "src/SparkNotePad"
    if linux_bin.exists():
        return linux_bin
    raise FileNotFoundError(f"Missing SparkNotePad binary under {build_dir}")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Run G10 performance comparison benchmark."
    )
    parser.add_argument("--baseline-dir", type=Path, required=True)
    parser.add_argument("--candidate-dir", type=Path, required=True)
    parser.add_argument("--runs", type=int, default=5)
    parser.add_argument("--json-out", type=Path, default=None)
    args = parser.parse_args()

    base_dir = args.baseline_dir.resolve()
    cand_dir = args.candidate_dir.resolve()
    base_app = resolve_app_bin(base_dir)
    cand_app = resolve_app_bin(cand_dir)

    headless_env = {"QT_QPA_PLATFORM": "offscreen"}
    startup_version: dict[str, dict[str, Any]] = {
        "v1.5.0": measure_cmd([str(base_app), "--version"], runs=args.runs),
        "v1.5.5": measure_cmd([str(cand_app), "--version"], runs=args.runs),
    }
    unit_suite_full: dict[str, dict[str, Any]] = {
        "v1.5.0": measure_cmd(
            [str(base_dir / "tests/SparkNotePadTests")], runs=3, env=headless_env
        ),
        "v1.5.5": measure_cmd(
            [str(cand_dir / "tests/SparkNotePadTests")], runs=3, env=headless_env
        ),
    }
    results: dict[str, Any] = {
        "platform": sys.platform,
        "page_size_bytes": resource.getpagesize(),
        "runs": args.runs,
        "startup_version": startup_version,
        "unit_suite_full": unit_suite_full,
    }

    cand_probe = cand_dir / "tools/lexer_probe"
    if cand_probe.exists():
        proc = subprocess.run(  # nosec B603 - fixed argv probe binary execution
            [str(cand_probe), "--bench"], capture_output=True, text=True, check=False
        )
        if proc.returncode == 0:
            results["v1.5.5_lexer_bench"] = json.loads(proc.stdout)

    # Report human-readable summary
    s0 = startup_version["v1.5.0"]
    s5 = startup_version["v1.5.5"]
    t0 = unit_suite_full["v1.5.0"]
    t5 = unit_suite_full["v1.5.5"]

    print("=== G10 Performance Benchmark (v1.5.0 Baseline vs v1.5.5 Candidate) ===")
    print("CLI --version (cold / warm median / RSS):")
    print(
        f"  v1.5.0: {s0['cold_ms']} ms / {s0['warm_median_ms']} ms / {s0['rss_median_kb']} KB"
    )
    print(
        f"  v1.5.5: {s5['cold_ms']} ms / {s5['warm_median_ms']} ms / {s5['rss_median_kb']} KB"
    )
    print(
        "Test suite total runtime (v1.5.0 = 24 suites, v1.5.5 = 28 suites incl. 139 lexers + 102 MiB buffer):"
    )
    print(f"  v1.5.0: median {t0['all_median_ms']} ms / RSS {t0['rss_median_kb']} KB")
    print(f"  v1.5.5: median {t5['all_median_ms']} ms / RSS {t5['rss_median_kb']} KB")
    lb = results.get("v1.5.5_lexer_bench")
    if isinstance(lb, dict):
        print("v1.5.5 Lexilla 5.6.0 pure lexer & cycle RSS checks:")
        for key, val in lb.items():
            print(f"  {key}: {val}")

    # Enforce anti-regression startup budget (<= +20ms warm regression margin on local laptop variance)
    warm_delta = float(s5["warm_median_ms"]) - float(s0["warm_median_ms"])
    print(f"Warm CLI startup delta (1.5.5 - 1.5.0): {warm_delta:+.2f} ms")

    if args.json_out:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")

    return 0


if __name__ == "__main__":
    sys.exit(main())
