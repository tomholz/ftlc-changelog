# FTLC 0.4.25: scripted record

Facts that a script read from the source of tags `0.4.24` and `0.4.25` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.25` |
| Previous release | `0.4.24` |
| Tag commit | `9100b970363dee285913c3fffadda33a41986435` |
| Commit time (UTC) | 2026-12-26T20:21:00Z |
| Published on GitHub (UTC) | 2026-12-26T20:22:16Z |
| Commit to publication | 1 min 16 s |
| Since the previous release's commit | 6 h 12 min |
| Since the previous release's publication | 6 h 11 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 243 | `f8b2d873555f1a4b` |
| `ftlc-a64-linux` | 20996432 | `9f1d27e10098e610` |
| `ftlc-a64-macos` | 21822080 | `157004630869e297` |
| `ftlc-x64-linux` | 27337488 | `e25c9f0607bf5edc` |
| `latest.txt` | 7 | `98194de76f012250` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.25 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.24 0.4.25` (renames detected by git at its default similarity).

**41 files changed, 752 lines added, 127 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 12 | 296 | 35 |
| optimizer | src/ir/ | 2 | 20 | 4 |
| code-generators | src/arch/, src/backend/ | 4 | 261 | 31 |
| driver | src/driver/ | 3 | 18 | 10 |
| library-cxx | src/rt/prelude/ | 2 | 4 | 3 |
| library-c-runtime | src/rt/ (other) | 9 | 103 | 33 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 7 | 46 | 7 |
| top-level | other files | 1 | 3 | 3 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/arch/x64/codegen.cpp` | 139 | 2 |
| `src/arch/x64/att_asm.cpp` | 94 | 2 |
| `src/front/sema_consteval.cpp` | 81 | 8 |
| `src/front/preprocess.cpp` | 84 | 2 |
| `src/front/parse_decls.cpp` | 38 | 6 |
| `src/front/sema_classes.cpp` | 34 | 10 |
| `src/rt/runtime/posix.c` | 38 | 0 |
| `src/arch/x64/isa.h` | 10 | 27 |
| `src/front/lexer_raw.cpp` | 26 | 3 |
| `src/rt/os/linux.c` | 23 | 5 |

<details><summary>Size of tag 0.4.25 by subsystem (340 files, 258742 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 97755 | 4757973 |
| optimizer | src/ir/ | 51 | 42670 | 1872345 |
| code-generators | src/arch/, src/backend/ | 25 | 20969 | 938112 |
| object-formats | src/os/ | 5 | 1831 | 80039 |
| driver | src/driver/ | 9 | 6739 | 311504 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5389 | 205712 |
| library-cxx | src/rt/prelude/ | 42 | 43351 | 2321933 |
| library-c-runtime | src/rt/ (other) | 39 | 29251 | 1337939 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 407 | 17981 |
| source-top | src/ (files) | 3 | 337 | 12864 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 865 | 44912 |
| github | .github/ | 3 | 199 | 9086 |
| top-level | other files | 3 | 80 | 3801 |
| **all** |  | 340 | 258742 | 12267387 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` (+2, -2 lines):

```diff
-  -fstrict-std          follow libstdc++ and glibc in more of what the
-                        standard leaves open (hash order, ...)
+  -fstrict-std          give libstdc++'s hash values and glibc's random
+                        number sequence (the standard leaves both open)
```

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

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1652 different texts (error: 1275, note: 252, warning: 125) from 2021 calls, 1910 of them with a literal text.

<details><summary>Texts added (12)</summary>

```text
error: ' is not known (add a size suffix)
error: attempt to use poisoned "{}"
error: enumeration '{}' redeclared with a different underlying type ('{}', not '{}')
error: enumeration '{}' redeclared without its underlying type '{}'
error: invalid #pragma GCC poison directive
error: invalid operands '{}' and '{}' to binary '-': pointers to different types
error: invalid suffix "{}" on floating constant
error: invalid: operand type mismatch for 'fnstsw'
error: offsetof: the member is a bit-field
error: too many nested @-files (a loop?): '%s'
warning: invalid suffix "{}" on integer constant
warning: subtraction of pointers to different types '{}' and '{}'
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

2041 definitions, 1263 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/runtime/posix.c` |  |  | +1, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4676 | 0 | 0 |
| C library and runtime | 3344 | 1 | 0 |

- C library and runtime: new identifiers (1): `lcap`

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

Quoted in full from `docs/changes.md` of tag `0.4.25` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.25/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.25 (2026-12-26)**
>
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.24`.

### Documentation files

Source: `git diff -U0 0.4.24 0.4.25 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/build.md` | modified | 4 | 2 |
| `docs/changes.md` | modified | 4 | 0 |
| `docs/command-line.md` | modified | 3 | 2 |
| `docs/differences.md` | modified | 26 | 0 |
| `docs/install.md` | modified | 4 | 1 |
| `docs/plugins.md` | modified | 2 | 2 |
| `docs/targets/x64-linux.md` | modified | 3 | 0 |

`docs/build.md` (+4, -2 lines):

```diff
-build/stage2 $flags $defines -Isrc -I$gen src/tools/mkimage.cpp -o build/mkimage-$target
-`build/a64-macos/ftlc` is `ftlc-a64-macos` of `checksums.txt`.
+build/stage2 -std=c++23 -O3 $defines -Isrc -I$gen src/tools/mkimage.cpp -o build/mkimage-$target
+`build/a64-macos/ftlc` is `ftlc-a64-macos` of `checksums.txt`. The other cross compilers take
+`-DFTL_ARCH_X64 -DFTL_OS_WINDOWS` (`x64-windows`), `-DFTL_ARCH_WASM64 -DFTL_OS_WASI` (`wasm64-wasi`) and
+`-DFTL_ARCH_WASM32 -DFTL_OS_WASI` (`wasm32-wasi`).
```

`docs/changes.md` (+4, -0 lines):

```diff
+## 0.4.25 (2026-12-26)
+
+- Various bug fixes and performance improvements.
+
```

`docs/command-line.md` (+3, -2 lines):

```diff
-treat them as source. To share a program without its source, ship the linked executable.
-`--force` reinstalls this version, or installs an older one.
+treat them as source; only `ftlc` can link them. To share a program without its source, ship the linked executable.
+`ftlc upgrade <version>` installs that release, newer or older. `--force` reinstalls this version, or installs
+the latest release when it is older than this one.
```

<details><summary>`docs/differences.md` (+26, -0 lines)</summary>

```diff
+- All source files of one command are compiled together; each header is read once.
+- A missing system header (`<sys/...>`, `<linux/...>` ...) is read as empty; `__has_include` gives 0.
+- `-fno-exceptions` and `-fno-rtti` have no effect.
+- Any `-mavx512*` flag enables AVX-512 F, BW, DQ and VL together.
+- Every `-std=c++` value below `c++26` compiles C++23: no `std::auto_ptr`, `register` or `throw(...)`.
+- No `ifunc`, `target` multiversioning, `weakref` or `#pragma weak`.
+- `_BitInt` is at most 128 bits.
+- No single object of 4 GiB or more (`malloc` has no limit).
+- In C++, `offsetof(S, a[n])` needs a constant `n`.
+- Machine code made at run time (a JIT) is callable through a cast pointer with up to 5 integer and 8
+  floating-point arguments and a word-sized or `void` result, not variadic.
+- `long double _Complex` is `double _Complex`.
+- A bit-field wider than `int` keeps its declared type in arithmetic, as in Clang.
+- Nor are the C Bessel functions (`j0`, `y0`, `jn` ...).
+- `-fstrict-std` gives libstdc++'s `std::hash` values and glibc's `rand()` sequence.
+- Unordered containers iterate in another order than GCC's, also under `-fstrict-std`.
+- Out of memory, `new` throws `std::bad_alloc` only inside a `try` block of the same function; elsewhere, and in
+  containers and strings, the program stops.
+- Containers, strings, `std::make_shared` and `std::function` do not call a replaced `operator new`.
+- `rbegin()` returns the container's own type, not `std::reverse_iterator<iterator>`.
+- `std::streampos` is a `long`.
+- No C++98 binders (`bind1st`, `mem_fun` ...) or `<strstream>`.
+- Wide-character functions (`iswalpha`, `towupper` ...) know only ASCII.
+- No `iconv`: UTF-8 only.
+- Threads cannot be cancelled (`pthread_cancel` returns `ENOSYS`); robust mutexes behave as normal ones; no
+  `mq_notify` with `SIGEV_THREAD`.
```

</details>

`docs/install.md` (+4, -1 lines):

```diff
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.24: that version)
+ftlc upgrade   # the newest release (ftlc upgrade 0.4.25: that version)
+
+`curl -fsSL https://ftlc.sh | FTLC_INSTALL=<dir> bash` installs in `<dir>/bin` instead. The cache is in `$FTLC_CACHE_DIR`
+when that is set, else in `$XDG_CACHE_HOME/ftlc` when that is.
```

`docs/plugins.md` (+2, -2 lines):

```diff
-`plugins/ftlc_plugins.inc` lists the plugins to build in. The script writes it with all five when it is
-missing: leave some out, or add your own, and run the script again.
+`plugins/ftlc_plugins.inc` lists the plugins to build in. The script writes it with all five (json, csv,
+toml, sql, re) when it is missing: leave some out, or add your own, and run the script again.
```

`docs/targets/x64-linux.md` (+3, -0 lines):

```diff
+- A program checks at start that the CPU has the instruction sets its `-march` enables, up to the default's (AVX2);
+  on a CPU without, it says so and exits 1, not SIGILL. Newer sets (`-mavx512f`, `-march=znver4` ...) are not
+  checked: code that uses them often asks the CPU itself. `-march=x86-64` programs have no check.
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (13 files in 3 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.24 0.4.25 -- .github/`, per file.

No file under `.github/` differs.
