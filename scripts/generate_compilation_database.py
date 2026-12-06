#!/usr/bin/env python3
"""
Generate compile_commands.json for SonarQube, SonarLint, Clangd, and C/C++ extensions.
Scans src/ and tests/ for C, C++, Objective-C++, and header files.
Decomposed into modular functions with cognitive complexity < 10.
"""

import json
import shlex
from pathlib import Path
from typing import Any

CPM_CACHE_DIR = ".cpm-cache"
CLANGXX_PATH = "/usr/local/opt/llvm/bin/clang++"


QT_MACOS_LIB = "/Users/alsyundawy/Qt/6.12.0/macos/lib"
QT_MACOS_INCLUDE = "/Users/alsyundawy/Qt/6.12.0/macos/include"
MACOS_SDK_PATH = "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk"


def get_framework_dirs() -> list[str]:
    """Return framework search paths."""
    return [d for d in (QT_MACOS_LIB,) if Path(d).exists()]


def get_include_dirs(root: Path) -> list[str]:
    """Return all project and dependency include paths."""
    dirs = [
        str(root / "src"),
        str(root / "src" / "decorators"),
        str(root / "src" / "dialogs"),
        str(root / "src" / "docks"),
        str(root / "src" / "features"),
        str(root / "src" / "utils"),
        str(root / "src" / "widgets"),
        str(root / "build" / "generated"),
        str(root / "build" / "src" / "SparkNotePad_autogen" / "include"),
        str(root / "build" / "tests" / "SparkNotePadTests_autogen" / "include"),
        str(root / CPM_CACHE_DIR / "ads" / "fb9d" / "src"),
        str(root / "build" / "_deps" / "ads-build" / "src"),
        str(root / CPM_CACHE_DIR / "qsimpleupdater" / "531e" / "include"),
        str(root / CPM_CACHE_DIR / "qsimpleupdater" / "531e" / "src"),
        str(root / CPM_CACHE_DIR / "singleapplication" / "d282"),
        str(root / CPM_CACHE_DIR / "editorconfig_core_qt" / "87f1"),
        str(root / "thirdparty" / "scintilla" / "include"),
        str(root / "thirdparty" / "scintilla" / "src"),
        str(root / "thirdparty" / "scintilla" / "qt" / "ScintillaEditBase"),
        str(root / "thirdparty" / "scintilla" / "qt" / "ScintillaEdit"),
        str(root / "thirdparty" / "lexilla" / "include"),
        str(root / "thirdparty" / "lexilla" / "access"),
        str(root / "thirdparty" / "lexilla" / "lexlib"),
        str(root / "thirdparty" / "lua" / "src"),
        str(root / "thirdparty" / "uchardet" / "src"),
        str(root / "tests"),
        "/usr/local/opt/openssl@3/include",
        # Qt system headers and includes
        QT_MACOS_INCLUDE,
        f"{QT_MACOS_INCLUDE}/QtCore",
        f"{QT_MACOS_INCLUDE}/QtGui",
        f"{QT_MACOS_INCLUDE}/QtWidgets",
        f"{QT_MACOS_INCLUDE}/QtNetwork",
        f"{QT_MACOS_INCLUDE}/QtPrintSupport",
        f"{QT_MACOS_INCLUDE}/QtCore5Compat",
        f"{QT_MACOS_INCLUDE}/QtTest",
        f"{QT_MACOS_INCLUDE}/QtSvg",
        f"{QT_MACOS_INCLUDE}/QtSvgWidgets",
        # Qt system framework headers
        f"{QT_MACOS_LIB}/QtCore.framework/Headers",
        f"{QT_MACOS_LIB}/QtGui.framework/Headers",
        f"{QT_MACOS_LIB}/QtWidgets.framework/Headers",
        f"{QT_MACOS_LIB}/QtNetwork.framework/Headers",
        f"{QT_MACOS_LIB}/QtPrintSupport.framework/Headers",
        f"{QT_MACOS_LIB}/QtCore5Compat.framework/Headers",
        f"{QT_MACOS_LIB}/QtTest.framework/Headers",
        f"{QT_MACOS_LIB}/QtSvg.framework/Headers",
        f"{QT_MACOS_LIB}/QtSvgWidgets.framework/Headers",
    ]
    return [d for d in dirs if Path(d).exists()]


def get_project_version() -> str:
    """Read authoritative semantic version from root VERSION file."""
    version_file = Path(__file__).resolve().parent.parent / "VERSION"
    if version_file.exists():
        return version_file.read_text(encoding="utf-8").strip()
    return "1.5.5"


def get_base_defines() -> list[str]:
    """Return common preprocessor defines."""
    app_ver = get_project_version()
    return [
        f'-DAPP_VERSION="{app_ver}"',
        '-DAPP_DISTRIBUTION="Source"',
        '-DAPP_COPYRIGHT="Copyright 2019-2026 Justin Dailey & SparkNotePad Contributors"',
        '-DAPP_COPYRIGHT_BUILDER="Copyright 2026 HARRY DS ALSYUNDAWY (SparkNotePad Maintainer)"',
        "-DSCI_OWNREGEX",
        "-DADS_STATIC",
        "-DQSIMPLEUPDATER_STATIC",
        "-DQAPPLICATION_CLASS=QApplication",
        "-DQT_CORE_LIB",
        "-DQT_GUI_LIB",
        "-DQT_WIDGETS_LIB",
        "-DQT_NETWORK_LIB",
        "-DQT_PRINTSUPPORT_LIB",
        "-DQT_CORE5COMPAT_LIB",
        "-DSCINTILLA_QT=1",
        "-DSCI_LEXER=1",
        "-D_CRT_SECURE_NO_DEPRECATE=1",
    ]


def collect_source_files(search_paths: list[Path]) -> list[Path]:
    """Find all C++, C, Objective-C++, and header files."""
    valid_exts = {".cpp", ".c", ".mm", ".h", ".hpp"}
    files: list[Path] = []
    for sp in search_paths:
        if sp.exists():
            for p in sp.rglob("*"):
                if p.is_file() and p.suffix in valid_exts:
                    files.append(p)
    files.sort()
    return files


def determine_compiler_and_flags(suffix: str) -> tuple[str, list[str]]:
    """Select compiler and standard flags based on file extension."""
    if suffix == ".c":
        return "/usr/bin/clang", ["-std=c17"]
    if suffix == ".mm":
        return CLANGXX_PATH, ["-std=c++20", "-x", "objective-c++"]
    if suffix in {".h", ".hpp"}:
        return CLANGXX_PATH, ["-std=c++20", "-x", "c++-header"]
    return CLANGXX_PATH, ["-std=c++20"]


def build_compile_entry(
    sf: Path,
    root: Path,
    inc_flags: list[str],
    fw_flags: list[str],
    base_defines: list[str],
) -> dict[str, Any]:
    """Generate a single compile command dictionary."""
    rel_path = sf.relative_to(root)
    compiler, std_flags = determine_compiler_and_flags(sf.suffix)

    defines = list(base_defines)
    if "tests" in rel_path.parts:
        defines.extend(["-DUNIT_TESTING=1", "-DQT_TESTLIB_LIB"])

    cmd_parts = [
        compiler,
        *std_flags,
        "-isystem",
        "/usr/local/opt/llvm/include/c++/v1",
        "-isysroot",
        MACOS_SDK_PATH,
        *fw_flags,
        *defines,
        *inc_flags,
        "-c",
        str(rel_path),
        "-o",
        f"build/{rel_path.stem}.o",
    ]

    return {
        "directory": str(root),
        "command": shlex.join(cmd_parts),
        "arguments": cmd_parts,
        "file": str(sf),
    }


def write_database(entries: list[dict[str, Any]], build_dir: Path, root: Path) -> None:
    """Save compile_commands.json to build/ and maintain root symlink."""
    out_file = build_dir / "compile_commands.json"
    with open(out_file, "w", encoding="utf-8") as f:
        json.dump(entries, f, indent=2)

    root_symlink = root / "compile_commands.json"
    try:
        if root_symlink.is_symlink() or root_symlink.exists():
            root_symlink.unlink()
        root_symlink.symlink_to("build/compile_commands.json")
    except OSError:
        with open(root_symlink, "w", encoding="utf-8") as f:
            json.dump(entries, f, indent=2)


def _extract_header_flags(donor_command: str) -> list[str]:
    """Extract compiler, define, and include flags from a CMake command line."""
    tokens = shlex.split(donor_command)
    flags: list[str] = []
    skip_next = False
    for token in tokens:
        if skip_next:
            skip_next = False
            continue
        if token in {"-c", "-o", "-MF", "-MT", "-MQ"}:
            skip_next = True
            continue
        flags.append(token)
    return flags


def _find_cmake_donor(
    entries: list[dict[str, Any]], root: Path
) -> dict[str, Any] | None:
    """Return a non-autogen CMake entry under src/ to use as a flag donor."""
    src_prefix = str(root / "src")
    for entry in entries:
        file_path = str(entry.get("file", ""))
        output_path = str(entry.get("output", ""))
        if (
            file_path.startswith(src_prefix)
            and "_autogen" not in file_path
            and "CMakeFiles/" in output_path
            and file_path.endswith(".cpp")
        ):
            return entry
    return None


def _build_header_entry_from_donor(
    header: Path,
    base_flags: list[str],
    directory: str,
    in_tests: bool,
) -> dict[str, Any]:
    """Build a compile_commands entry for a header using CMake donor flags."""
    cmd_parts = [base_flags[0], "-x", "c++-header", *base_flags[1:]]
    if in_tests:
        cmd_parts.extend(["-DUNIT_TESTING=1", "-DQT_TESTLIB_LIB"])
    cmd_parts.extend(
        ["-Wno-pragma-once-outside-header", "-fsyntax-only", "-c", str(header)]
    )
    return {
        "directory": directory,
        "command": shlex.join(cmd_parts),
        "arguments": cmd_parts,
        "file": str(header),
    }


def _try_enrich_cmake_database(
    out_file: Path,
    build_dir: Path,
    root: Path,
) -> int | None:
    """Preserve CMake entries in compile_commands.json and append headers."""
    if not out_file.exists() or out_file.stat().st_size == 0:
        return None
    try:
        loaded = json.loads(out_file.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None
    if not isinstance(loaded, list):
        return None

    header_suffixes = {".h", ".hpp", ".hh", ".hxx"}
    non_headers = [
        entry
        for entry in loaded
        if isinstance(entry, dict)
        and Path(str(entry.get("file", ""))).suffix.lower() not in header_suffixes
    ]
    donor = _find_cmake_donor(non_headers, root)
    if donor is None or "command" not in donor:
        return None

    base_flags = _extract_header_flags(str(donor["command"]))
    if not base_flags:
        return None

    directory = str(donor.get("directory", root))
    present_files = {
        str(Path(str(entry["file"])).resolve())
        for entry in non_headers
        if entry.get("file")
    }
    headers = [
        sf
        for sf in collect_source_files([root / "src", root / "tests"])
        if sf.suffix.lower() in header_suffixes
        and str(sf.resolve()) not in present_files
    ]
    header_entries = [
        _build_header_entry_from_donor(
            header,
            base_flags,
            directory,
            "tests" in header.relative_to(root).parts,
        )
        for header in headers
    ]
    merged = non_headers + header_entries
    write_database(merged, build_dir, root)
    return len(merged)


def main() -> None:
    """Orchestrate compilation database generation or CMake enrichment."""
    root = Path(__file__).resolve().parent.parent
    build_dir = root / "build"
    build_dir.mkdir(parents=True, exist_ok=True)
    out_file = build_dir / "compile_commands.json"

    enriched_count = _try_enrich_cmake_database(out_file, build_dir, root)
    if enriched_count is not None:
        print(
            f"Enriched CMake compilation database with {enriched_count} entries at {out_file}"
        )
        return

    include_dirs = get_include_dirs(root)
    inc_flags = [f"-I{inc}" for inc in include_dirs]
    framework_dirs = get_framework_dirs()
    fw_flags: list[str] = []
    for fw in framework_dirs:
        fw_flags.extend(["-iframework", fw])
    base_defines = get_base_defines()

    source_files = collect_source_files([root / "src", root / "tests"])
    entries = [
        build_compile_entry(sf, root, inc_flags, fw_flags, base_defines)
        for sf in source_files
    ]

    write_database(entries, build_dir, root)
    print(f"Generated compilation database with {len(entries)} entries at {out_file}")


if __name__ == "__main__":
    main()
