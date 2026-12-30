# FTLC 0.5.3: scripted record

Facts that a script read from the source of tags `0.5.2` and `0.5.3` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.3` |
| Previous release | `0.5.2` |
| Tag commit | `48c7655ab593d9dcc4db158b709341d89e688f54` |
| Commit time (UTC) | 2026-12-28T22:09:05Z |
| Published on GitHub (UTC) | 2026-12-28T22:11:03Z |
| Commit to publication | 1 min 58 s |
| Since the previous release's commit | 2 h 16 min |
| Since the previous release's publication | 2 h 16 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 326 | `a0a36e0060d101a7` |
| `ftlc-a64-linux` | 22188064 | `9ad84a4dd2e6c5d1` |
| `ftlc-a64-macos` | 23129632 | `fd309602f9d802d6` |
| `ftlc-x64-linux` | 28792864 | `ac8ff1d2053de2fa` |
| `ftlc-x64-windows` | 28072960 | `513068eac8a794e8` |
| `latest.txt` | 6 | `27ecff1fcdaf65ab` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.3 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.2 0.5.3` (renames detected by git at its default similarity).

**36 files changed, 433 lines added, 125 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 15 | 264 | 88 |
| code-generators | src/arch/, src/backend/ | 1 | 4 | 2 |
| driver | src/driver/ | 1 | 2 | 0 |
| support | src/support/ | 1 | 10 | 1 |
| library-cxx | src/rt/prelude/ | 8 | 33 | 23 |
| library-c-runtime | src/rt/ (other) | 6 | 109 | 5 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 2 | 6 | 1 |
| top-level | other files | 1 | 4 | 4 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/front/parse_decls.cpp` | 54 | 24 |
| `src/rt/os/linux.c` | 73 | 0 |
| `src/front/sema_templates.cpp` | 50 | 20 |
| `src/front/preprocess.cpp` | 43 | 3 |
| `src/front/sema_classes.cpp` | 29 | 10 |
| `src/front/parser_impl.h` | 27 | 7 |
| `src/front/sema_overload.cpp` | 15 | 7 |
| `src/front/parse_stmts.cpp` | 11 | 8 |
| `src/rt/os/wasi.c` | 14 | 4 |
| `src/rt/prelude/sequences.hpp` | 8 | 8 |

<details><summary>Size of tag 0.5.3 by subsystem (361 files, 279330 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 102400 | 4998987 |
| optimizer | src/ir/ | 58 | 51334 | 2289842 |
| code-generators | src/arch/, src/backend/ | 33 | 24659 | 1134807 |
| object-formats | src/os/ | 5 | 1992 | 89095 |
| driver | src/driver/ | 9 | 6967 | 323333 |
| plugin-support | src/plugin/ | 10 | 4337 | 177263 |
| support | src/support/ | 16 | 5725 | 218195 |
| library-cxx | src/rt/prelude/ | 42 | 44359 | 2385996 |
| library-c-runtime | src/rt/ (other) | 39 | 30090 | 1386548 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 408 | 18090 |
| source-top | src/ (files) | 3 | 352 | 13608 |
| plugins | plugins/ | 19 | 3906 | 164806 |
| docs | docs/ | 17 | 1007 | 53810 |
| github | .github/ | 3 | 197 | 8827 |
| top-level | other files | 3 | 81 | 3939 |
| **all** |  | 361 | 279330 | 13317923 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (182 lines, 88 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 244, 2: 75, 4: 1.

Every option spelling has the same exit status and first line as before.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 104 entries in `accepted_f_options`, 247 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 43 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1684 different texts (error: 1306, note: 252, warning: 126) from 2069 calls, 1953 of them with a literal text.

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

2084 definitions, 1291 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/os/linux.c` | `close_range`, `fchmodat`, `getresgid`, `getresuid`, `mkdirat`, `mknod`, `mknodat`, `preadv`, `pwritev`, `renameat`, `renameat2`, `sched_getparam`, `sched_setparam`, `sendfile`, `splice`, `vmsplice` |  | +0, -0 |
| `src/rt/os/wasi.c` | `fchmodat`, `getresgid`, `getresuid`, `preadv`, `pwritev`, `sched_getparam`, `sched_setparam` |  | +0, -0 |
| `src/rt/runtime/posix.c` | `posix_spawn_file_actions_addclosefrom_np` |  | +0, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4772 | 0 | 0 |
| C library and runtime | 3439 | 16 | 0 |

<details><summary>C library and runtime: new identifiers (16)</summary>

```text
getresgid
getresuid
in_off
mknod
open_how
out_off
posix_spawn_file_actions_addclosefrom_np
preadv
pwritev
resolve
sched_getparam
sched_setparam
sendfile
splice
time_text
vmsplice
```

</details>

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

No difference: 39 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.5.3` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.3/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.3 (2026-12-28)**
>
> - More Linux library names: `close_range`, `mkdirat`, `fchmodat`, `preadv`, `pwritev`, `splice`, `sendfile`, `<linux/openat2.h>` and others.
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.5.2`.

### Documentation files

Source: `git diff -U0 0.5.2 0.5.3 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 5 | 0 |
| `docs/install.md` | modified | 1 | 1 |

`docs/changes.md` (+5, -0 lines):

```diff
+## 0.5.3 (2026-12-28)
+
+- More Linux library names: `close_range`, `mkdirat`, `fchmodat`, `preadv`, `pwritev`, `splice`, `sendfile`, `<linux/openat2.h>` and others.
+- Various bug fixes and performance improvements.
+
```

`docs/install.md` (+1, -1 lines):

```diff
-ftlc upgrade   # the newest release (ftlc upgrade 0.5.2: that version)
+ftlc upgrade   # the newest release (ftlc upgrade 0.5.3: that version)
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (19 files in 6 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.2 0.5.3 -- .github/`, per file.

No file under `.github/` differs.
