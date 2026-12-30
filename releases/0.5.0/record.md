# FTLC 0.5.0: scripted record

Facts that a script read from the source of tags `0.4.28` and `0.5.0` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.0` |
| Previous release | `0.4.28` |
| Tag commit | `cc98f0da2cf7b166fa86f9a00ac3aade85117304` |
| Commit time (UTC) | 2026-12-28T15:59:54Z |
| Published on GitHub (UTC) | 2026-12-28T16:01:52Z |
| Commit to publication | 1 min 58 s |
| Since the previous release's commit | 1 d 2 h 54 min |
| Since the previous release's publication | 1 d 2 h 54 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 326 | `77f54e6aee5b594c` |
| `ftlc-a64-linux` | 22130400 | `d276c66ce21d0dff` |
| `ftlc-a64-macos` | 23063008 | `e9f4ce732ed25728` |
| `ftlc-x64-linux` | 28736160 | `57a7323fadc2aa41` |
| `ftlc-x64-windows` | 28020224 | `0e2406e44de958ac` |
| `latest.txt` | 6 | `a0ad50640139a524` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.0 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.28 0.5.0` (renames detected by git at its default similarity).

**187 files changed, 24418 lines added, 5884 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 42 | 6483 | 2735 |
| optimizer | src/ir/ | 44 | 9735 | 1543 |
| code-generators | src/arch/, src/backend/ | 18 | 4184 | 623 |
| object-formats | src/os/ | 1 | 206 | 45 |
| driver | src/driver/ | 2 | 320 | 114 |
| plugin-support | src/plugin/ | 3 | 37 | 37 |
| support | src/support/ | 8 | 357 | 36 |
| library-cxx | src/rt/prelude/ | 23 | 1201 | 379 |
| library-c-runtime | src/rt/ (other) | 22 | 836 | 304 |
| build-tools | src/tools/ (other) | 1 | 2 | 1 |
| source-top | src/ (files) | 3 | 16 | 1 |
| plugins | plugins/ | 8 | 879 | 14 |
| docs | docs/ | 9 | 135 | 23 |
| github | .github/ | 1 | 21 | 23 |
| top-level | other files | 2 | 6 | 6 |

<details><summary>Files added (21)</summary>

```text
plugins/layout/example.cpp
plugins/layout/layout.cpp
plugins/si/example.cpp
plugins/si/si.cpp
plugins/soa/example.cpp
plugins/soa/soa.cpp
src/arch/a64/fp_to_int.h
src/arch/a64/loopcarry.cpp
src/arch/a64/neon_form.h
src/arch/a64/neon_shifts.h
src/arch/a64/parse_system.h
src/arch/a64/sema_neon.h
src/arch/a64/string_lengths.h
src/arch/a64/vectorize_bytes.h
src/ir/lane_shuffle.h
src/ir/loop_driver.h
src/ir/neon_vops.h
src/ir/state_threads.cpp
src/ir/value_tables.cpp
src/ir/vectorize_lanes.cpp
src/ir/vectorize_permute.cpp
```

</details>

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/ir/vectorize_lanes.cpp` | 2651 | 0 |
| `src/arch/a64/codegen.cpp` | 2300 | 261 |
| `src/ir/vectorize.cpp` | 1383 | 646 |
| `src/front/preprocess.cpp` | 1045 | 236 |
| `src/front/sema_consteval.cpp` | 902 | 186 |
| `src/ir/vectorize_permute.cpp` | 920 | 0 |
| `src/ir/value_tables.cpp` | 829 | 0 |
| `src/front/sema_templates.cpp` | 599 | 203 |
| `src/arch/x64/codegen.cpp` | 593 | 116 |
| `src/front/lexer_raw.cpp` | 522 | 186 |

<details><summary>Size of tag 0.5.0 by subsystem (361 files, 278961 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 102199 | 4986420 |
| optimizer | src/ir/ | 58 | 51315 | 2288277 |
| code-generators | src/arch/, src/backend/ | 33 | 24657 | 1134746 |
| object-formats | src/os/ | 5 | 1992 | 89095 |
| driver | src/driver/ | 9 | 6965 | 323189 |
| plugin-support | src/plugin/ | 10 | 4337 | 177263 |
| support | src/support/ | 16 | 5716 | 217947 |
| library-cxx | src/rt/prelude/ | 42 | 44343 | 2384406 |
| library-c-runtime | src/rt/ (other) | 39 | 29983 | 1379996 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 408 | 18090 |
| source-top | src/ (files) | 3 | 352 | 13608 |
| plugins | plugins/ | 19 | 3906 | 164806 |
| docs | docs/ | 17 | 994 | 53447 |
| github | .github/ | 3 | 197 | 8827 |
| top-level | other files | 3 | 81 | 3939 |
| **all** |  | 361 | 278961 | 13294833 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` (+4, -1 lines):

```diff
-  -Wl,<options>         linker options: only -l and -L have an effect
+  -Wl,<options>         linker options: -l, -L and, on Linux, -pie, -no-pie
+  -pie                  load the program at a random address (Linux)
+  FTLC_UNIT_JOBS        how many sources of -c or -fsyntax-only compile
+                        at once (Linux; default: 1)
```
- Options named in the first column of the help, added (1): `-pie`
- Environment variables named in the help, added (1): `FTLC_UNIT_JOBS`

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 244, 2: 75, 4: 1.

| Option | Before | After | First line of the error output after |
| --- | --- | --- | --- |
| `-fno-profile-correction` | 2 | 0 |  |
| `-fno-profile-generate` | 2 | 0 |  |
| `-fno-profile-partial-training` | 2 | 0 |  |
| `-fno-profile-reorder-functions` | 2 | 0 |  |
| `-fno-profile-use` | 2 | 0 |  |
| `-fno-profile-values` | 2 | 0 |  |
| `-fprofile-correction` | 2 | 0 |  |
| `-fprofile-partial-training` | 2 | 0 |  |
| `-fprofile-reorder-functions` | 2 | 0 |  |
| `-fprofile-values` | 2 | 0 |  |

<details><summary>Same exit status, other first line of the error output (6)</summary>

```diff
-fPIC (exit status 0)
-ftlc: warning: -fPIC has no effect: FTLC's executables load at a fixed address
+ftlc: warning: -fPIC only defines its macros: -pie makes a position-independent executable
-fPIE (exit status 0)
-ftlc: warning: -fPIE has no effect: FTLC's executables load at a fixed address
+ftlc: warning: -fPIE only defines its macros: -pie makes a position-independent executable
-fpic (exit status 0)
-ftlc: warning: -fpic has no effect: FTLC's executables load at a fixed address
+ftlc: warning: -fpic only defines its macros: -pie makes a position-independent executable
-fpie (exit status 0)
-ftlc: warning: -fpie has no effect: FTLC's executables load at a fixed address
+ftlc: warning: -fpie only defines its macros: -pie makes a position-independent executable
-pie (exit status 0)
-ftlc: warning: -pie has no effect: FTLC's executables load at a fixed address
+
-static-pie (exit status 0)
-ftlc: warning: -static-pie has no effect: FTLC's executables load at a fixed address
+
```

</details>

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

- `accepted_f_options` (104 entries), added (5): `-f[no-]profile-correction`, `-f[no-]profile-partial-training`, `-f[no-]profile-reorder-functions`, `-f[no-]profile-values`, `-fprofile-update=*`
- Option-like literals in the driver (247, approximate), added (8): `--no-pie`, `--pic-executable`, `--pie`, `--shared`, `-Bshareable`, `-fno-profile-generate`, `-fno-profile-use`, `-pic-executable`
- Option-like literals in the driver (247, approximate), removed (1): `-ftrapv`

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

- Read, added (1): `FTLC_UNIT_JOBS (compiler)`

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1684 different texts (error: 1306, note: 252, warning: 126) from 2069 calls, 1953 of them with a literal text.

<details><summary>Texts added (32)</summary>

```text
error: #{} after #else
error: '#' is not followed by a macro parameter
error: a structured binding needs exactly one initializer, not {}
error: a64: the assembly in {} is not whole instructions
error: an asm block uses the absolute address of '{}', which -pie does not allow: make it rip-relative or link with -no-pie
error: an asm block uses the absolute address of a label, which -pie does not allow: make it rip-relative or link with -no-pie
error: an init-capture needs exactly one initializer
error: cannot create a pipe: %s
error: cannot parse this function declaration
error: cannot wait for a child process: %s
error: internal: a float lane operation without a form
error: internal: a lane operation without a form
error: internal: a symbol with a base and an index in {}
error: internal: a64: branches of {} do not reach
error: internal: a64: in_place in {}
error: internal: a64: integer vector operation '{}' in {}: no NEON form
error: internal: a64: vector encoding {} in {}: no NEON form (ir/neon_vops.h)
error: internal: a64: vector to integer kind {} in {}: no NEON form
error: internal: assign_slots: two values live at once share slot %d (at %d)
error: internal: finish_tokens is not told of a token
error: internal: narrow_by_class
error: internal: stale parameter pack size
error: internal: thread-local data out of range
error: internal: unit_syms misses '{}'
error: internal: {}: block frequencies of {} blocks read for b{} of {}
error: internal: {}: its list of calls is stale
error: internal: {}: its wide_insts is stale
error: ir verify: %s %%%d: a Select of vectors
error: library image: too many segments or records
error: the support text of plugin '{}' has a preprocessor directive (name headers in support_headers)
error: thread-local data too large for 32-bit addressing
error: too many tokens: a compile holds at most 4G (token positions are 32-bit)
```

</details>

<details><summary>Texts removed (2)</summary>

```text
error: internal: narrow_by_first_class
error: {}: vector arguments and results are not supported on arm64
```

</details>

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

2060 definitions, 1267 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/arch/a64.c` |  |  | +1, -0 |
| `src/rt/runtime/cstring.c` |  |  | +0, -1 |
| `src/rt/runtime/math_exp_log.c` | `log1p` |  | +0, -0 |
| `src/rt/runtime/math_trig2.c` |  | `log1p` | +0, -0 |
| `src/rt/runtime/softfloat_text.c` |  |  | +4, -3 |
| `src/rt/runtime/stdio_out.c` |  |  | +2, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4772 | 38 | 1 |
| C library and runtime | 3423 | 14 | 3 |

<details><summary>C++ library: new identifiers (38)</summary>

```text
Range
a3
assign_reusing
centered
chunk
cl
cyl_bessel_i
cyl_bessel_j
cyl_bessel_k
cyl_neumann
diff
even
f0
halvings
hl
input
j0
j1
mu
near
newer
o2
odd
older
power
ql
radix_start
series
slope
source
spares
sph_bessel
sph_neumann
t2
turn
two
unlist
vl
```

</details>

- C++ library: identifiers gone (1): `centred`

<details><summary>C library and runtime: new identifiers (14)</summary>

```text
FAST
am
atomic
begin
bt
check
coarse
pow2
probe
run_begin
run_end
run_pc
tb
unused
```

</details>

- C library and runtime: identifiers gone (3): `hpi`, `hpi_inv`, `s3`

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

<details><summary>Entries removed (1)</summary>

```text
cxx_bessel: the C++17 Bessel functions (std::cyl_bessel_i, cyl_bessel_j, cyl_bessel_k, cyl_neumann, sph_bessel, sph_neumann)
```

</details>

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.5.0` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.0/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.0 (2026-12-28)**
>
> - Static position-independent executables with `-pie`.
> - The C++17 Bessel functions (`std::cyl_bessel_j` and the others).
> - `[[likely]]` and `[[unlikely]]` on `case` labels, and `__builtin_expect` on a `switch` value, are honored.
> - arm64 Linux: `ftlc` and the programs it builds run on ARMv8.0 CPUs (Raspberry Pi 3 and 4); inline assembly for hints, barriers and system registers.
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.28`.

### Documentation files

Source: `git diff -U0 0.4.28 0.5.0 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/agents.md` | modified | 8 | 0 |
| `docs/changes.md` | modified | 8 | 0 |
| `docs/command-line.md` | modified | 7 | 0 |
| `docs/differences.md` | modified | 11 | 6 |
| `docs/install.md` | modified | 3 | 3 |
| `docs/plugins.md` | modified | 85 | 6 |
| `docs/start-here.md` | modified | 3 | 1 |
| `docs/targets/a64-linux.md` | modified | 9 | 6 |
| `docs/targets/x64-linux.md` | modified | 1 | 1 |
| `readme.md` | modified | 2 | 2 |

`docs/agents.md` (+8, -0 lines):

```diff
+## Before you design: plugins
+
+If part of the project is described by something that is not C++ (a schema, a query language, a grammar, a file
+format, a state machine, a protocol), consider a [plugin](plugins.md) before a library or a code generator. A
+plugin is C++ you write that runs inside the compiler while the program builds: it reads that description and
+emits C++ checked against the program's own types, with errors at the right line of the right file, and nothing
+to link or parse at run time.
+
```

`docs/changes.md` (+8, -0 lines):

```diff
+## 0.5.0 (2026-12-28)
+
+- Static position-independent executables with `-pie`.
+- The C++17 Bessel functions (`std::cyl_bessel_j` and the others).
+- `[[likely]]` and `[[unlikely]]` on `case` labels, and `__builtin_expect` on a `switch` value, are honored.
+- arm64 Linux: `ftlc` and the programs it builds run on ARMv8.0 CPUs (Raspberry Pi 3 and 4); inline assembly for hints, barriers and system registers.
+- Various bug fixes and performance improvements.
+
```

`docs/command-line.md` (+7, -0 lines):

```diff
+ftlc -pie -o app main.c     # Linux: a static PIE, loaded at a random address
+On Linux, `FTLC_UNIT_JOBS=4 ftlc -j8 -c a.c b.c c.c d.c` compiles up to four of the sources at once (largest
+first), each with its share of the threads (here two); `-fsyntax-only` too. The default is one source at a time.
+Diagnostics show in the order the command names the sources, and the exit status is the worst. Each source
+compiling at once takes its own memory. A command that writes other files (`-o` with `-c`, `-MD`, `--fix`,
+`--plugin-out`), reads standard input or names one object twice (`a/x.c b/x.c`) compiles one source at a time.
+
```

<details><summary>`docs/differences.md` (+11, -6 lines)</summary>

```diff
-- On Linux and Windows executables load at a fixed address (no PIE); on Linux the stack and the heap are still
-  randomized. `-D_FORTIFY_SOURCE` and `-D_GLIBCXX_ASSERTIONS` have no effect. `-fhardened` turns on heap checks,
-  and stack canaries on x86-64; other targets warn and go without canaries.
-- The C++17 Bessel functions (`std::cyl_bessel_j`, `std::cyl_neumann`, `std::sph_bessel` ...) are not provided, and `__cpp_lib_math_special_functions` is not defined; a call is a compile error.
-- Nor are the C Bessel functions (`j0`, `y0`, `jn` ...).
-- Threads cannot be cancelled (`pthread_cancel` returns `ENOSYS`); robust mutexes behave as normal ones; no
+- Executables load at a fixed address on Linux unless linked with `-pie` (also `-static-pie`, `-Wl,-pie`), which
+  makes a static PIE, loaded at a random address. `-fPIE` and `-fPIC` alone only define the macros. On Windows the
+  address is fixed; macOS programs are always position independent. On Linux the stack and the heap are always
+  randomized. With `-pie`, x86-64 asm that uses an absolute address (`$sym`, `sym(,%rax,8)`) is an error: use `sym(%rip)`.
+  `-D_FORTIFY_SOURCE` and `-D_GLIBCXX_ASSERTIONS` have no effect. `-fhardened` turns on heap checks and stack
+  canaries on x86-64 (not `-pie`); other targets warn and go without canaries.
+- The C Bessel functions (`j0`, `y0`, `jn` ...) are not provided, and `__cpp_lib_math_special_functions` is not defined; the C++17 ones (`std::cyl_bessel_j`, `std::cyl_neumann`, `std::sph_bessel` ...) are.
+- With an integer, enum or pointer key, `merge` between an unordered container that uses `std::hash` (one that cannot
+  throw) and one that uses another hash function moves the elements to new nodes: references to them end, and they
+  must be movable. Their node handle types differ, too. GCC rejects most such calls.
+- Threads cannot be canceled (`pthread_cancel` returns `ENOSYS`); robust mutexes behave as normal ones; no
```

</details>

`docs/install.md` (+3, -3 lines):

```diff
-x86-64 `ftlc` needs a CPU with AVX2 and BMI2: Intel Haswell (2013) or AMD Excavator, or newer; the arm64 Linux one,
-the LSE atomics (ARMv8.1: Cortex-A55 or A76, Neoverse N1, Graviton2, Raspberry Pi 5, or newer).
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.28: that version)
+x86-64 `ftlc` needs a CPU with AVX2 and BMI2: Intel Haswell (2013) or AMD Excavator, or newer; the arm64 Linux one
+runs on every ARMv8.0 CPU (Cortex-A53 and newer, Raspberry Pi 3 and newer).
+ftlc upgrade   # the newest release (ftlc upgrade 0.5.0: that version)
```

<details><summary>`docs/plugins.md` (+85, -6 lines)</summary>

````diff
-The `ftlc` you install has no plugins. `plugins/` in this repository has three: data, sql and regex. Plugins
-are experimental: how they are written may change between releases.
-`plugins/ftlc_plugins.inc` lists the plugins to build in. The script writes it with all five (json, csv,
-toml, sql, re) when it is missing: leave some out, or add your own, and run the script again.
-tree of values that the compiler fits to the variable's type. A function must not throw and may run on
-several threads at once. Full examples: `plugins/regex/re.cpp`, `plugins/sql/sql.cpp`, `plugins/data/json.cpp`.
+Use one where a program would otherwise parse, interpret or look something up at run time: the work moves into
+the build, and what is left goes through the same optimizer as the rest of your code. A plugin can add a literal
+(``re`[a-z]+` ``), load a file as typed constants (`__load("config.toml")`), import a file as code
+(`__import("schema.sql")`) or act on an attribute (`[[soa::layout]]`).
+
+The `ftlc` you install has no plugins. `plugins/` in this repository has six: data, sql,
+regex, si, soa and layout. Plugins are experimental: how they are written may change between releases.
+`plugins/ftlc_plugins.inc` lists the plugins to build in. The script writes it with all eight (json, csv,
+toml, sql, re, si, soa, layout) when it is missing: leave some out, or add your own, and run the script again.
+## si: units in the type
+
+``si`9.81 m/s^2` `` is a quantity: a `double` in SI base units whose type holds the unit, so adding meters to
+seconds or passing a speed where a length is expected is a build error. `*` and `/` combine units
+(`si::Length / si::Time` is `si::Velocity`); a quantity without units, such as meters over meters, is a plain
+`double`. ``${x}`` puts a value in: ``si`${grams} g` ``. A literal without a number is one of its unit, which
+`in` converts to.
+
+```cpp
+si::Velocity v = si`${km} km` / si`2 h`;
+double kmh = v.in(si`km/h`);
+auto bad = si`3 km` + si`2 s`;  // error: units do not match: length (m) and time (s)
+```
+
+Units: m, g, s, A, K, mol, Hz, N, Pa, J, W, C, V, F, ohm, H, T, Wh, eV, L, bar, t, and with SI prefixes from
+`p` to `T` (`u` or `µ` for micro); min, h, day, in, ft, mi, nmi, kn, lb, psi, atm and rad take no prefix. A unit is
+written as in `kg*m/s^2`, `kg m s^-2`, `J/(mol K)` or `m2`. `si::Length`, `si::Mass`, `si::Energy` and other aliases
+name common units. Run the example: `./ftlc-plugins plugins/si/example.cpp -o example && ./example`
+
+## soa: a struct stored as one array per field
+
+`[[soa::layout]]` on a struct gives it `soa::Vector<T>`, a vector that keeps each field in an array of its own,
+each starting a cache line. A loop that reads two fields of a million rows then reads only those two arrays,
+and the compiler can vectorize it.
+
+```cpp
+struct [[soa::layout]] Particle { float x, y, vx, vy; int id; };
+soa::Vector<Particle> ps;
+ps.push_back({0, 0, 1, 2, 7});
+for (float& x : ps.x()) x += 1;  // ps.x() is a std::span<float>
+ps[0].id = 8;                    // a row reads and writes like the struct
+```
+
+`soa::Vector` has `push_back`, `pop_back`, `resize`, `reserve`, `clear`, `size`, `capacity`, `empty`,
+`swap_remove` (removes a row in constant time, the last row taking its place) and a `std::span` per field; a
+`const` vector gives spans of `const` and rows by value. Fields must be trivially copyable: not a
+`std::string` (store an index or a view), a reference, a const field, a bit-field or a C array (use
+`std::array`); the struct has no base classes. Run the example:
+`./ftlc-plugins plugins/soa/example.cpp -o example && ./example`
+
+## layout: rules for how a struct lies in memory
+
+The attributes state what a struct's layout must be, and the build fails when it is not, with the order of
+fields that would meet the rule.
+
+```cpp
+struct [[layout::tight]] Order { double price; long id; int quantity; char side; };  // error: 3 bytes of padding
+struct [[layout::fits(64)]] Node { Node* children[5]; unsigned keys[4]; };          // at most 64 bytes
+struct alignas(64) Ring {
+    alignas(64) [[layout::alone]] std::atomic<long> head;  // no other field on its cache line
+    alignas(64) [[layout::alone]] std::atomic<long> tail;
+};
+struct [[layout::show]] Trade { char side; double price; bool open; };              // only drawn
+```
+
+The rules are checked over the whole program, when it links (with `-c`, at the final link). Every struct
+with one of these is drawn in `layout.svg`: one row per cache line, a box per field, padding
+hatched. Like every file a plugin writes, it goes in `<output>.out/` (`example.out/layout.svg` for
+`-o example`), or in the directory `--plugin-out` names. Run the example:
+`./ftlc-plugins plugins/layout/example.cpp -o example && ./example`
+
+tree of values that the compiler fits to the variable's type.
+
+Attributes reach a plugin in two ways. `.derives = {"layout"}` with `.derive` runs on each declaration marked
+`[[soa::layout]]`: it gets a `DeriveIn`, the declaration as the compiler sees it (its fields with their names,
+types, sizes and offsets), and writes C++ that goes right after it; `out.code_at(text, field.pos)` puts code,
+and so its errors, at a field. `.attributes = {"tight", "fits"}` declares marks for the whole-program hooks:
+`.check` gets the `Program` (every declaration of every file, after parsing) and reports errors and warnings
+with `out.error(pos, "message")` and `out.note(pos, ...)`, and `.emit` gets the same and writes files with
+`files.write("layout.svg", bytes)`. `.support` is C++ added once to each file that uses the plugin (`si::Q`,
+`soa::Vector`); `.named_use = true` counts `si::...` as a use. `.explain` rewrites the compiler's errors about the
+plugin's types in its own words. A function must not throw and may run on several threads at once.
+
+Full examples: `plugins/regex/re.cpp` (a literal), `plugins/sql/sql.cpp` (an import), `plugins/data/json.cpp` (a
+loader), `plugins/si/si.cpp` (a literal with support code and an explainer), `plugins/soa/soa.cpp` (a derive)
+and `plugins/layout/layout.cpp` (a check and an emitter).
````

</details>

`docs/start-here.md` (+3, -1 lines):

```diff
-## Three things to know
+## Four things to know
+- FTLC can be extended: a [plugin](plugins.md) turns a data file, a query or a small language into C++ while
+  your program builds. Worth knowing before you pick libraries.
```

<details><summary>`docs/targets/a64-linux.md` (+9, -6 lines)</summary>

```diff
-- Output: a static ELF executable.
-- The arm64 `ftlc` needs ARMv8.1 (LSE atomics): on Cortex-A53, A57 or A72 class chips such as the Raspberry Pi 3
-  and 4 it says so and exits 1. A program it builds runs there until it executes an atomic operation
-  (then SIGILL).
-- Float loops use NEON; no `<arm_neon.h>`.
-- No inline asm beyond a few barrier instructions, and no x86 intrinsics.
+- Output: a static ELF executable; with `-pie` a static PIE, loaded at a random address.
+- `ftlc` and the programs it builds run on every ARMv8.0 CPU, Cortex-A53, A57 and A72 (Raspberry Pi 3 and 4)
+  included: each atomic operation uses LSE where the CPU has it, else an LL/SC loop. `-march=armv8.1-a` (or newer, or
+  `+lse`) leaves out the check and the loop.
+- Integer and float loops and GNU vector types use NEON, as does straight-line code on 4 x 32 bits or 2 doubles; no `<arm_neon.h>`.
+- Inline asm is limited to barriers and hints (`dmb`, `dsb`, `isb`, `yield`, `wfe`, `sev`, `nop`, `brk`), reads of the
+  timer and identification registers (`mrs %0, cntvct_el0` ...) and `mrs`/`msr` of `fpcr` and `fpsr`; no x86 intrinsics.
+- Optimized code keeps no frame-pointer chain, as on x86-64: `-fno-omit-frame-pointer`, `-g` and `-O0` keep one (x29), for
+  profilers and debuggers that walk it.
```

</details>

`docs/targets/x64-linux.md` (+1, -1 lines):

```diff
-- Output: a static ELF executable.
+- Output: a static ELF executable; with `-pie` a static PIE, which the kernel loads at a random address.
```

`readme.md` (+2, -2 lines):

```diff
-- Make it your own: [plugins](docs/plugins.md) fuse into the compiler and run at native speed.
-  They can read files, check types, generate code, and add syntax and errors of their own.
+- Make it your own: [plugins](docs/plugins.md) run your code inside the compiler, at native speed. A query, a
+  grammar, a schema or a script becomes checked C++ before the optimizer sees it, so it costs nothing at run time.
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

- Plugin folders added (3): `layout`, `si`, `soa`
- Plugin files added (6): `layout/example.cpp`, `layout/layout.cpp`, `si/example.cpp`, `si/si.cpp`, `soa/example.cpp`, `soa/soa.cpp`
- Plugin files changed (2): `build.sh`, `regex/re.cpp`

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.28 0.5.0 -- .github/`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `.github/workflows/release.yml` | modified | 21 | 23 |

<details><summary>`.github/workflows/release.yml` (+21, -23 lines)</summary>

```diff
-# The release of the pushed commit: FTLC and its build tools built from src/ by the previous release's compiler, or
-# by g++ when there is none or it fails; it must build itself to the same bytes and reproduce every SHA-256 of
-# checksums.txt.
-  # The version, and whether it is published already (a push without a version bump: nothing to build or publish).
-  # A draft does not count: a create that failed midway leaves one, and the release job replaces it.
-      - name: The version
-            echo "::notice::FTLC $VERSION is already released: nothing to build or publish (bump src/version.h)"
-      - name: The version
-      - name: The previous release's compiler
-      # The tools and stage 1: each built by the seed when it works, else by g++-14 (a tool to a temporary name first).
-      # Stage 1 compiles src/tools/train/ at -O0 and -O3, recording the runtime's code; stages 2 and 3 carry the memo.
-      - name: The runtime memo
-      - name: Stages 2 and 3, the same bytes
-      - name: The binaries for every target
-            case "$target" in  # (the flags each hosted build needs: see docs/build.md)
-              a64-linux) hosted=-fsigned-char ;;  # (the plain char FTLC assumes)
-      # dist/ holds exactly the files checksums.txt names, each one non-empty, with those SHA-256s.
-      # The site's latest version: one line, the version as the binary prints it (and as src/version.h has it).
-      # A leftover draft of this version (a create that failed midway) is deleted first; a published release is never
-      # touched. The pre-release rule: a version with a "-" is marked pre-release once a stable (published,
-      # non-pre-release) release exists, so a pre-release never becomes the latest over a stable one.
-      - name: Keep this release's compiler for the next one
-      - name: Save it in the cache
+# Builds and publishes the pushed commit. The previous release's compiler builds FTLC from src/ (g++ when there is
+# none or it fails); FTLC must then build itself to the same bytes and match every SHA-256 in checksums.txt.
+  # The version, and whether it is already published (then there is nothing to do). A draft does not count: a
+  # create that failed midway leaves one, and the release job replaces it.
+      - name: Version
+            echo "::notice::FTLC $VERSION is already released: nothing to do (bump src/version.h)"
+      - name: Version
+      - name: Seed (the previous release's compiler)
+      # The tools and stage 1 are built by the seed, else by g++-14 (a tool goes to a temporary name first).
+      # Stage 1 compiles src/tools/train/ at -O0 and -O3 and records the runtime's code; stages 2 and 3 carry it.
+      - name: Runtime memo
+      - name: Stages 2 and 3 (same bytes)
+      - name: Binaries
+            case "$target" in  # (flags a hosted build needs: docs/build.md)
+              a64-linux) hosted=-fsigned-char ;;  # (FTLC assumes a signed plain char)
+      # dist/ holds exactly the files checksums.txt names, each non-empty and with its SHA-256.
+      # For the site: one line, the version as the binary prints it (and as src/version.h has it).
+      # A leftover draft of this version is deleted first; a published release is never touched. A version with a
+      # "-" is marked pre-release once a stable release exists, so it never becomes the latest over a stable one.
+      - name: Seed for the next release
+      - name: Cache the seed
```

</details>
