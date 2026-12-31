# SparkNotePad v1.6.5 Release Notes

**Release Date:** 2027-01-01  
**Core Engines:** Scintilla `5.7.0` · Lexilla `5.6.0` · Lua `5.5.1` (patched) · Qt `6.2–6.12` (C++20)

## Summary

SparkNotePad **v1.6.5** delivers a full Qt handler, security, performance, and dead-code audit across the repository, closing incomplete handlers, hardening cryptography/networking/sandboxing, removing unreferenced duplicate modules, and aligning all manifests and documentation to `1.6.5`.

## Key Improvements

- **CryptoManager (`CWE-327`, `CWE-316`)**: Replaced non-macOS lookup-table `PortableAes` with OpenSSL `EVP_aes_256_cbc()` (preserving manual PKCS#7 padding and byte-for-byte container compatibility), moved `KeyScopeGuard` ahead of `deriveKeys()`, and cleansed `passBytes` / `padded` buffers on every exit path.
- **LocalMcpServer Hardening**: Replaced hardcoded `"1.6.0"` with `APP_VERSION`, prevented `bodyOffset + parsed` integer overflow (`CWE-190`), capped concurrent connections (`16`, `CWE-400`), rejected unsupported HTTP methods (`405`) and chunked encoding (`501`), and handled MCP `notifications/*` (`202 Accepted`).
- **MarkdownBrowser & Update Security**: Blocked SVG `<!ENTITY` / deep XML bombs (`CVE-2026-6210` / `CVE-2026-105925`), capped raster decoding (`<= 8192px`, `CWE-409`), blocked link-local SSRF targets (`169.254.0.0/16`, `fe80::`, `0.0.0.0`, `::`), enforced `https://` + `NetworkSecurityPolicy::isSafeUriScheme()` in `ReleaseManager` / `UpdateDialog`, and HTML-escaped RichText labels.
- **Sandboxing & OS Guards**: Sandboxed Linux/FreeBSD `JsEvaluator` via `node:vm` with timeout and `--` separator (`CWE-94`), blocked macOS `.app` bundles and symlink executables in `file://` URI validation, stripped AppleScript control chars in `ExternalToolManager::openTerminal`, skipped symlinks in `.sparkbundle` export (`CWE-59`), and guarded `MacServicesHandler.mm` GCD blocks (`QPointer`) and `nil` `NSString`.
- **Completed Handlers, Performance & Cleanup**: Implemented persistent macro shortcuts (`QSettings` `"MacroShortcuts"` with `QUrl::toPercentEncoding` INI-safe keys), duplicate-name checks, `MacroManager` destructor leak fix, HTML-escaped delete confirmations, `QPointer<MainWindow>` in `PreferencesDialog`, `O(N)` incremental multiline indexing in `FindInFilesEngine`, reverse-order multi-caret edits in `ColumnEditorDialog`, byte-verified cache refresh in `DocumentationManager`, query-aware Rust/Python doc searches, removed unreferenced modules (`InlineMathEvaluator.{h,cpp}`, `ScrollbarNavigationMarkers.{h,cpp}`, `EditorSelectionIterator.h`), deduplicated CMake/include entries, updated `HtmlConverter.cpp` title to `SparkNotePad`, fixed 4 broken links in `wiki/_Sidebar.md`, and updated `AboutDialog` wording.
- **Second-Pass Audit Hardening**: Fixed `LexErlang.cxx` `radix_digits` UBSan signed integer overflow (`CWE-190`, `thirdparty/PATCHES.md`), hardened `MarkdownBrowser` with zero-allocation case-insensitive `<!entity` checks, IPv4-mapped IPv6 link-local blocking, and `QNetworkReply::redirected` SSRF checks, added `CryptoManager` `plaintext.size()` overflow guards and `decrypted` buffer cleansing (`CWE-316`), and added a 10-second idle disconnect timer per `LocalMcpServer` client socket.

## Verification Status

See [CHANGELOG.md](../CHANGELOG.md), [DOCNOTE.md](../DOCNOTE.md), and CI workflow `.github/workflows/build.yml` (`verify-gates`, `verify-sanitizers-fuzz`, `freebsd-ci`, and macOS DMG packaging).
