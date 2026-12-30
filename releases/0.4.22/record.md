# FTLC 0.4.22: scripted record

Facts that a script read from the source of tag `0.4.22` of [FTLC](https://github.com/rysana-os/ftlc) and from the released x64-linux compiler. This is the first release, so there is nothing to compare with: the page gives its facts and totals.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.22` |
| Previous release | none |
| Tag commit | `893228e152b5d07f2c332c97dc4b883b947287a6` |
| Commit time (UTC) | 2026-12-25T19:14:59Z |
| Published on GitHub (UTC) | 2026-12-25T19:19:34Z |
| Commit to publication | 4 min 35 s |
| Targets with a binary | `x64-linux` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 81 | `f6fdf502bad620f1` |
| `ftlc-x64-linux` | 27251856 | `6258f30b33cdbe2e` |
| `latest.txt` | 7 | `3090ddf7b61b1cb5` |

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.22 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size

Source: the files of tag `0.4.22`.

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 97089 | 4721716 |
| optimizer | src/ir/ | 51 | 42583 | 1867470 |
| code-generators | src/arch/, src/backend/ | 25 | 20714 | 924608 |
| object-formats | src/os/ | 5 | 1811 | 79267 |
| driver | src/driver/ | 9 | 6666 | 306670 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5367 | 204569 |
| library-cxx | src/rt/prelude/ | 42 | 43266 | 2317773 |
| library-c-runtime | src/rt/ (other) | 39 | 29064 | 1331454 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 405 | 18012 |
| source-top | src/ (files) | 3 | 331 | 12322 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 809 | 40943 |
| github | .github/ | 3 | 191 | 8556 |
| top-level | other files | 3 | 78 | 3502 |
| **all** |  | 340 | 257273 | 12190048 |

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` prints 177 lines and names 87 options and 12 environment variables in its first column.

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 230, 2: 89, 4: 1.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

`accepted_f_options` has 99 entries; the driver has 232 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

42 names are read, 0 more are mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

75 entries, 74 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1634 different texts (error: 1263, note: 252, warning: 119) from 1996 calls, 1888 of them with a literal text.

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

### Header tables in the source

Source: `known_system_header` and `cxx_standard_header` in `src/front/preprocess.cpp`, and the names on the `//@section` lines of `src/rt/prelude/` (the headers a part of the C++ library text belongs to). The tables cover every target, not only x64-linux.

| Table | Names |
| --- | ---: |
| `known_system_header` | 201 |
| `cxx_standard_header` | 111 |
| `//@section` names | 147 |

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2040 definitions, 1263 of them without a leading underscore.

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime). Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers |
| --- | ---: |
| C++ library (`src/rt/prelude/`) | 4667 |
| C library and runtime | 3340 |

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros |
| --- | ---: |
| C | 428 |
| C++ | 823 |

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

173 entries.

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

40 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.4.22` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.22/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.22 (2026-12-25)**
>
> The first release.
>
> - A C23 and C++23 compiler with its own C and C++ libraries, in one static binary.
> - C23 with GNU extensions by default; C99, C11 and C17 with `-std=`. C++23; older `-std=c++` values compile as
>   C++23.
> - x86-64 Linux; arm64 Linux, macOS, Windows and WebAssembly (WASI) are experimental and built from source.
>
> News and later releases: https://rysana.com/ftlc/news

The section names no issue number.

### Documentation files

Source: the files of tag `0.4.22`.

<details><summary>Files (18)</summary>

```text
docs/agents.md
docs/apache-2.0.txt
docs/build.md
docs/changes.md
docs/command-line.md
docs/diagnostics.md
docs/differences.md
docs/install.md
docs/library.md
docs/plugins.md
docs/start-here.md
docs/targets.md
docs/targets/a64-linux.md
docs/targets/a64-macos.md
docs/targets/wasm.md
docs/targets/x64-linux.md
docs/targets/x64-windows.md
readme.md
```

</details>

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

51 training programs; 13 plugin files in 3 folders (`data`, `regex`, `sql`).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: the files of tag `0.4.22`.

- Files (3): `.github/ISSUE_TEMPLATE/bug.md`, `.github/ISSUE_TEMPLATE/config.yml`, `.github/workflows/release.yml`
