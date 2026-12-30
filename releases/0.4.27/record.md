# FTLC 0.4.27: scripted record

Facts that a script read from the source of tags `0.4.26` and `0.4.27` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.27` |
| Previous release | `0.4.26` |
| Tag commit | `7e7f8b3c66b0788b1460b643a3eeab1c93bbea28` |
| Commit time (UTC) | 2026-12-27T09:05:36Z |
| Published on GitHub (UTC) | 2026-12-27T09:07:03Z |
| Commit to publication | 1 min 27 s |
| Since the previous release's commit | 6 h 20 min |
| Since the previous release's publication | 6 h 20 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 326 | `31bb3bf6667c42d8` |
| `ftlc-a64-linux` | 21107152 | `c4e30c8ee8398c10` |
| `ftlc-a64-macos` | 21938848 | `5a3a5b58e3c791cb` |
| `ftlc-x64-linux` | 27775760 | `651768f901372226` |
| `ftlc-x64-windows` | 27106816 | `89c207b01a69d71e` |
| `latest.txt` | 7 | `1c98727d2e1c0362` |

- Release files added (1): `ftlc-x64-windows`

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.27 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.26 0.4.27` (renames detected by git at its default similarity).

**26 files changed, 195 lines added, 50 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 7 | 46 | 16 |
| optimizer | src/ir/ | 3 | 11 | 7 |
| code-generators | src/arch/, src/backend/ | 3 | 6 | 2 |
| library-c-runtime | src/rt/ (other) | 6 | 115 | 16 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 4 | 11 | 4 |
| top-level | other files | 2 | 5 | 4 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/runtime/posix.c` | 33 | 8 |
| `src/rt/runtime/cstring.c` | 26 | 4 |
| `src/rt/runtime/malloc.c` | 27 | 2 |
| `src/rt/runtime/vector.c` | 24 | 0 |
| `src/front/parser.cpp` | 13 | 1 |
| `src/front/sema_funcptr.cpp` | 7 | 7 |
| `src/front/parse_stmts.cpp` | 8 | 2 |
| `src/front/parse_decls.cpp` | 5 | 3 |
| `src/front/parser_impl.h` | 7 | 1 |
| `src/ir/slp.cpp` | 5 | 3 |

<details><summary>Size of tag 0.4.27 by subsystem (340 files, 260202 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 98305 | 4791050 |
| optimizer | src/ir/ | 51 | 43061 | 1891525 |
| code-generators | src/arch/, src/backend/ | 25 | 21078 | 944124 |
| object-formats | src/os/ | 5 | 1831 | 80039 |
| driver | src/driver/ | 9 | 6759 | 312759 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5395 | 205874 |
| library-cxx | src/rt/prelude/ | 42 | 43521 | 2335994 |
| library-c-runtime | src/rt/ (other) | 39 | 29451 | 1345949 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 407 | 17981 |
| source-top | src/ (files) | 3 | 337 | 12864 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 878 | 45547 |
| github | .github/ | 3 | 199 | 9086 |
| top-level | other files | 3 | 81 | 3900 |
| **all** |  | 340 | 260202 | 12349878 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (179 lines, 87 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 234, 2: 85, 4: 1.

Every option spelling has the same exit status and first line as before.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 99 entries in `accepted_f_options`, 240 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 42 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1653 different texts (error: 1275, note: 252, warning: 126) from 2024 calls, 1913 of them with a literal text.

No text was added or removed.

## Library

### Headers the compiler accepts

Source: the released x64-linux compilers. For each of 440 header names found in the source of any release (`data/record/probes/candidate-headers.txt`): whether `ftlc -E -P` of a file with only `#include <name>` exits with status 0, as C and as C++ (`-x c++`), and whether `__has_include(<name>)` is true.

|  | C | C++ |
| --- | ---: | ---: |
| `#include <name>` accepted | 284 | 400 |
| `__has_include(<name>)` true | 204 | 321 |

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
| `//@section` names | 147 |

No name was added or removed.

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2057 definitions, 1267 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/runtime/cstring.c` |  |  | +4, -0 |
| `src/rt/runtime/malloc.c` |  |  | +4, -0 |
| `src/rt/runtime/string.c` |  |  | +1, -0 |
| `src/rt/runtime/vector.c` |  |  | +2, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4735 | 0 | 0 |
| C library and runtime | 3412 | 0 | 0 |

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 428 | 0 | 0 | 0 |
| C++ | 823 | 0 | 0 | 0 |

No difference.

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

No difference: 173 entries.

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 40 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.4.27` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.27/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.27 (2026-12-27)**
>
> - An executable for x64-windows.
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.26`.

### Documentation files

Source: `git diff -U0 0.4.26 0.4.27 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 5 | 0 |
| `docs/differences.md` | modified | 1 | 0 |
| `docs/install.md` | modified | 3 | 2 |
| `docs/targets.md` | modified | 2 | 2 |
| `readme.md` | modified | 1 | 1 |

`docs/changes.md` (+5, -0 lines):

```diff
+## 0.4.27 (2026-12-27)
+
+- An executable for x64-windows.
+- Various bug fixes and performance improvements.
+
```

`docs/differences.md` (+1, -0 lines):

```diff
+- A program that defines its own `malloc` and `free` gets the library's allocations through them too.
```

`docs/install.md` (+3, -2 lines):

```diff
-The release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux and macOS on Apple silicon. The
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.26: that version)
+The release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux, macOS on Apple silicon and x86-64 Windows. The
+irm https://ftlc.sh/install.ps1 | iex   # Windows (PowerShell): in %LOCALAPPDATA%\ftlc\bin
+ftlc upgrade   # the newest release (ftlc upgrade 0.4.27: that version)
```

`docs/targets.md` (+2, -2 lines):

```diff
-| Windows (x64) | experimental; built from `src/` | [x64-windows](targets/x64-windows.md) |
-but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). Windows and WebAssembly:
+| Windows (x64) | experimental; a released binary | [x64-windows](targets/x64-windows.md) |
+but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). WebAssembly:
```

`readme.md` (+1, -1 lines):

```diff
-This release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux and macOS on Apple silicon. On other machines, [build from source](docs/build.md).
+This release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux, macOS on Apple silicon and x86-64 Windows. On other machines, [build from source](docs/build.md).
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (13 files in 3 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.26 0.4.27 -- .github/`, per file.

No file under `.github/` differs.
