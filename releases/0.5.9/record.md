# FTLC 0.5.9: scripted record

Facts that a script read from the source of tags `0.5.8` and `0.5.9` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.9` |
| Previous release | `0.5.8` |
| Tag commit | `299d60406e75694077feeba827a2e2b1acdf859a` |
| Commit time (UTC) | 2026-12-30T23:28:10Z |
| Published on GitHub (UTC) | 2026-12-30T23:42:45Z |
| Commit to publication | 14 min 35 s |
| Since the previous release's commit | 4 h 41 min |
| Since the previous release's publication | 4 h 54 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `wasm32-wasi`, `wasm64-wasi`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 1014 | `c8b551603b33176c` |
| `ftl-ts-a64-linux` | 21954616 | `c1ca597002ec9ee2` |
| `ftl-ts-a64-macos` | 10249600 | `76c685ca5f1f5e48` |
| `ftl-ts-wasm32-wasi.wasm` | 11909378 | `43bb5365c6465586` |
| `ftl-ts-x64-linux` | 23724088 | `8453a4febe703f74` |
| `ftl-ts-x64-windows` | 10812928 | `2fe3c887bf760cf1` |
| `ftlc-0.5.9-src.tar.gz` | 5121171 | `89dede24cfcf4906` |
| `ftlc-a64-linux` | 23614208 | `bac7dfcc8ebd0121` |
| `ftlc-a64-macos` | 24526960 | `71eab335ec5b3bbb` |
| `ftlc-wasm32-wasi.wasm` | 25342269 | `fd3c5be06ee7ad08` |
| `ftlc-wasm64-wasi.wasm` | 24564912 | `a04b3b0297693697` |
| `ftlc-x64-linux` | 30397952 | `e80741b5bb7e77bc` |
| `ftlc-x64-windows` | 29506560 | `615cca9c5744792e` |
| `latest.txt` | 6 | `dcdecbc7866cc941` |

- Release files added (6): `ftl-ts-a64-linux`, `ftl-ts-a64-macos`, `ftl-ts-wasm32-wasi.wasm`, `ftl-ts-x64-linux`, `ftl-ts-x64-windows`, `ftlc-0.5.9-src.tar.gz`

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes/v0.5.9.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.9 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.8 0.5.9` (renames detected by git at its default similarity).

**201 files changed, 193581 lines added, 103 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| driver | src/driver/ | 2 | 562 | 90 |
| library-c-runtime | src/rt/ (other) | 1 | 9 | 2 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 4 | 49 | 2 |
| github | .github/ | 1 | 38 | 2 |
| top-level | other files | 192 | 192922 | 6 |

<details><summary>Files added (191)</summary>

```text
.gitattributes
docs/changes/v0.5.9.md
ts/LICENSE
ts/NOTICE.md
ts/docs/benchmarks.md
ts/docs/build.md
ts/docs/usage.md
ts/readme.md
ts/src/ast/ast.cpp
ts/src/ast/ast.h
ts/src/ast/diagnostic.cpp
ts/src/ast/fields.h
ts/src/ast/fwd.h
ts/src/ast/parse_options.cpp
ts/src/ast/places.cpp
ts/src/ast/precedence.cpp
ts/src/ast/symbol.cpp
ts/src/ast/utilities.cpp
ts/src/ast/vars.cpp
ts/src/binder/binder.cpp
ts/src/binder/binder.h
ts/src/binder/lazy.cpp
ts/src/binder/name_resolver.cpp
ts/src/checker/checker.cpp
ts/src/checker/checker.h
ts/src/checker/class.h
ts/src/checker/flow.cpp
ts/src/checker/helpers/checker.cpp
ts/src/checker/helpers/emit_support.cpp
ts/src/checker/helpers/flow.cpp
ts/src/checker/helpers/grammar_checks.cpp
ts/src/checker/helpers/inference.cpp
ts/src/checker/helpers/jsdoc.cpp
ts/src/checker/helpers/jsx.cpp
ts/src/checker/helpers/lib_check.cpp
ts/src/checker/helpers/mapper.cpp
ts/src/checker/helpers/printer.cpp
ts/src/checker/helpers/relater.cpp
ts/src/checker/helpers/sharing.cpp
ts/src/checker/helpers/symbol_accessibility.cpp
ts/src/checker/helpers/types.cpp
ts/src/checker/helpers/utilities.cpp
ts/src/checker/inference.cpp
ts/src/checker/mapper.cpp
ts/src/checker/members/checker.cpp
ts/src/checker/members/emit_support.cpp
ts/src/checker/members/flow.cpp
ts/src/checker/members/grammar_checks.cpp
ts/src/checker/members/inference.cpp
ts/src/checker/members/jsdoc.cpp
ts/src/checker/members/jsx.cpp
ts/src/checker/members/lib_check.cpp
ts/src/checker/members/mapper.cpp
ts/src/checker/members/printer.cpp
ts/src/checker/members/relater.cpp
ts/src/checker/members/sharing.cpp
ts/src/checker/members/symbol_accessibility.cpp
ts/src/checker/members/utilities.cpp
ts/src/checker/node_builder.cpp
ts/src/checker/node_copy.cpp
ts/src/checker/printer.cpp
ts/src/checker/pseudo_type_node_builder.cpp
ts/src/checker/relater.cpp
ts/src/checker/sharing.cpp
ts/src/checker/symbol_accessibility.cpp
ts/src/checker/types.cpp
ts/src/checker/utilities.cpp
ts/src/checker/vars.cpp
ts/src/cli/build.cpp
ts/src/cli/driver.cpp
ts/src/cli/main.cpp
ts/src/cli/saved.cpp
ts/src/cli/snapshot.cpp
ts/src/cli/watch.cpp
ts/src/collections/collections.h
ts/src/compiler/check_keys.cpp
ts/src/compiler/checker_pool.cpp
ts/src/compiler/compiler.h
ts/src/compiler/file_include.cpp
ts/src/compiler/file_loader.cpp
ts/src/compiler/files_parser.cpp
ts/src/compiler/include_processor.cpp
ts/src/compiler/processing_diagnostic.cpp
ts/src/compiler/program.cpp
ts/src/compiler/project_reference_file_mapper.cpp
ts/src/compiler/vars.cpp
ts/src/core/compiler_options.cpp
ts/src/core/core.cpp
ts/src/core/core.h
ts/src/core/vars.cpp
ts/src/declarations/check.cpp
ts/src/declarations/declarations.h
ts/src/declarations/errors.cpp
ts/src/diagnostics/diagnostic_writer.h
ts/src/diagnostics/diagnostics.cpp
ts/src/diagnostics/diagnostics.h
ts/src/diagnostics/locale.cpp
ts/src/diagnostics/messages.inc
ts/src/diagnostics/writer.cpp
ts/src/emit/classes.cpp
ts/src/emit/declarations.cpp
ts/src/emit/declarations.h
ts/src/emit/edits.cpp
ts/src/emit/edits.h
ts/src/emit/files.cpp
ts/src/emit/files.h
ts/src/emit/js.cpp
ts/src/emit/js.h
ts/src/emit/jsx.cpp
ts/src/emit/lower.cpp
ts/src/emit/modules.cpp
ts/src/evaluator/evaluator.cpp
ts/src/evaluator/evaluator.h
ts/src/jsnum/jsnum.cpp
ts/src/jsnum/jsnum.h
ts/src/jsnum/string.cpp
ts/src/lib/entities.txt
ts/src/lib/helpers.js
ts/src/lib/libs.txt
ts/src/lib/locales.txt
ts/src/lib/options.txt
ts/src/licenses/Go-LICENSE.txt
ts/src/licenses/TypeScript-LICENSE.txt
ts/src/licenses/TypeScript-NOTICE.txt
ts/src/licenses/Unicode-LICENSE.txt
ts/src/licenses/tsc-rs-LICENSE.txt
ts/src/licenses/tsrs-LICENSE.txt
ts/src/licenses/tsrs-NOTICE.txt
ts/src/module/module.h
ts/src/module/resolver.cpp
ts/src/module/util.cpp
ts/src/modulespecifiers/modulespecifiers.h
ts/src/modulespecifiers/preferences.cpp
ts/src/modulespecifiers/specifiers.cpp
ts/src/modulespecifiers/util.cpp
ts/src/outputpaths/outputpaths.cpp
ts/src/outputpaths/outputpaths.h
ts/src/packagejson/cache.cpp
ts/src/packagejson/packagejson.cpp
ts/src/packagejson/packagejson.h
ts/src/parser/class.h
ts/src/parser/helpers.cpp
ts/src/parser/members/jsdoc.cpp
ts/src/parser/members/parser.cpp
ts/src/parser/members/reparser.cpp
ts/src/parser/parse.cpp
ts/src/parser/parser.h
ts/src/parser/skim.cpp
ts/src/parser/utilities.cpp
ts/src/printer/printer.h
ts/src/printer/type_printer.cpp
ts/src/pseudochecker/lookup.cpp
ts/src/pseudochecker/pseudochecker.h
ts/src/rt/rt.cpp
ts/src/rt/rt.h
ts/src/rt/std.h
ts/src/scanner/regexp.cpp
ts/src/scanner/scanner.cpp
ts/src/scanner/scanner.h
ts/src/scanner/utilities.cpp
ts/src/scanner/vars.cpp
ts/src/semver/semver.h
ts/src/semver/version.cpp
ts/src/stringutil/stringutil.h
ts/src/stringutil/util.cpp
ts/src/stringutil/vars.cpp
ts/src/support/support.cpp
ts/src/support/support.h
ts/src/symlinks/known_symlinks.cpp
ts/src/symlinks/symlinks.h
ts/src/tools/layout.cpp
ts/src/tools/order.bin
ts/src/tsoptions/command_line_parser.cpp
ts/src/tsoptions/options.cpp
ts/src/tsoptions/parsed_command_line.cpp
ts/src/tsoptions/parsing_helpers.cpp
ts/src/tsoptions/show_config.cpp
ts/src/tsoptions/tsconfig_parsing.cpp
ts/src/tsoptions/tsoptions.h
ts/src/tsoptions/vars.cpp
ts/src/tspath/extension.cpp
ts/src/tspath/path.cpp
ts/src/tspath/rooted_path.cpp
ts/src/tspath/tspath.h
ts/src/tspath/vars.cpp
ts/src/unity.cpp
ts/src/version.h
ts/src/vfs/cached_vfs.h
ts/src/vfs/vfs.h
ts/src/vfs/vfs_match.cpp
ts/src/vfs/vfs_match.h
```

</details>

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `ts/src/lib/libs.txt` | 77019 | 0 |
| `ts/src/checker/members/checker.cpp` | 24529 | 0 |
| `ts/src/lib/locales.txt` | 18590 | 0 |
| `ts/src/parser/members/parser.cpp` | 5117 | 0 |
| `ts/src/ast/utilities.cpp` | 2625 | 0 |
| `ts/src/checker/node_builder.cpp` | 2534 | 0 |
| `ts/src/binder/binder.cpp` | 2357 | 0 |
| `ts/src/ast/ast.h` | 2273 | 0 |
| `ts/src/checker/members/flow.cpp` | 2213 | 0 |
| `ts/src/checker/members/relater.cpp` | 2084 | 0 |

<details><summary>Size of tag 0.5.9 by subsystem (574 files, 481688 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 51 | 105937 | 5224254 |
| optimizer | src/ir/ | 58 | 51919 | 2321760 |
| code-generators | src/arch/, src/backend/ | 33 | 25030 | 1157063 |
| object-formats | src/os/ | 6 | 2076 | 93344 |
| driver | src/driver/ | 9 | 7627 | 356258 |
| plugin-support | src/plugin/ | 10 | 4354 | 178476 |
| support | src/support/ | 16 | 5735 | 218667 |
| library-cxx | src/rt/prelude/ | 42 | 46179 | 2483923 |
| library-c-runtime | src/rt/ (other) | 41 | 30969 | 1417097 |
| training-programs | src/tools/train/ | 53 | 1430 | 47572 |
| build-tools | src/tools/ (other) | 3 | 452 | 19744 |
| source-top | src/ (files) | 3 | 355 | 13791 |
| plugins | plugins/ | 19 | 3922 | 165956 |
| docs | docs/ | 34 | 1234 | 74487 |
| github | .github/ | 3 | 241 | 11649 |
| top-level | other files | 193 | 194228 | 11004043 |
| **all** |  | 574 | 481688 | 24788084 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc --help` (+1, -0 lines):

```diff
+        ftlc install <tool>...        add a tool: ts (TypeScript, FTL TS)
```

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 248, 2: 71, 4: 1.

Every option spelling has the same exit status and first line as before.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 107 entries in `accepted_f_options`, 253 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 43 names read, 4 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1729 different texts (error: 1350, note: 252, warning: 127) from 2129 calls, 2012 of them with a literal text.

<details><summary>Texts added (24)</summary>

```text
error: %s has no %s for %s
error: %s has no %s for %s: ftlc and its tools are unchanged (`ftlc uninstall %s` first upgrades without it)
error: %s has no ftlc-%s/src/unity.cpp
error: %s has no source archive (%s): --from-source needs a release from 0.5.9 on
error: --from-source needs tar on PATH (to unpack %s)
error: building %s from source made no rtmemo.inc
error: building %s from source: `%s` failed (%s)
error: building %s from source: stage 2 built itself to different bytes (stage 3): not installed
error: building from source made no %s
error: cannot create a temporary directory in %s
error: cannot find the running compiler's file: %s; reinstall with
%s
error: cannot remove %s: %s
error: cannot replace %s: %s (%s of release %s in place; `ftlc install%s` installs the rest)
error: cannot write %s (a full disk?)
error: cannot write to %s: %s; reinstall without sudo:
%s
error: checksums.txt of %s is not a checksum list (two lines for %s)
error: is not available in the WebAssembly ftlc
error: is not available on Windows yet: see https://rysana.com/ftlc
error: no recipe to build %s from source
error: tar cannot unpack %s
error: the %s built from source does not run (%s --version)
error: the download of %s: its SHA-256 is %s, not %s as listed
error: the ftlc built from source says '%s', not ftlc %s
error: the source of %s has no ts/src/cli/main.cpp
```

</details>

<details><summary>Texts removed (5)</summary>

```text
error: %s has no ftlc for %s
error: cannot find the running compiler's file: ftlc is unchanged; reinstall with
%s
error: cannot write to %s: ftlc is unchanged; reinstall without sudo:
%s
error: the download's SHA-256 is %s, not %s as listed: ftlc is unchanged
error: the server returned an error for %s: ftlc is unchanged; try again later
```

</details>

## Library

### Headers the compiler accepts

Source: the released x64-linux compilers. For each of 440 header names found in the source of any release (`data/record/probes/candidate-headers.txt`): whether `ftlc -E -P` of a file with only `#include <name>` exits with status 0, as C and as C++ (`-x c++`), and whether `__has_include(<name>)` is true.

|  | C | C++ |
| --- | ---: | ---: |
| `#include <name>` accepted | 284 | 400 |
| `__has_include(<name>)` true | 227 | 344 |

Controls: 18 made-up names (`zz-no-such-header.h` in each folder of the list, and `zz_no_such_header`) are asked too. Where a control is accepted, the compiler accepts any name in that folder, and the answer for a real name there says nothing about the header's content.

- `#include` as C: controls accepted (7): `arpa/zz-no-such-header.h`, `asm/zz-no-such-header.h`, `bits/zz-no-such-header.h`, `linux/zz-no-such-header.h`, `net/zz-no-such-header.h`, `netinet/zz-no-such-header.h`, `sys/zz-no-such-header.h`
- `#include` as C++: controls accepted (7): `arpa/zz-no-such-header.h`, `asm/zz-no-such-header.h`, `bits/zz-no-such-header.h`, `linux/zz-no-such-header.h`, `net/zz-no-such-header.h`, `netinet/zz-no-such-header.h`, `sys/zz-no-such-header.h`

Same answers as the previous release for every name.

### Header tables in the source

Source: `known_system_header` and `cxx_standard_header` in `src/front/preprocess.cpp`, and the names on the `//@section` lines of `src/rt/prelude/` (the headers a part of the C++ library text belongs to). The tables cover every target, not only x64-linux.

| Table | Names |
| --- | ---: |
| `known_system_header` | 204 |
| `cxx_standard_header` | 111 |
| `//@section` names | 160 |

No name was added or removed.

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2203 definitions, 1387 of them without a leading underscore.

No definition was added or removed.

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4903 | 0 | 0 |
| C library and runtime | 3870 | 0 | 0 |

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 431 | 0 | 0 | 2 |
| C++ | 864 | 0 | 0 | 2 |

- C: value changed (2): `__FTLC_PATCHLEVEL__: 8 -> 9`, `__VERSION__: "ftlc 0.5.8" -> "ftlc 0.5.9"`
- C++: value changed (2): `__FTLC_PATCHLEVEL__: 8 -> 9`, `__VERSION__: "ftlc 0.5.8" -> "ftlc 0.5.9"`

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

No difference: 211 entries.

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 39 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes/v0.5.9.md` of tag `0.5.9` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.9/docs/changes/v0.5.9.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.9 (2026-12-30)**
>
> - `ftlc install ts` installs FTL TS (`ftl-ts`), a TypeScript compiler, beside ftlc; `ftlc upgrade` keeps installed tools at the compiler's version.
> - `--from-source` builds from the release's source instead of downloading: `ftlc install ts --from-source` builds the tool with the running ftlc, and `ftlc upgrade --from-source` builds the compiler, which must build itself to the same bytes, then the installed tools with it. Each release carries its source as `ftlc-<version>-src.tar.gz`, listed in `checksums.txt`.
> - The installer takes tools as arguments: `curl -fsSL https://ftlc.sh | bash -s -- ts`.
> - FTL TS 0.25.2 (`ftl-ts`) is in this repository under `ts/`: a TypeScript compiler in C++ that takes the place of `tsc`, built by FTLC in two seconds. Each release carries `ftl-ts-<target>` and the source archive `ftlc-<version>-src.tar.gz`, listed in `checksums.txt`.
> - macOS: a program that loads libraries no longer crashes when a thread the system or a library started ends after calling into the program.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.5.8`.

### Documentation files

Source: `git diff -U0 0.5.8 0.5.9 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes/v0.5.9.md` | added | 7 | 0 |
| `docs/command-line.md` | modified | 30 | 1 |
| `docs/install.md` | modified | 2 | 1 |
| `docs/start-here.md` | modified | 10 | 0 |
| `readme.md` | modified | 1 | 0 |

`docs/changes/v0.5.9.md` (+7, -0 lines):

```diff
+## 0.5.9 (2026-12-30)
+
+- `ftlc install ts` installs FTL TS (`ftl-ts`), a TypeScript compiler, beside ftlc; `ftlc upgrade` keeps installed tools at the compiler's version.
+- `--from-source` builds from the release's source instead of downloading: `ftlc install ts --from-source` builds the tool with the running ftlc, and `ftlc upgrade --from-source` builds the compiler, which must build itself to the same bytes, then the installed tools with it. Each release carries its source as `ftlc-<version>-src.tar.gz`, listed in `checksums.txt`.
+- The installer takes tools as arguments: `curl -fsSL https://ftlc.sh | bash -s -- ts`.
+- FTL TS 0.25.2 (`ftl-ts`) is in this repository under `ts/`: a TypeScript compiler in C++ that takes the place of `tsc`, built by FTLC in two seconds. Each release carries `ftl-ts-<target>` and the source archive `ftlc-<version>-src.tar.gz`, listed in `checksums.txt`.
+- macOS: a program that loads libraries no longer crashes when a thread the system or a library started ends after calling into the program.
```

<details><summary>`docs/command-line.md` (+30, -1 lines)</summary>

````diff
-ftlc upgrade [<version>] [--check] [--force]
+ftlc upgrade [<version>] [--check] [--force] [--from-source]
+ftlc install [<tool>...] [--from-source]
+ftlc uninstall <tool>...
+
+## Tools
+
+Tools ship in each FTLC release and are installed beside `ftlc`, in the same directory (`~/.ftlc/bin`):
+
+```sh
+ftlc install                    # list the tools, and which are installed
+ftlc install ts                 # FTL TS (ftl-ts), a TypeScript compiler and type checker
+ftlc uninstall ts
+```
+
+A tool is always the one of the running `ftlc`'s release: `ftlc install` does not look for a newer one, and
+`ftlc upgrade` brings every installed tool to the new version with the compiler. Each file is checked against the
+release's `checksums.txt` (its SHA-256) before anything is replaced, and all of them are downloaded and checked
+first: when a tool cannot be fetched, the compiler is not upgraded either, and the message names the tool. A
+release that has no build of an installed tool for this machine is not installed (`ftlc uninstall` the tool
+first). The installer installs tools after `ftlc`: `curl -fsSL https://ftlc.sh | bash -s -- ts`. On Windows,
+`ftlc install` is not available yet: the installer takes the tools
+(`& ([scriptblock]::Create((irm https://ftlc.sh/install.ps1))) ts`).
+
+`--from-source` builds instead of downloading: `ftlc install ts --from-source` builds the tool with the running
+`ftlc`, and `ftlc upgrade --from-source` builds the compiler as [build from source](build.md) says (it must build
+itself to the same bytes) and then the installed tools with it. The source is the release's
+`ftlc-<version>-src.tar.gz` (the public repository's files under `ftlc-<version>/`, all but `checksums.txt`, which
+lists it), checked like the binaries and unpacked with `tar`; releases from 0.5.9 on have it.
+On x86-64 Linux `ftlc upgrade --from-source` takes about 10 seconds and says whether the result has the released
+binary's bytes.
````

</details>

`docs/install.md` (+2, -1 lines):

```diff
-ftlc upgrade   # the newest release (ftlc upgrade 0.5.5: that version)
+ftlc upgrade   # the newest release (ftlc upgrade 0.5.5: that version), with the installed tools
+ftlc install ts   # a tool, beside ftlc (curl -fsSL https://ftlc.sh | bash -s -- ts: both at once)
```

`docs/start-here.md` (+10, -0 lines):

````diff
+## Tools
+
+Tools come with each release and are installed beside `ftlc`, at its version:
+
+```sh
+ftlc install ts   # FTL TS (ftl-ts): a TypeScript compiler and type checker
+```
+
+`ftlc install` lists them; `ftlc upgrade` upgrades them with the compiler. See [tools](command-line.md#tools).
+
````

`readme.md` (+1, -0 lines):

```diff
+- Tools: [FTL TS](ts/readme.md), a fast TypeScript compiler built with FTLC: `ftlc install ts`
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (53 files).

Plugins: no difference (19 files in 6 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.8 0.5.9 -- .github/`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `.github/workflows/release.yml` | modified | 38 | 2 |

<details><summary>`.github/workflows/release.yml` (+38, -2 lines)</summary>

```diff
-# none or it fails); FTLC must then build itself to the same bytes and match every SHA-256 in checksums.txt.
-            name=${name#\*} target=${name#ftlc-} target=${target%.exe} target=${target%.wasm}
+# none or it fails); FTLC must then build itself to the same bytes, then the tools (FTL TS, ts/), and match every
+# SHA-256 in checksums.txt.
+      # The source: the repository's files but checksums.txt (which lists this archive), each as a plain file (no
+      # time, owner or git data) under ftlc-<version>/, so that every checkout gives the same bytes.
+      - name: Source archive
+        run: |
+          mkdir -p dist
+          git ls-files -z | grep -zvx checksums.txt | LC_ALL=C sort -z \
+            | tar --null --no-recursion -T - --mtime=@0 --owner=0 --group=0 --numeric-owner --mode=u+rw,go+r,go-w \
+                --format=ustar --transform="flags=r;s|^|ftlc-$VERSION/|" -cf - \
+            | gzip -9n > "dist/ftlc-$VERSION-src.tar.gz"
+            name=${name#\*}
+            case $name in *.tar.gz) continue ;; ftlc-*) ;; *) continue ;; esac  # (the source's, the tools': their own steps)
+            target=${name#ftlc-} target=${target%.exe} target=${target%.wasm}
+      # The arm64 Linux FTL TS stores its lib files by running once, here under qemu (as the build of each: its memory).
+      - name: qemu
+        run: command -v qemu-aarch64-static > /dev/null || { sudo apt-get update -q && sudo apt-get install -y -q qemu-user-static; }
+      # FTL TS (ts/), as ts/docs/build.md says, by this release's compilers: stage 2 for x86-64 Linux (its code
+      # reordered, its lib files stored inside), the cross compilers above for the others (macOS, Windows and
+      # WebAssembly parse the lib files at each run).
+      - name: FTL TS
+        run: |
+          cd ts && mkdir -p build
+          ../build/stage2 -O3 src/tools/layout.cpp -o build/layout
+          while read -r sum name; do
+            name=${name#\*}
+            case $name in ftl-ts-*) ;; *) continue ;; esac
+            target=${name#ftl-ts-} target=${target%.wasm}
+            if [ "$target" = x64-linux ]; then cc=../build/stage2; else cc=../build/cross-$target; fi
+            "$cc" -w -O3 -Isrc src/cli/main.cpp -o "build/bare-$target"
+            case $target in
+              x64-linux)
+                build/layout apply "build/bare-$target" src/tools/order.bin build/moved
+                build/moved --embed-libs "../dist/$name" ;;
+              a64-linux) qemu-aarch64-static "build/bare-$target" --embed-libs "../dist/$name" ;;
+              *) cp "build/bare-$target" "../dist/$name" ;;
+            esac
+          done < ../checksums.txt
```

</details>
