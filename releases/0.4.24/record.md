# FTLC 0.4.24: scripted record

Facts that a script read from the source of tags `0.4.23` and `0.4.24` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.24` |
| Previous release | `0.4.23` |
| Tag commit | `2233c5577e30965c7735b2ea15bb3e5c34c0a0a5` |
| Commit time (UTC) | 2026-12-26T14:08:48Z |
| Published on GitHub (UTC) | 2026-12-26T14:10:23Z |
| Commit to publication | 1 min 35 s |
| Since the previous release's commit | 9 h 12 min |
| Since the previous release's publication | 9 h 12 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 243 | `03e496152f37d4a1` |
| `ftlc-a64-linux` | 20969168 | `c91b2f2d789e79cf` |
| `ftlc-a64-macos` | 21804928 | `ad6154a6b9c12f1a` |
| `ftlc-x64-linux` | 27301776 | `7244508f1d3121e2` |
| `latest.txt` | 7 | `4279271f5596d91a` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.24 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.23 0.4.24` (renames detected by git at its default similarity).

**58 files changed, 909 lines added, 223 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 20 | 468 | 72 |
| optimizer | src/ir/ | 5 | 90 | 16 |
| code-generators | src/arch/, src/backend/ | 3 | 20 | 8 |
| object-formats | src/os/ | 1 | 28 | 8 |
| driver | src/driver/ | 4 | 41 | 12 |
| support | src/support/ | 3 | 17 | 2 |
| library-cxx | src/rt/prelude/ | 13 | 110 | 80 |
| library-c-runtime | src/rt/ (other) | 3 | 122 | 17 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 4 | 9 | 4 |
| top-level | other files | 1 | 3 | 3 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/runtime/posix_more.c` | 110 | 17 |
| `src/front/sema_classes.cpp` | 72 | 4 |
| `src/front/sema_overload.cpp` | 55 | 11 |
| `src/rt/prelude/filesystem.hpp` | 42 | 19 |
| `src/front/preprocess.cpp` | 39 | 10 |
| `src/ir/inline.cpp` | 38 | 11 |
| `src/ir/lower.cpp` | 47 | 1 |
| `src/front/parse_decls.cpp` | 35 | 12 |
| `src/rt/prelude/array_optional.hpp` | 23 | 23 |
| `src/front/parser.cpp` | 43 | 1 |

<details><summary>Size of tag 0.4.24 by subsystem (340 files, 258117 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 97494 | 4744106 |
| optimizer | src/ir/ | 51 | 42654 | 1871629 |
| code-generators | src/arch/, src/backend/ | 25 | 20739 | 925966 |
| object-formats | src/os/ | 5 | 1831 | 80039 |
| driver | src/driver/ | 9 | 6731 | 311035 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5389 | 205712 |
| library-cxx | src/rt/prelude/ | 42 | 43350 | 2321875 |
| library-c-runtime | src/rt/ (other) | 39 | 29181 | 1335690 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 407 | 17981 |
| source-top | src/ (files) | 3 | 337 | 12864 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 826 | 42137 |
| github | .github/ | 3 | 199 | 9086 |
| top-level | other files | 3 | 80 | 3801 |
| **all** |  | 340 | 258117 | 12235107 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` (+3, -1 lines):

```diff
-    rvalue-reference-to-lvalue integer-complex incompatible-pointer-types
+    rvalue-reference-to-lvalue reorder-init-list constexpr-off-end
+    incomplete-parameter range-for-list-decay integer-complex
+    incompatible-pointer-types
```

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 230, 2: 89, 4: 1.

<details><summary>Same exit status, other first line of the error output (4)</summary>

```diff
-fPIC (exit status 0)
-
+ftlc: warning: -fPIC has no effect: FTLC's executables load at a fixed address
-fPIE (exit status 0)
-
+ftlc: warning: -fPIE has no effect: FTLC's executables load at a fixed address
-fpic (exit status 0)
-
+ftlc: warning: -fpic has no effect: FTLC's executables load at a fixed address
-fpie (exit status 0)
-
+ftlc: warning: -fpie has no effect: FTLC's executables load at a fixed address
```

</details>

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 99 entries in `accepted_f_options`, 232 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 42 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

- `-W` names, added (4): `constexpr-off-end`, `incomplete-parameter`, `range-for-list-decay`, `reorder-init-list`
- Table entries added (identifiers) (4): `ConstexprOffEnd`, `IncompleteParameter`, `RangeForListDecay`, `ReorderInitList`

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1640 different texts (error: 1265, note: 252, warning: 123) from 2005 calls, 1897 of them with a literal text.

<details><summary>Texts added (5)</summary>

```text
error: redefinition of '{}' as a different kind of entity: a namespace
warning: 'constexpr' call flows off the end of the function
warning: designator order for field '{}::{}' does not match declaration order in '{}'
warning: no conversion from '{}' to '{}': the braced list's elements decay to pointers
warning: parameter {} of '{}' has incomplete type '{}'
```

</details>

## Library

### Headers the compiler accepts

Source: the released x64-linux compilers. For each of 440 header names found in the source of any release (`data/record/probes/candidate-headers.txt`): whether `ftlc -E -P` of a file with only `#include <name>` exits with status 0, as C and as C++ (`-x c++`), and whether `__has_include(<name>)` is true.

|  | C | C++ |
| --- | ---: | ---: |
| `#include <name>` accepted | 284 | 400 |
| `__has_include(<name>)` true | 201 | 318 |

Controls: 18 made-up names (`zz-no-such-header.h` in each folder of the list, and `zz_no_such_header`) are asked too. Where a control is accepted, the compiler accepts any name in that folder, and the answer for a real name there says nothing about the header's content.

- `#include` as C: controls accepted (7): `arpa/zz-no-such-header.h`, `asm/zz-no-such-header.h`, `bits/zz-no-such-header.h`, `linux/zz-no-such-header.h`, `net/zz-no-such-header.h`, `netinet/zz-no-such-header.h`, `sys/zz-no-such-header.h`
- `#include` as C++: controls accepted (7): `arpa/zz-no-such-header.h`, `asm/zz-no-such-header.h`, `bits/zz-no-such-header.h`, `linux/zz-no-such-header.h`, `net/zz-no-such-header.h`, `netinet/zz-no-such-header.h`, `sys/zz-no-such-header.h`

Same answers as the previous release for every name.

### Header tables in the source

Source: `known_system_header` and `cxx_standard_header` in `src/front/preprocess.cpp`, and the names on the `//@section` lines of `src/rt/prelude/` (the headers a part of the C++ library text belongs to). The tables cover every target, not only x64-linux.

| Table | Names |
| --- | ---: |
| `known_system_header` | 201 |
| `cxx_standard_header` | 111 |
| `//@section` names | 147 |

No name was added or removed.

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2040 definitions, 1263 of them without a leading underscore.

No definition was added or removed.

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4676 | 2 | 0 |
| C library and runtime | 3343 | 3 | 0 |

- C++ library: new identifiers (2): `Elf64_Rel`, `slashes`
- C library and runtime: new identifiers (3): `comma`, `in6addr_any`, `in6addr_loopback`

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

Quoted in full from `docs/changes.md` of tag `0.4.24` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.24/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.24 (2026-12-26)**
>
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.23`.

### Documentation files

Source: `git diff -U0 0.4.23 0.4.24 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 4 | 0 |
| `docs/differences.md` | modified | 1 | 0 |
| `docs/install.md` | modified | 1 | 1 |
| `docs/targets.md` | modified | 3 | 3 |

`docs/changes.md` (+4, -0 lines):

```diff
+## 0.4.24 (2026-12-26)
+
+- Various bug fixes and performance improvements.
+
```

`docs/differences.md` (+1, -0 lines):

```diff
+- A core of the library needs no `#include`: `std::string`, `std::vector`, `std::function`, `uint32_t`, `size_t` (in C too) compile without their headers, which GCC and Clang reject. The rest (`std::map`, `std::optional` ...) needs its header.
```

`docs/install.md` (+1, -1 lines):

```diff
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.23: that version)
+ftlc upgrade   # the newest release (ftlc upgrade 0.4.24: that version)
```

`docs/targets.md` (+3, -3 lines):

```diff
-| arm64 Linux | experimental; built from `src/` | [a64-linux](targets/a64-linux.md) |
-| macOS (Apple silicon) | experimental; built from `src/` | [a64-macos](targets/a64-macos.md) |
-but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). To get one:
+| arm64 Linux | experimental; a released binary | [a64-linux](targets/a64-linux.md) |
+| macOS (Apple silicon) | experimental; a released binary | [a64-macos](targets/a64-macos.md) |
+but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). Windows and WebAssembly:
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (13 files in 3 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.23 0.4.24 -- .github/`, per file.

No file under `.github/` differs.
