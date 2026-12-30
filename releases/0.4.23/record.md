# FTLC 0.4.23: scripted record

Facts that a script read from the source of tags `0.4.22` and `0.4.23` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.23` |
| Previous release | `0.4.22` |
| Tag commit | `7e83658721a3a8f8b9e15603f3093cfc84bf8e0a` |
| Commit time (UTC) | 2026-12-26T04:56:21Z |
| Published on GitHub (UTC) | 2026-12-26T04:57:51Z |
| Commit to publication | 1 min 30 s |
| Since the previous release's commit | 9 h 41 min |
| Since the previous release's publication | 9 h 38 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 243 | `8e251210e1c75d45` |
| `ftlc-a64-linux` | 20924304 | `eaae4cc88da279d7` |
| `ftlc-a64-macos` | 21754480 | `88cfb2dabbf52027` |
| `ftlc-x64-linux` | 27263504 | `d96ce0133e300e34` |
| `latest.txt` | 7 | `1ece31542d46b34b` |

- Release files added (2): `ftlc-a64-linux`, `ftlc-a64-macos`

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.23 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.22 0.4.23` (renames detected by git at its default similarity).

**55 files changed, 365 lines added, 207 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 20 | 115 | 106 |
| optimizer | src/ir/ | 5 | 5 | 8 |
| code-generators | src/arch/, src/backend/ | 2 | 13 | 0 |
| driver | src/driver/ | 6 | 63 | 27 |
| support | src/support/ | 3 | 9 | 2 |
| library-cxx | src/rt/prelude/ | 1 | 71 | 17 |
| library-c-runtime | src/rt/ (other) | 5 | 28 | 16 |
| build-tools | src/tools/ (other) | 2 | 16 | 14 |
| source-top | src/ (files) | 2 | 7 | 1 |
| docs | docs/ | 6 | 19 | 7 |
| github | .github/ | 1 | 12 | 4 |
| top-level | other files | 2 | 7 | 5 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/prelude/random.hpp` | 71 | 17 |
| `src/front/libimage.cpp` | 23 | 31 |
| `src/driver/main.cpp` | 32 | 8 |
| `src/front/parse_exprs.cpp` | 15 | 9 |
| `src/tools/embed.h` | 13 | 11 |
| `src/front/sema_templates.cpp` | 13 | 9 |
| `src/rt/runtime/cstring.c` | 17 | 3 |
| `src/driver/upgrade.cpp` | 16 | 3 |
| `.github/workflows/release.yml` | 12 | 4 |
| `src/front/sema_deduce.cpp` | 10 | 6 |

<details><summary>Size of tag 0.4.23 by subsystem (340 files, 257431 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 97098 | 4722054 |
| optimizer | src/ir/ | 51 | 42580 | 1867684 |
| code-generators | src/arch/, src/backend/ | 25 | 20727 | 925151 |
| object-formats | src/os/ | 5 | 1811 | 79267 |
| driver | src/driver/ | 9 | 6702 | 308447 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5374 | 205051 |
| library-cxx | src/rt/prelude/ | 42 | 43320 | 2320483 |
| library-c-runtime | src/rt/ (other) | 39 | 29076 | 1332181 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 407 | 17981 |
| source-top | src/ (files) | 3 | 337 | 12864 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 821 | 41805 |
| github | .github/ | 3 | 199 | 9086 |
| top-level | other files | 3 | 80 | 3801 |
| **all** |  | 340 | 257431 | 12199041 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (177 lines, 87 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 230, 2: 89, 4: 1.

Every option spelling has the same exit status and first line as before.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 99 entries in `accepted_f_options`, 232 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 42 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 75 entries, 74 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1635 different texts (error: 1264, note: 252, warning: 119) from 1998 calls, 1890 of them with a literal text.

<details><summary>Texts added (2)</summary>

```text
error: internal: '{}' is not a local of '{}'
error: internal: match_partial's pre-filter rejected a match
```

</details>

<details><summary>Texts removed (1)</summary>

```text
error: internal: match_partial's template-id filter rejected a match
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
| C++ library (`src/rt/prelude/`) | 4674 | 9 | 2 |
| C library and runtime | 3340 | 0 | 0 |

- C++ library: new identifiers (9): `b4`, `b6`, `b8`, `far_l`, `far_r`, `rr`, `side`, `start_l`, `start_r`
- C++ library: identifiers gone (2): `ga`, `gb`

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 428 | 0 | 0 | 0 |
| C++ | 823 | 0 | 0 | 1 |

- C++: value changed (1): `__cpp_range_based_for: 201603L -> 202211L`

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

- Value changed (1): `__cpp_range_based_for: 201603 -> 202211`

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 40 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.4.23` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.23/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.23 (2026-12-26)**
>
> - Executables for a64-linux and a64-macos.
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.22`.

### Documentation files

Source: `git diff -U0 0.4.22 0.4.23 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/build.md` | modified | 3 | 1 |
| `docs/changes.md` | modified | 5 | 0 |
| `docs/command-line.md` | modified | 1 | 1 |
| `docs/install.md` | modified | 4 | 2 |
| `docs/targets/a64-linux.md` | modified | 4 | 2 |
| `docs/targets/a64-macos.md` | modified | 2 | 1 |
| `readme.md` | modified | 4 | 4 |

`docs/build.md` (+3, -1 lines):

```diff
-`-fsigned-char` is needed for a compiler that runs on arm64 Linux.
+`-fsigned-char` is needed for a compiler that runs on arm64 Linux: `build/a64-linux/ftlc` is `ftlc-a64-linux` of
+`checksums.txt`. With `target=a64-macos` (`-DFTL_ARCH_A64 -DFTL_OS_MACOS`, no `-fsigned-char`),
+`build/a64-macos/ftlc` is `ftlc-a64-macos` of `checksums.txt`.
```

`docs/changes.md` (+5, -0 lines):

```diff
+## 0.4.23 (2026-12-26)
+
+- Executables for a64-linux and a64-macos.
+- Various bug fixes and performance improvements.
+
```

`docs/command-line.md` (+1, -1 lines):

```diff
-ftlc upgrade                    # install the newest release (the x86-64 Linux binary)
+ftlc upgrade                    # install the newest release (x86-64 or arm64 Linux, macOS on Apple silicon)
```

`docs/install.md` (+4, -2 lines):

```diff
-The x86-64 release `ftlc` needs a CPU with AVX2 and BMI2: Intel Haswell (2013) or AMD Excavator, or newer.
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.22: that version)
+The release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux and macOS on Apple silicon. The
+x86-64 `ftlc` needs a CPU with AVX2 and BMI2: Intel Haswell (2013) or AMD Excavator, or newer; the arm64 Linux one,
+the LSE atomics (ARMv8.1: Cortex-A55 or A76, Neoverse N1, Graviton2, Raspberry Pi 5, or newer).
+ftlc upgrade   # the newest release (ftlc upgrade 0.4.23: that version)
```

`docs/targets/a64-linux.md` (+4, -2 lines):

```diff
-- The output, and the arm64 `ftlc` itself, needs ARMv8.1 (LSE atomics): it does not run on Cortex-A53 or A72
-  class chips such as the Raspberry Pi 3 and 4.
+- Install the arm64 `ftlc`: `curl -fsSL https://ftlc.sh | bash`; `ftlc upgrade` works too.
+- The arm64 `ftlc` needs ARMv8.1 (LSE atomics): on Cortex-A53, A57 or A72 class chips such as the Raspberry Pi 3
+  and 4 it says so and exits 1. A program it builds runs there until it executes an atomic operation
+  (then SIGILL).
```

`docs/targets/a64-macos.md` (+2, -1 lines):

```diff
-- A downloaded `ftlc` is not notarized: `xattr -d com.apple.quarantine ftlc`.
+- Install: `curl -fsSL https://ftlc.sh | bash`; `ftlc upgrade` works too. `ftlc` is not notarized: if you downloaded
+  it with a browser, `xattr -d com.apple.quarantine ftlc` (curl sets no quarantine attribute).
```

`readme.md` (+4, -4 lines):

```diff
-This release's binary runs on x86-64 Linux. On other machines, [build from source](docs/build.md).
-MIT. Programs you compile with FTLC are yours ([LICENSE](LICENSE)).
-The FTLC name and logo are trademarks of Rysana, Inc. The license does not cover them: please give a modified
-version a different name.
+This release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux and macOS on Apple silicon. On other machines, [build from source](docs/build.md).
+MIT, with a runtime exception: programs you compile with FTLC are yours. A few math routines are from LLVM and
+Arm, under Apache 2.0 with LLVM exceptions ([LICENSE](LICENSE)).
+FTLC and its logo are trademarks of Rysana, Inc.; please give a modified version a different name.
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (13 files in 3 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.22 0.4.23 -- .github/`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `.github/workflows/release.yml` | modified | 12 | 4 |

<details><summary>`.github/workflows/release.yml` (+12, -4 lines)</summary>

```diff
-# The release of the pushed commit: FTLC built from src/ by the previous release's compiler, or by g++ when there is
-# none; it must build itself to the same bytes and reproduce every SHA-256 of checksums.txt.
-          g++-14 -std=c++23 -O2 src/tools/mkembed.cpp -o build/mkembed
-          g++-14 -std=c++23 -O1 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage
+# The release of the pushed commit: FTLC and its build tools built from src/ by the previous release's compiler, or
+# by g++ when there is none or it fails; it must build itself to the same bytes and reproduce every SHA-256 of
+# checksums.txt.
+      # The tools and stage 1: each built by the seed when it works, else by g++-14 (a tool to a temporary name first).
+          if ! { test -x seed/ftlc && seed/ftlc -std=c++23 -O3 src/tools/mkembed.cpp -o build/mkembed.new; }; then
+            g++-14 -std=c++23 -O2 src/tools/mkembed.cpp -o build/mkembed.new
+          fi
+          mv build/mkembed.new build/mkembed
+          if ! { test -x seed/ftlc && seed/ftlc -std=c++23 -O3 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage.new; }; then
+            g++-14 -std=c++23 -O1 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage.new
+          fi
+          mv build/mkimage.new build/mkimage
```

</details>
