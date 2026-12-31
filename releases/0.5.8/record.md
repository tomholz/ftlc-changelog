# FTLC 0.5.8: scripted record

Facts that a script read from the source of tags `0.5.7` and `0.5.8` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.8` |
| Previous release | `0.5.7` |
| Tag commit | `5028e2fc99af1d34d73efc2f833dcba5f1f20f1d` |
| Commit time (UTC) | 2026-12-30T18:46:25Z |
| Published on GitHub (UTC) | 2026-12-30T18:48:11Z |
| Commit to publication | 1 min 46 s |
| Since the previous release's commit | 3 h 23 min |
| Since the previous release's publication | 3 h 23 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `wasm32-wasi`, `wasm64-wasi`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 502 | `3533ed03fb542757` |
| `ftlc-a64-linux` | 23525824 | `93f466fb7fbd2170` |
| `ftlc-a64-macos` | 24427824 | `9c4ed0d4d2916148` |
| `ftlc-wasm32-wasi.wasm` | 25317689 | `e590bd4e79833fa3` |
| `ftlc-wasm64-wasi.wasm` | 24541037 | `97dbff4e9299ed76` |
| `ftlc-x64-linux` | 30288192 | `7a42053ffcecd6fb` |
| `ftlc-x64-windows` | 29490688 | `67d191100873d6ad` |
| `latest.txt` | 6 | `9a5e04d55ade7d16` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes/v0.5.8.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.8 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.7 0.5.8` (renames detected by git at its default similarity).

**57 files changed, 1247 lines added, 165 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 9 | 280 | 21 |
| optimizer | src/ir/ | 4 | 15 | 3 |
| code-generators | src/arch/, src/backend/ | 3 | 105 | 11 |
| object-formats | src/os/ | 2 | 70 | 5 |
| driver | src/driver/ | 1 | 42 | 10 |
| support | src/support/ | 1 | 1 | 0 |
| library-cxx | src/rt/prelude/ | 1 | 17 | 0 |
| library-c-runtime | src/rt/ (other) | 7 | 505 | 14 |
| source-top | src/ (files) | 2 | 3 | 1 |
| docs | docs/ | 25 | 199 | 92 |
| github | .github/ | 1 | 4 | 2 |
| top-level | other files | 1 | 6 | 6 |

<details><summary>Files added (19)</summary>

```text
docs/changes/v0.4.22.md
docs/changes/v0.4.23.md
docs/changes/v0.4.24.md
docs/changes/v0.4.25.md
docs/changes/v0.4.26.md
docs/changes/v0.4.27.md
docs/changes/v0.4.28.md
docs/changes/v0.5.0.md
docs/changes/v0.5.1.md
docs/changes/v0.5.2.md
docs/changes/v0.5.3.md
docs/changes/v0.5.4.md
docs/changes/v0.5.5.md
docs/changes/v0.5.6.md
docs/changes/v0.5.8.md
docs/shared-libraries.md
src/os/linux/glibc_bridge.h
src/rt/runtime/dlopen.c
src/rt/runtime/glibc_bridge.c
```

</details>

- Files renamed (1): `docs/changes.md -> docs/changes/v0.5.7.md (51% similar)`

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/runtime/dlopen.c` | 254 | 0 |
| `src/front/sema_funcptr.cpp` | 218 | 11 |
| `src/rt/runtime/glibc_bridge.c` | 221 | 0 |
| `docs/shared-libraries.md` | 109 | 0 |
| `docs/changes/v0.5.7.md` | 0 | 86 |
| `src/arch/x64/codegen.cpp` | 55 | 8 |
| `src/os/linux/glibc_bridge.h` | 58 | 0 |
| `src/driver/main.cpp` | 42 | 10 |
| `src/arch/a64/codegen.cpp` | 49 | 2 |
| `src/front/sema_library.cpp` | 22 | 0 |

<details><summary>Size of tag 0.5.8 by subsystem (383 files, 286981 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 51 | 105937 | 5224254 |
| optimizer | src/ir/ | 58 | 51919 | 2321760 |
| code-generators | src/arch/, src/backend/ | 33 | 25030 | 1157063 |
| object-formats | src/os/ | 6 | 2076 | 93344 |
| driver | src/driver/ | 9 | 7155 | 333835 |
| plugin-support | src/plugin/ | 10 | 4354 | 178476 |
| support | src/support/ | 16 | 5735 | 218667 |
| library-cxx | src/rt/prelude/ | 42 | 46179 | 2483923 |
| library-c-runtime | src/rt/ (other) | 41 | 30962 | 1416663 |
| training-programs | src/tools/train/ | 53 | 1430 | 47572 |
| build-tools | src/tools/ (other) | 3 | 452 | 19744 |
| source-top | src/ (files) | 3 | 355 | 13791 |
| plugins | plugins/ | 19 | 3922 | 165956 |
| docs | docs/ | 33 | 1187 | 71192 |
| github | .github/ | 3 | 205 | 9415 |
| top-level | other files | 3 | 83 | 4115 |
| **all** |  | 383 | 286981 | 13759770 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` (+4, -2 lines):

```diff
-                        -lpthread, -lstdc++ need nothing
-  -static, -s           have no effect: FTLC's programs are static
+                        -lpthread, -ldl, -lstdc++ need nothing
+  -static, -s           have no effect (static unless -fdlopen)
+  -fdlopen              start through glibc's loader, so that dlopen works
+                        (experimental)
```
- Options named in the first column of the help, added (1): `-fdlopen`

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 248, 2: 71, 4: 1.

<details><summary>Same exit status, other first line of the error output (1)</summary>

```diff
-shared (exit status 2)
-ftlc: error: '-shared': FTLC does not support shared libraries (it writes static executables)
+ftlc: error: '-shared': FTLC does not build shared libraries (it writes executables only)
```

</details>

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

1710 different texts (error: 1331, note: 252, warning: 127) from 2105 calls, 1989 of them with a literal text.

<details><summary>Texts added (5)</summary>

```text
error: '%s': FTLC does not build shared libraries (it writes executables only)
error: '%s': FTLC does not link shared libraries%s
error: '__builtin_ftl_callback' takes one pointer to a function
error: FTLC does not support '%s' on this target
error: internal: no runtime function for '{}'
```

</details>

<details><summary>Texts removed (2)</summary>

```text
error: '%s': FTLC does not support shared libraries
error: '%s': FTLC does not support shared libraries (it writes static executables)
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

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/runtime/dlopen.c` | `dladdr`, `dlclose`, `dlerror`, `dlopen`, `dlsym` |  | +4, -0 |
| `src/rt/runtime/glibc_bridge.c` |  |  | +15, -0 |
| `src/rt/runtime/posix_more.c` |  | `dladdr`, `dlclose`, `dlerror`, `dlopen`, `dlsym` | +0, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4903 | 0 | 0 |
| C library and runtime | 3870 | 5 | 0 |

- C library and runtime: new identifiers (5): `dfl`, `gone`, `main`, `rtld_fini`, `unc`

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 431 | 0 | 0 | 2 |
| C++ | 864 | 0 | 2 | 2 |

- C: value changed (2): `__FTLC_PATCHLEVEL__: 7 -> 8`, `__VERSION__: "ftlc 0.5.7" -> "ftlc 0.5.8"`
- C++: macros removed (2): `__cpp_lib_flat_map 202207L`, `__cpp_lib_flat_set 202207L`
- C++: value changed (2): `__FTLC_PATCHLEVEL__: 7 -> 8`, `__VERSION__: "ftlc 0.5.7" -> "ftlc 0.5.8"`

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

- Entries removed (2): `__cpp_lib_flat_map 202207`, `__cpp_lib_flat_set 202207`

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 39 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes/v0.5.8.md` of tag `0.5.8` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.8/docs/changes/v0.5.8.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.8 (2026-12-30)**
>
> - `dlopen`, `dlsym`, `dlclose`, `dlerror` and `dladdr` load shared libraries, experimental: on Linux in a program built with `-fdlopen`, which starts through glibc's loader (the approach is Jeff McGlynn's), and on macOS and Windows in every program (\#1061, \#1205; partly \#1165, \#496).
> - Loaded libraries can call the program back, also from threads of their own; `__builtin_ftl_callback` converts a function pointer that the library gets inside a struct or as a `void*`.
> - Calls into outside code pass `float` arguments and small return values right, and mixed integer and floating-point arguments on Windows.
> - Programs that do not load libraries are unchanged.
> - Several source files in one command: a header's `static` variable template, a local class or lambda in a header's `static` function, and the address of a `static` function template belong to each file.
> - `std::flat_map` and `std::flat_set` deduce their arguments from iterators, ranges and initializer lists. `__cpp_lib_flat_map` and `__cpp_lib_flat_set` are not defined until the containers take container parameters.

- Issue numbers in the section (`#n`) (4): `496`, `1061`, `1165`, `1205`

- Sections of earlier releases whose text differs from tag `0.5.7` (1): `0.4.22`

### Documentation files

Source: `git diff -U0 0.5.7 0.5.8 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | removed | 0 | 100 |
| `docs/changes/v0.4.22.md` | added | 8 | 0 |
| `docs/changes/v0.4.23.md` | added | 4 | 0 |
| `docs/changes/v0.4.24.md` | added | 3 | 0 |
| `docs/changes/v0.4.25.md` | added | 3 | 0 |
| `docs/changes/v0.4.26.md` | added | 3 | 0 |
| `docs/changes/v0.4.27.md` | added | 4 | 0 |
| `docs/changes/v0.4.28.md` | added | 3 | 0 |
| `docs/changes/v0.5.0.md` | added | 7 | 0 |
| `docs/changes/v0.5.1.md` | added | 3 | 0 |
| `docs/changes/v0.5.2.md` | added | 3 | 0 |
| `docs/changes/v0.5.3.md` | added | 4 | 0 |
| `docs/changes/v0.5.4.md` | added | 5 | 0 |
| `docs/changes/v0.5.5.md` | added | 8 | 0 |
| `docs/changes/v0.5.6.md` | added | 10 | 0 |
| `docs/changes/v0.5.7.md` | added | 14 | 0 |
| `docs/changes/v0.5.8.md` | added | 8 | 0 |
| `docs/command-line.md` | modified | 3 | 1 |
| `docs/differences.md` | modified | 2 | 1 |
| `docs/shared-libraries.md` | added | 109 | 0 |
| `docs/start-here.md` | modified | 2 | 1 |
| `docs/targets/a64-linux.md` | modified | 2 | 1 |
| `docs/targets/a64-macos.md` | modified | 1 | 1 |
| `docs/targets/wasm.md` | modified | 1 | 0 |
| `docs/targets/x64-linux.md` | modified | 2 | 1 |
| `docs/targets/x64-windows.md` | modified | 1 | 0 |

<details><summary>`docs/changes.md` (+0, -100 lines)</summary>

```diff
-# Changes
-
-## 0.5.7 (2026-12-30)
-
-- **Breaking, wasm32-wasi:** pointer parameters and return values of exported and imported functions are `i32`, no longer `i64`. JavaScript passes and receives them as Number: remove `BigInt(...)` around pointers and the `n` of pointer literals. `long long` values stay BigInt, and wasm64-wasi is unchanged (#542).
-- Several source files in one command: headers, macros, unnamed namespaces, statics and templates of one file no longer leak into another or get lost (#214, #247, #288, #386, #388, #389, #405, #406, #443, #456, #497, #518, #519, #520, #578, #680, #682, #698, #883, #884, #885, #917, #922, #923, #953, #955, #957, #1006, #1063, #1074, #1082, #1083, #1087, #1090, #1092, #1094, #1105, #1106, #1110, #1152, #1153).
-- More loops and straight-line code are vectorized, and many library functions are faster: byte loops, reductions, `!=` exits, `std::clamp`, `memmove`, `strcspn`, `ranges::copy`, `split`, `list::merge`, wide strings (#231, #233, #234, #483, #526, #539, #556, #797).
-- More Linux, macOS and Windows names: all arm64 `SYS_` numbers, `<linux/joystick.h>`, `mount`, source-specific multicast, AVX-512 intrinsics (#85, #279, #280, #281, #283, #294, #710, #744, #872, #875, #911, #931, #939, #940, #971, #1076, #1113, #1159).
-- Feature-test macros have the values of the features that the library provides (#701).
-- Where GCC and the C++ standard disagree, FTLC follows the standard. New in this release: a bit-field in `?:` is promoted first, so with `unsigned a : 3`, `c ? b.a : -1` is an `int`; `a[i++] += i` evaluates the right side first; `std::format_to_n` with a negative size writes nothing; a negative duration's sign comes before the first conversion of its format; a failed `osyncstream::emit` sets `badbit`; `layout_stride::is_exhaustive`; `variant::swap` with a valueless side. `-fstrict-std` keeps libstdc++'s library behavior (#755, #756, #809, #826, #828, #850, #860, #985, #988).
-- Invalid programs that compiled before and are now errors: copying a class whose copy is deleted, as in `H b = std::move(a);` with a destructor and a `std::unique_ptr` member (#1167); a missing `;` after a default member initializer, reported when the class is used (#979); an ambiguous unqualified `swap` (#983); `decltype` and `sizeof` of an overloaded function (#414); `std::variant` access by a type it holds twice (#1003); a concept defined as `a ? b : c` without parentheses (#488); `-mno-sse` on x86-64 (#84).
-- Fixed from 0.5.6: iterators of strings and vectors of a program's own character or element type no longer pick up the program's operator templates.
-- A class with a deleted copy constructor is passed and returned in memory; a delegating constructor that throws destroys a virtual base once; `[[assume(e)]]` inside a lambda keeps its captures; `std::format` of `stack`, `queue` and `priority_queue`.
-- Plugins that share a function tell themselves apart by `out.plugin` or `in.plugin`; `.userdata` holds their own data.
-- `remainder`, `remquo`, `ilogb`, `logb`, `ldexp` and their `float` forms are 1.5 to 3 times faster, and `fmod` with a large exponent gap 1.6 times.
-- Various bug fixes and performance improvements (#54, #88, #96, #99, #113, #260, #307, #315, #316, #344, #367, #369, #374, #419, #464, #465, #481, #489, #517, #525, #606, #617, #629, #637, #643, #647, #648, #655, #656, #658, #677, #712, #735, #740, #745, #747, #751, #752, #753, #760, #763, #764, #765, #766, #767, #768, #775, #778, #779, #780, #804, #805, #807, #808, #820, #825, #827, #830, #833, #835, #844, #845, #848, #878, #888, #904, #907, #908, #909, #913, #915, #916, #921, #924, #926, #933, #935, #948, #949, #951, #954, #958, #959, #962, #963, #974, #975, #977, #978, #981, #982, #990, #991, #992, #993, #994, #997, #998, #1000, #1001, #1002, #1032, #1034, #1035, #1036, #1042, #1043, #1044, #1045, #1046, #1047, #1048, #1049, #1050, #1052, #1053, #1054, #1056, #1058, #1060, #1064, #1068, #1070, #1071, #1073, #1075, #1078, #1079, #1080, #1081, #1084, #1085, #1086, #1088, #1091, #1093, #1095, #1097, #1100, #1104, #1107, #1108, #1109, #1112, #1116, #1117, #1118, #1119, #1120, #1121, #1122, #1124, #1125, #1126, #1127, #1128, #1129, #1130, #1131, #1132, #1133, #1136, #1137, #1139, #1141, #1142, #1143, #1144, #1145, #1146, #1149, #1151, #1158, #1160, #1161, #1163).
-
-## 0.5.6 (2026-12-30)
-
-- `std::string` (every character type) and `std::vector` members are ordinary overloaded member functions: a derived class's own overloads, `using` declarations, conversions and constraints choose as in GCC and Clang.
-- Their iterators are class types, no longer pointers: `char* p = s.begin();` becomes `char* p = s.data();`, and `v.erase(v.data() + i)` becomes `v.erase(v.begin() + i)`. Rebuild objects and libraries that exchange iterators.
-- `rbegin()` returns `std::reverse_iterator<iterator>` for every container (#32).
-- A false or ill-formed `static_assert` condition outside a template is an error (some were skipped) (#410). A condition FTLC cannot evaluate is still only a warning, `-Wstatic-assert-unchecked`; `-Werror=static-assert-unchecked` makes it an error.
-- Fewer copies when containers grow, insert and move; `std::cbrt` of the largest `long double` (#853); `wcwidth` and `wcswidth` give glibc 2.39's widths in UTF-8 locales.
-- A deleted member of a class derived from `std::vector` or `std::string` is an error when called; a string built from a range of class elements converts each one.
-- `-MF -` works with the build cache.
-- Various bug fixes and performance improvements.
-
-## 0.5.5 (2026-12-29)
-
-- Many more Linux library names: the `<linux/input.h>`, netlink, capability and `<linux/hidraw.h>` definitions, the extended-attribute calls, `dup3`, `waitid`, `copy_file_range`, `setns`, `unshare`, the `*64` file functions and others. `__has_include` finds the Linux headers the library provides.
-- `__builtin_clear_padding`, `__cxa_demangle`.
-- `std::print` and `std::println` are declared only with `<print>`.
-- A `switch` on a floating-point or pointer value is an error, as in GCC and Clang (it was a warning).
-- The release has FTLC itself as a WebAssembly module (experimental): `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm`.
-- Various bug fixes and performance improvements.
-
-## 0.5.4 (2026-12-29)
-
-- `musttail` (`__attribute__((musttail))`, `[[gnu::musttail]]`, `[[clang::musttail]]`): the call is a jump when all its arguments are passed in registers, at `-O0` too on x86-64 and WebAssembly; any other `musttail` call gets a `-Wmusttail` warning that says why.
-- An explicit `-O` on a command that links object files is the level of that link.
-- Various bug fixes and performance improvements.
-
-## 0.5.3 (2026-12-28)
-
-- More Linux library names: `close_range`, `mkdirat`, `fchmodat`, `preadv`, `pwritev`, `splice`, `sendfile`, `<linux/openat2.h>` and others.
-- Various bug fixes and performance improvements.
-
-## 0.5.2 (2026-12-28)
-
-- Various bug fixes and performance improvements.
-
-## 0.5.1 (2026-12-28)
-
-- Various bug fixes and performance improvements.
-
-## 0.5.0 (2026-12-28)
-
-- Static position-independent executables with `-pie`.
-- The C++17 Bessel functions (`std::cyl_bessel_j` and the others).
-- `[[likely]]` and `[[unlikely]]` on `case` labels, and `__builtin_expect` on a `switch` value, are honored.
-- arm64 Linux: `ftlc` and the programs it builds run on ARMv8.0 CPUs (Raspberry Pi 3 and 4); inline assembly for hints, barriers and system registers.
-- Various bug fixes and performance improvements.
-
-## 0.4.28 (2026-12-27)
-
-- Various bug fixes and performance improvements.
-
-## 0.4.27 (2026-12-27)
-
-- An executable for x64-windows.
-- Various bug fixes and performance improvements.
-
-## 0.4.26 (2026-12-26)
-
-- Various bug fixes and performance improvements.
-
-## 0.4.25 (2026-12-26)
-
-- Various bug fixes and performance improvements.
-
-## 0.4.24 (2026-12-26)
-
-- Various bug fixes and performance improvements.
-
-## 0.4.23 (2026-12-26)
-
-- Executables for a64-linux and a64-macos.
-- Various bug fixes and performance improvements.
-
-## 0.4.22 (2026-12-25)
-
-The first release.
-
-- A C23 and C++23 compiler with its own C and C++ libraries, in one static binary.
-- C23 with GNU extensions by default; C99, C11 and C17 with `-std=`. C++23; older `-std=c++` values compile as
-  C++23.
-- x86-64 Linux; arm64 Linux, macOS, Windows and WebAssembly (WASI) are experimental and built from source.
-
-News and later releases: https://rysana.com/ftlc/news
```

</details>

`docs/changes/v0.4.22.md` (+8, -0 lines):

```diff
+## 0.4.22 (2026-12-25)
+
+The first release.
+
+- A C23 and C++23 compiler with its own C and C++ libraries, in one static binary.
+- C23 with GNU extensions by default; C99, C11 and C17 with `-std=`. C++23; older `-std=c++` values compile as
+  C++23.
+- x86-64 Linux; arm64 Linux, macOS, Windows and WebAssembly (WASI) are experimental and built from source.
```

`docs/changes/v0.4.23.md` (+4, -0 lines):

```diff
+## 0.4.23 (2026-12-26)
+
+- Executables for a64-linux and a64-macos.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.4.24.md` (+3, -0 lines):

```diff
+## 0.4.24 (2026-12-26)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.4.25.md` (+3, -0 lines):

```diff
+## 0.4.25 (2026-12-26)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.4.26.md` (+3, -0 lines):

```diff
+## 0.4.26 (2026-12-26)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.4.27.md` (+4, -0 lines):

```diff
+## 0.4.27 (2026-12-27)
+
+- An executable for x64-windows.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.4.28.md` (+3, -0 lines):

```diff
+## 0.4.28 (2026-12-27)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.0.md` (+7, -0 lines):

```diff
+## 0.5.0 (2026-12-28)
+
+- Static position-independent executables with `-pie`.
+- The C++17 Bessel functions (`std::cyl_bessel_j` and the others).
+- `[[likely]]` and `[[unlikely]]` on `case` labels, and `__builtin_expect` on a `switch` value, are honored.
+- arm64 Linux: `ftlc` and the programs it builds run on ARMv8.0 CPUs (Raspberry Pi 3 and 4); inline assembly for hints, barriers and system registers.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.1.md` (+3, -0 lines):

```diff
+## 0.5.1 (2026-12-28)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.2.md` (+3, -0 lines):

```diff
+## 0.5.2 (2026-12-28)
+
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.3.md` (+4, -0 lines):

```diff
+## 0.5.3 (2026-12-28)
+
+- More Linux library names: `close_range`, `mkdirat`, `fchmodat`, `preadv`, `pwritev`, `splice`, `sendfile`, `<linux/openat2.h>` and others.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.4.md` (+5, -0 lines):

```diff
+## 0.5.4 (2026-12-29)
+
+- `musttail` (`__attribute__((musttail))`, `[[gnu::musttail]]`, `[[clang::musttail]]`): the call is a jump when all its arguments are passed in registers, at `-O0` too on x86-64 and WebAssembly; any other `musttail` call gets a `-Wmusttail` warning that says why.
+- An explicit `-O` on a command that links object files is the level of that link.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.5.md` (+8, -0 lines):

```diff
+## 0.5.5 (2026-12-29)
+
+- Many more Linux library names: the `<linux/input.h>`, netlink, capability and `<linux/hidraw.h>` definitions, the extended-attribute calls, `dup3`, `waitid`, `copy_file_range`, `setns`, `unshare`, the `*64` file functions and others. `__has_include` finds the Linux headers the library provides.
+- `__builtin_clear_padding`, `__cxa_demangle`.
+- `std::print` and `std::println` are declared only with `<print>`.
+- A `switch` on a floating-point or pointer value is an error, as in GCC and Clang (it was a warning).
+- The release has FTLC itself as a WebAssembly module (experimental): `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm`.
+- Various bug fixes and performance improvements.
```

`docs/changes/v0.5.6.md` (+10, -0 lines):

```diff
+## 0.5.6 (2026-12-30)
+
+- `std::string` (every character type) and `std::vector` members are ordinary overloaded member functions: a derived class's own overloads, `using` declarations, conversions and constraints choose as in GCC and Clang.
+- Their iterators are class types, no longer pointers: `char* p = s.begin();` becomes `char* p = s.data();`, and `v.erase(v.data() + i)` becomes `v.erase(v.begin() + i)`. Rebuild objects and libraries that exchange iterators.
+- `rbegin()` returns `std::reverse_iterator<iterator>` for every container (#32).
+- A false or ill-formed `static_assert` condition outside a template is an error (some were skipped) (#410). A condition FTLC cannot evaluate is still only a warning, `-Wstatic-assert-unchecked`; `-Werror=static-assert-unchecked` makes it an error.
+- Fewer copies when containers grow, insert and move; `std::cbrt` of the largest `long double` (#853); `wcwidth` and `wcswidth` give glibc 2.39's widths in UTF-8 locales.
+- A deleted member of a class derived from `std::vector` or `std::string` is an error when called; a string built from a range of class elements converts each one.
+- `-MF -` works with the build cache.
+- Various bug fixes and performance improvements.
```

<details><summary>`docs/changes/v0.5.7.md` (+14, -0 lines)</summary>

```diff
+## 0.5.7 (2026-12-30)
+
+- **Breaking, wasm32-wasi:** pointer parameters and return values of exported and imported functions are `i32`, no longer `i64`. JavaScript passes and receives them as Number: remove `BigInt(...)` around pointers and the `n` of pointer literals. `long long` values stay BigInt, and wasm64-wasi is unchanged (#542).
+- Several source files in one command: headers, macros, unnamed namespaces, statics and templates of one file no longer leak into another or get lost (#214, #247, #288, #386, #388, #389, #405, #406, #443, #456, #497, #518, #519, #520, #578, #680, #682, #698, #883, #884, #885, #917, #922, #923, #953, #955, #957, #1006, #1063, #1074, #1082, #1083, #1087, #1090, #1092, #1094, #1105, #1106, #1110, #1152, #1153).
+- More loops and straight-line code are vectorized, and many library functions are faster: byte loops, reductions, `!=` exits, `std::clamp`, `memmove`, `strcspn`, `ranges::copy`, `split`, `list::merge`, wide strings (#231, #233, #234, #483, #526, #539, #556, #797).
+- More Linux, macOS and Windows names: all arm64 `SYS_` numbers, `<linux/joystick.h>`, `mount`, source-specific multicast, AVX-512 intrinsics (#85, #279, #280, #281, #283, #294, #710, #744, #872, #875, #911, #931, #939, #940, #971, #1076, #1113, #1159).
+- Feature-test macros have the values of the features that the library provides (#701).
+- Where GCC and the C++ standard disagree, FTLC follows the standard. New in this release: a bit-field in `?:` is promoted first, so with `unsigned a : 3`, `c ? b.a : -1` is an `int`; `a[i++] += i` evaluates the right side first; `std::format_to_n` with a negative size writes nothing; a negative duration's sign comes before the first conversion of its format; a failed `osyncstream::emit` sets `badbit`; `layout_stride::is_exhaustive`; `variant::swap` with a valueless side. `-fstrict-std` keeps libstdc++'s library behavior (#755, #756, #809, #826, #828, #850, #860, #985, #988).
+- Invalid programs that compiled before and are now errors: copying a class whose copy is deleted, as in `H b = std::move(a);` with a destructor and a `std::unique_ptr` member (#1167); a missing `;` after a default member initializer, reported when the class is used (#979); an ambiguous unqualified `swap` (#983); `decltype` and `sizeof` of an overloaded function (#414); `std::variant` access by a type it holds twice (#1003); a concept defined as `a ? b : c` without parentheses (#488); `-mno-sse` on x86-64 (#84).
+- Fixed from 0.5.6: iterators of strings and vectors of a program's own character or element type no longer pick up the program's operator templates.
+- A class with a deleted copy constructor is passed and returned in memory; a delegating constructor that throws destroys a virtual base once; `[[assume(e)]]` inside a lambda keeps its captures; `std::format` of `stack`, `queue` and `priority_queue`.
+- Plugins that share a function tell themselves apart by `out.plugin` or `in.plugin`; `.userdata` holds their own data.
+- `remainder`, `remquo`, `ilogb`, `logb`, `ldexp` and their `float` forms are 1.5 to 3 times faster, and `fmod` with a large exponent gap 1.6 times.
+- Various bug fixes and performance improvements (#54, #88, #96, #99, #113, #260, #307, #315, #316, #344, #367, #369, #374, #419, #464, #465, #481, #489, #517, #525, #606, #617, #629, #637, #643, #647, #648, #655, #656, #658, #677, #712, #735, #740, #745, #747, #751, #752, #753, #760, #763, #764, #765, #766, #767, #768, #775, #778, #779, #780, #804, #805, #807, #808, #820, #825, #827, #830, #833, #835, #844, #845, #848, #878, #888, #904, #907, #908, #909, #913, #915, #916, #921, #924, #926, #933, #935, #948, #949, #951, #954, #958, #959, #962, #963, #974, #975, #977, #978, #981, #982, #990, #991, #992, #993, #994, #997, #998, #1000, #1001, #1002, #1032, #1034, #1035, #1036, #1042, #1043, #1044, #1045, #1046, #1047, #1048, #1049, #1050, #1052, #1053, #1054, #1056, #1058, #1060, #1064, #1068, #1070, #1071, #1073, #1075, #1078, #1079, #1080, #1081, #1084, #1085, #1086, #1088, #1091, #1093, #1095, #1097, #1100, #1104, #1107, #1108, #1109, #1112, #1116, #1117, #1118, #1119, #1120, #1121, #1122, #1124, #1125, #1126, #1127, #1128, #1129, #1130, #1131, #1132, #1133, #1136, #1137, #1139, #1141, #1142, #1143, #1144, #1145, #1146, #1149, #1151, #1158, #1160, #1161, #1163).
```

</details>

`docs/changes/v0.5.8.md` (+8, -0 lines):

```diff
+## 0.5.8 (2026-12-30)
+
+- `dlopen`, `dlsym`, `dlclose`, `dlerror` and `dladdr` load shared libraries, experimental: on Linux in a program built with `-fdlopen`, which starts through glibc's loader (the approach is Jeff McGlynn's), and on macOS and Windows in every program (#1061, #1205; partly #1165, #496).
+- Loaded libraries can call the program back, also from threads of their own; `__builtin_ftl_callback` converts a function pointer that the library gets inside a struct or as a `void*`.
+- Calls into outside code pass `float` arguments and small return values right, and mixed integer and floating-point arguments on Windows.
+- Programs that do not load libraries are unchanged.
+- Several source files in one command: a header's `static` variable template, a local class or lambda in a header's `static` function, and the address of a `static` function template belong to each file.
+- `std::flat_map` and `std::flat_set` deduce their arguments from iterators, ranges and initializer lists. `__cpp_lib_flat_map` and `__cpp_lib_flat_set` are not defined until the containers take container parameters.
```

`docs/command-line.md` (+3, -1 lines):

```diff
-`-lm`, `-lpthread`, `-lstdc++` need nothing; any other library: add its sources.
+ftlc -fdlopen -o app main.c # Linux: a program that can open shared libraries (experimental)
+`-lm`, `-lpthread`, `-ldl`, `-lstdc++` need nothing; any other library: add its sources. `-ldl` alone does not
+make `dlopen` work on Linux: that takes `-fdlopen` ([shared-libraries.md](shared-libraries.md)).
```

`docs/differences.md` (+2, -1 lines):

```diff
-  No shared libraries; `dlopen` returns null.
+  No shared libraries at link time; `dlopen` works on macOS and Windows, and on Linux with `-fdlopen`
+  ([shared-libraries.md](shared-libraries.md), experimental).
```

<details><summary>`docs/shared-libraries.md` (+109, -0 lines)</summary>

```diff
+# Shared libraries (experimental)
+
+A program can open a shared library with `dlopen` and call its functions: a graphics driver, BLAS, a plugin, a library
+that exists only as a binary. `<dlfcn.h>` has `dlopen`, `dlsym`, `dlclose`, `dlerror` and `dladdr` on every target.
+
+    void* lib = dlopen("libopenblas.so.0", RTLD_NOW);
+    auto ddot = (double (*)(int, const double*, int, const double*, int))dlsym(lib, "cblas_ddot");
+
+| | Flag | How it works |
+|---|---|---|
+| Linux (x86-64, arm64) | `-fdlopen` | The program starts through glibc's loader and needs glibc, not musl (Alpine) |
+| macOS | none | `dlopen` is the system's; a framework is opened by its path (`/System/Library/Frameworks/Accelerate.framework/Accelerate`) |
+| Windows | none | `LoadLibraryExW` and `GetProcAddress`; `RTLD_DEFAULT` searches the modules that are loaded |
+| WebAssembly | none | No loading: `dlopen` returns null and `dlerror` says why |
+
+This is new and experimental. It has not been extensively tested across many machines.
+
+Without `-fdlopen` a Linux program stays static, `dlopen` returns null and `dlerror` says why. `-ldl` alone changes
+nothing. Give the flag when compiling or when linking; `-fno-dlopen` at the link turns it off. With it, `-pie` and
+`-static` have no effect (the compiler warns): the program is a dynamic executable at a fixed address.
+
+## What a call can pass
+
+Numbers and pointers: up to 8 floating-point arguments and up to 15 others on Linux and macOS, any number on Windows.
+`printf`-style functions (`curl_easy_setopt`) work too; on macOS they take up to 7 arguments after the fixed ones. On
+macOS, arguments after the eighth integer must each fall on an 8-byte boundary, as they do in `cblas_dgemm`.
+
+A call to a loaded function that takes or returns a struct or union by value (`div`, `ldiv`), `__int128`,
+`long double` (except on macOS) or a reference result ends the program with a message.
+
+## Callbacks
+
+A library can call the program's functions, also from threads of its own. A function pointer of FTLC's holds a small
+number, not an address; an argument whose type is a function pointer is converted on its way to the library:
+
+    qsort_of_the_library(v, n, sizeof *v, compare);
+
+Where the type does not show it, in a struct or as a `void*`, convert it with `__builtin_ftl_callback`:
+
+    info.pfnUserCallback = __builtin_ftl_callback(on_message);
+    act.sa_sigaction = __builtin_ftl_callback(on_signal);  // a struct sigaction given to the library's sigaction
+    register_handler((void*)__builtin_ftl_callback(on_event));
+
+A table of function pointers that a library fills in or reads is the same case. A program that embeds SQLite and
+loads a stock extension wraps the entries the extension calls, for example
+`api.create_function = __builtin_ftl_callback(my_create_function);`: without that, the extension's first call through
+the table ends the program as described next.
+
+Without it the library jumps to the small number and the program ends with SIGSEGV. On Linux it first prints
+
+    ftlc: a library called the program through a function pointer FTLC did not convert for it (one in a struct, such as sa_sigaction): pass it through __builtin_ftl_callback
+
+unless the program has a SIGSEGV handler of its own.
+
+A callback takes and returns what a call can. It cannot be variadic, and an exception that leaves it ends the program.
+If the library hands the pointer back, it is an address: it can be called, but does not compare equal to the
+function. `thread_local` objects work in it, also on a thread that the library made: their destructors run when it
+ends.
+
+## Two C libraries in one process
+
+The library sees the system's C library, the program FTLC's. Each keeps its own state:
+
+- **Memory goes back to the side that gave it.** A string from the library's `strdup` is freed with the library's
+  `free`, found with `dlsym`; FTLC's `free` ignores it (a leak), and glibc's `free` of FTLC's memory ends the program.
+
+      char* (*lib_strdup)(const char*) = dlsym(RTLD_DEFAULT, "strdup");
+      void (*lib_free)(void*) = dlsym(RTLD_DEFAULT, "free");
+      char* s = lib_strdup("x");
+      lib_free(s);
+
+- A `FILE*` cannot cross: the program's `stdout` given to the library's `fprintf` crashes it.
+- `dlsym(RTLD_DEFAULT, "printf")` (or `"malloc"`) finds the system's, not FTLC's: that `printf` writes through its own
+  `stdout` buffer, so its output can come out of order with the program's.
+- `errno`, the locale (`setlocale`) and the environment are separate: the program's `setenv` is not seen by the
+  library's `getenv`, nor by a process that the library starts.
+- Library destructors and `atexit` handlers run at exit.
+
+## Linux
+
+- `LD_LIBRARY_PATH`, `LD_PRELOAD` and the other loader variables act as for any glibc program: a preloaded library
+  can replace the functions the program reaches through glibc, `dlopen` and `exit` included.
+- A `-fdlopen` program is less hardened than a static one: it is not a PIE, has no read-only relocations (RELRO), and
+  keeps glibc's addresses in memory at fixed places.
+- At exit the program's `atexit` handlers and static destructors run as one block: a library's handler registered
+  after start-up runs before all of them, and library destructors run after.
+- A thread given its own stack (`pthread_attr_setstack`) needs room there for the program's `thread_local` data.
+- `-fprofile-generate` writes no profile from a `-fdlopen` program.
+- glibc only: on musl systems the program does not start.
+
+## Windows
+
+- Names are DLL names (`"zlib1.dll"`, `"user32.dll"`), not `libfoo.so`.
+- A name without a slash or backslash is looked for in the program's directory, System32 and the directories added
+  with `AddDllDirectory`; not in the current directory or `PATH`. To load from elsewhere give a path:
+  `dlopen("./foo.dll", ...)` or a full path.
+- `dlopen(NULL)` gives the program's own module, so `dlsym` on it finds only the program's exports. `RTLD_NEXT` acts
+  as `RTLD_DEFAULT`, and `dladdr` gives the file and base but no symbol name.
+- `long` is 64 bits in an FTLC program on Windows and 32 bits in a native DLL: declare a DLL's `long` parameters and
+  results as `int` (or `int32_t`) on the FTLC side.
+- Windows 7 or later (Windows 7 with update KB2533623, for the search order above).
+
+## Limits
+
+- C functions only: no C++ classes, and no exception crosses the border.
+- Libraries that expect symbols from the program (`-rdynamic`: a Lua C module in a program with Lua built in) do not
+  load.
+- FTLC does not link shared libraries: `-lfoo` and `libfoo.so` on the command line still need the library's source,
+  and FTLC writes no shared libraries (`-shared`).
```

</details>

`docs/start-here.md` (+2, -1 lines):

```diff
-- [For coding agents](agents.md), [changes](changes.md)
+- [Shared libraries](shared-libraries.md): `dlopen` (experimental).
+- [For coding agents](agents.md), [changes](changes/)
```

`docs/targets/a64-linux.md` (+2, -1 lines):

```diff
-- Output: a static ELF executable; with `-pie` a static PIE, loaded at a random address.
+- Output: a static ELF executable; with `-pie` a static PIE, loaded at a random address; with `-fdlopen`
+  (experimental) one that can open [shared libraries](../shared-libraries.md).
```

`docs/targets/a64-macos.md` (+1, -1 lines):

```diff
-- No `-S`, no dylibs, no other compilers' objects.
+- No `-S`, no linking with dylibs ([`dlopen`](../shared-libraries.md) opens them), no other compilers' objects.
```

`docs/targets/wasm.md` (+1, -0 lines):

```diff
+- No [shared libraries](../shared-libraries.md): `dlopen` returns null.
```

`docs/targets/x64-linux.md` (+2, -1 lines):

```diff
-- Output: a static ELF executable; with `-pie` a static PIE, which the kernel loads at a random address.
+- Output: a static ELF executable; with `-pie` a static PIE, which the kernel loads at a random address; with `-fdlopen`
+  (experimental) one that can open [shared libraries](../shared-libraries.md).
```

`docs/targets/x64-windows.md` (+1, -0 lines):

```diff
+- `dlopen` and `dlsym` open DLLs ([shared-libraries.md](../shared-libraries.md)).
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (53 files).

Plugins: no difference (19 files in 6 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.7 0.5.8 -- .github/`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `.github/workflows/release.yml` | modified | 4 | 2 |

`.github/workflows/release.yml` (+4, -2 lines):

```diff
-            --title "FTLC $VERSION" $pre \
-            --notes "Install: \`curl -fsSL https://ftlc.sh | bash\`. News: https://rysana.com/ftlc/news. Licenses: LICENSE, apache-2.0.txt (third-party parts of the runtime)."
+          # The notes are exactly this version's file, docs/changes/v<version>.md.
+          notes=docs/changes/v$VERSION.md
+          if [ ! -f "$notes" ]; then notes=notes.md; echo "FTLC $VERSION" > notes.md; fi
+            --title "FTLC $VERSION" $pre --notes-file "$notes"
```
