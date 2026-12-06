# Third-Party License & Provenance Audit — SparkNotePad v1.5.5

**Application License:** GNU General Public License v3.0 or later (`GPL-3.0-or-later`, see root [LICENSE](../LICENSE))

Every third-party dependency bundled or linked by SparkNotePad v1.5.5 has been verified directly against its license file present in this repository tree and confirmed compatible with distribution under `GPL-3.0-or-later`:

| Component                          | Version / Pin                        | Provenance / Location                          | Verified License                                 | Link Type                             | Compatibility Notes                         |
| ---------------------------------- | ------------------------------------ | ---------------------------------------------- | ------------------------------------------------ | ------------------------------------- | ------------------------------------------- |
| Scintilla                          | `5.7.0`                              | `thirdparty/scintilla/License.txt`             | `HPND`                                           | Static (`libscintilla.a`)             | Permissive; GPL-3.0 compatible              |
| Lexilla                            | `5.6.0`                              | `thirdparty/lexilla/License.txt`               | `HPND`                                           | Static (`liblexilla.a`)               | Permissive; GPL-3.0 compatible              |
| Lua                                | `5.5.1` (upstream patches #1–#4)     | `thirdparty/lua/src/lua.h`                     | `MIT`                                            | Static (`liblua.a`)                   | Permissive; GPL-3.0 compatible              |
| uchardet                           | Vendored                             | `thirdparty/uchardet/COPYING`                  | `MPL-1.1` / `GPL-2.0+` / `LGPL-2.1+` tri-license | Static (`libuchardet.a`)              | Explicitly tri-licensed; GPL-3.0 compatible |
| Qt-Advanced-Docking-System (`ads`) | `v5.1.1`                             | `.cpm-cache/ads/fb9d/LICENSE`                  | `LGPL-2.1`                                       | Static (`libqtadvanceddocking-qt6.a`) | GPL-3.0 compatible (`BUILD_STATIC ON`)      |
| `QSimpleUpdater`                   | `c5c136c0f79c...`                    | `.cpm-cache/qsimpleupdater/531e/LICENSE.md`    | `MIT`                                            | Static (`libQSimpleUpdater.a`)        | Permissive; GPL-3.0 compatible              |
| `SingleApplication`                | `v3.5.6`                             | `.cpm-cache/singleapplication/d282/LICENSE`    | `MIT`                                            | Static (`libSingleApplication.a`)     | Permissive; GPL-3.0 compatible              |
| `editorconfig-core-qt`             | `ab62f0554abf...`                    | `.cpm-cache/editorconfig_core_qt/87f1/LICENSE` | `MIT`                                            | Static (`libeditorconfig-core-qt.a`)  | Permissive; GPL-3.0 compatible              |
| Qt Framework (`Qt6`)               | `6.12.0`                             | System Qt installation                         | `LGPL-3.0-only`                                  | Dynamic (`.framework` / `.so`)        | Dynamically linked standard Qt 6 frameworks |
| OpenSSL (`libcrypto`)              | `4.1.1` (LibreSSL / OpenSSL 3.x ABI) | System / Homebrew library                      | `Apache-2.0`                                     | Static / Dynamic                      | GPL-3.0 compatible (`Apache-2.0`)           |

## Language Profile Attribution Policy

All Lexilla `5.6.0` language profiles (`src/languages/*.lua`) derive their style tokens, keyword descriptors, and provenance metadata exclusively from:

- Upstream Lexilla `5.6.0` lexers in `thirdparty/lexilla/lexers/*.cxx` and headers in `thirdparty/lexilla/include/SciLexer.h` (`HPND`, Neil Hodgson & contributors).
- SparkNotePad's own pre-existing `v1.5.0` Lua language definitions (`GPL-3.0-or-later`).
- **Zero** definitions or code are copied from GPL-incompatible or unverified external projects.
