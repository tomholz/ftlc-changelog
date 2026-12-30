# FTLC 0.5.6: scripted record

Facts that a script read from the source of tags `0.5.5` and `0.5.6` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.6` |
| Previous release | `0.5.5` |
| Tag commit | `825858951bcc5445ef3fbf75196cb153b28b83dc` |
| Commit time (UTC) | 2026-12-30T07:46:41Z |
| Published on GitHub (UTC) | 2026-12-30T07:48:05Z |
| Commit to publication | 1 min 24 s |
| Since the previous release's commit | 17 h 46 min |
| Since the previous release's publication | 17 h 45 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `wasm32-wasi`, `wasm64-wasi`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 502 | `aaffa49233b6224e` |
| `ftlc-a64-linux` | 22800736 | `9345ec767622d873` |
| `ftlc-a64-macos` | 23717088 | `5bf019b20896358a` |
| `ftlc-wasm32-wasi.wasm` | 24666301 | `2d43871b44c7b164` |
| `ftlc-wasm64-wasi.wasm` | 23900523 | `0d05a8fc033769d0` |
| `ftlc-x64-linux` | 29448416 | `91c97fe194d2c23e` |
| `ftlc-x64-windows` | 28694528 | `12ba1d3af1ddb70a` |
| `latest.txt` | 6 | `f669b5e9183901b7` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.6 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.5 0.5.6` (renames detected by git at its default similarity).

**71 files changed, 2389 lines added, 1984 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 27 | 1294 | 1304 |
| optimizer | src/ir/ | 7 | 39 | 32 |
| code-generators | src/arch/, src/backend/ | 1 | 6 | 1 |
| driver | src/driver/ | 1 | 4 | 3 |
| library-cxx | src/rt/prelude/ | 23 | 914 | 580 |
| library-c-runtime | src/rt/ (other) | 5 | 95 | 36 |
| source-top | src/ (files) | 2 | 2 | 1 |
| plugins | plugins/ | 2 | 15 | 20 |
| docs | docs/ | 2 | 14 | 1 |
| top-level | other files | 1 | 6 | 6 |

- Files added (1): `src/front/sema_owning.cpp`

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/front/sema_library.cpp` | 182 | 562 |
| `src/front/sema_owning.cpp` | 640 | 0 |
| `src/rt/prelude/exceptions.hpp` | 286 | 33 |
| `src/front/sema_exprs.cpp` | 28 | 175 |
| `src/rt/prelude/type_traits.hpp` | 129 | 62 |
| `src/rt/prelude/regex.hpp` | 96 | 81 |
| `src/front/parse_exprs.cpp` | 80 | 94 |
| `src/rt/prelude/array_optional.hpp` | 63 | 105 |
| `src/rt/prelude/algorithm.hpp` | 71 | 57 |
| `src/rt/prelude/alloc_containers.hpp` | 68 | 55 |

<details><summary>Size of tag 0.5.6 by subsystem (364 files, 283079 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 51 | 104688 | 5142244 |
| optimizer | src/ir/ | 58 | 51506 | 2297763 |
| code-generators | src/arch/, src/backend/ | 33 | 24793 | 1143755 |
| object-formats | src/os/ | 5 | 1994 | 89180 |
| driver | src/driver/ | 9 | 7106 | 330245 |
| plugin-support | src/plugin/ | 10 | 4343 | 177934 |
| support | src/support/ | 16 | 5734 | 218633 |
| library-cxx | src/rt/prelude/ | 42 | 45412 | 2436597 |
| library-c-runtime | src/rt/ (other) | 39 | 29998 | 1373720 |
| training-programs | src/tools/train/ | 53 | 1430 | 47572 |
| build-tools | src/tools/ (other) | 3 | 452 | 19744 |
| source-top | src/ (files) | 3 | 353 | 13641 |
| plugins | plugins/ | 19 | 3922 | 165956 |
| docs | docs/ | 17 | 1062 | 58210 |
| github | .github/ | 3 | 203 | 9357 |
| top-level | other files | 3 | 83 | 4115 |
| **all** |  | 364 | 283079 | 13528666 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (182 lines, 88 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 246, 2: 73, 4: 1.

Every option spelling has the same exit status and first line as before.

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

No difference: 105 entries in `accepted_f_options`, 248 option-like literals.

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 43 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1693 different texts (error: 1314, note: 252, warning: 127) from 2083 calls, 1967 of them with a literal text.

<details><summary>Texts added (6)</summary>

```text
error: call to deleted function: std::vector<bool>::data
error: internal: stale container member selection
error: no matching constructor of 'std::string'
error: no member named '{}' in 'std::{}'
error: no viable overloaded '{}=': the object of type '{}' is const
error: non-static member function must be called
```

</details>

<details><summary>Texts removed (14)</summary>

```text
error: ambiguous constructor: the argument converts to a string and to a const char*
error: ambiguous overload: the argument converts to a char and to a string
error: ambiguous overload: the argument converts to a const char* and to a count
error: ambiguous overload: the argument converts to a string and to a const char*
error: bad fill value
error: no matching constructor: the argument converts to neither a string nor a string view
error: no matching function: the argument converts to a char, not to a string
error: no matching function: the argument converts to a string, not to a char
error: no matching function: the argument converts to neither a string nor a string view
error: no matching function: the argument has no conversion to a const char*
error: no matching function: the argument has no implicit conversion to a string
error: no matching member function for call to 'push_back' (it takes one character)
error: no member named '{}' in 'std::string'
error: no member named '{}' in 'std::vector'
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
| `//@section` names | 147 |

No name was added or removed.

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2163 definitions, 1371 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/runtime/string.c` |  |  | +0, -4 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4829 | 6 | 12 |
| C library and runtime | 3817 | 0 | 9 |

- C++ library: new identifiers (6): `drops`, `is_scoped_enum`, `lib_owning_ops`, `lib_owning_rev`, `part`, `safe_move`
- C++ library: identifiers gone (12): `lib_make_rev`, `lib_str_contains`, `lib_str_ends_with`, `lib_str_find_of`, `lib_str_find_of_n`, `lib_str_remove_prefix`, `lib_str_remove_suffix`, `lib_str_resize`, `lib_str_rfind`, `lib_str_starts_with`, `lib_vec_reverse_types`, `lib_vec_types`
- C library and runtime: identifiers gone (9): `rt_str_append_sub`, `rt_str_cmp_raw`, `rt_str_cmp_sub`, `rt_str_find_char`, `rt_str_find_cstr`, `rt_str_find_raw`, `rt_str_reserve`, `rt_str_shrink`, `rt_str_splice`

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 431 | 0 | 0 | 2 |
| C++ | 826 | 0 | 0 | 2 |

- C: value changed (2): `__FTLC_PATCHLEVEL__: 5 -> 6`, `__VERSION__: "ftlc 0.5.5" -> "ftlc 0.5.6"`
- C++: value changed (2): `__FTLC_PATCHLEVEL__: 5 -> 6`, `__VERSION__: "ftlc 0.5.5" -> "ftlc 0.5.6"`

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

No difference: 173 entries.

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 39 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.5.6` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.6/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.6 (2026-12-30)**
>
> - `std::string` (every character type) and `std::vector` members are ordinary overloaded member functions: a derived class's own overloads, `using` declarations, conversions and constraints choose as in GCC and Clang.
> - Their iterators are class types, no longer pointers: `char* p = s.begin();` becomes `char* p = s.data();`, and `v.erase(v.data() + i)` becomes `v.erase(v.begin() + i)`. Rebuild objects and libraries that exchange iterators.
> - `rbegin()` returns `std::reverse_iterator<iterator>` for every container (\#32).
> - A false or ill-formed `static_assert` condition outside a template is an error (some were skipped) (\#410). A condition FTLC cannot evaluate is still only a warning, `-Wstatic-assert-unchecked`; `-Werror=static-assert-unchecked` makes it an error.
> - Fewer copies when containers grow, insert and move; `std::cbrt` of the largest `long double` (\#853); `wcwidth` and `wcswidth` give glibc 2.39's widths in UTF-8 locales.
> - A deleted member of a class derived from `std::vector` or `std::string` is an error when called; a string built from a range of class elements converts each one.
> - `-MF -` works with the build cache.
> - Various bug fixes and performance improvements.

- Issue numbers in the section (`#n`) (3): `32`, `410`, `853`

The sections of earlier releases are the same as in tag `0.5.5`.

### Documentation files

Source: `git diff -U0 0.5.5 0.5.6 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 11 | 0 |
| `docs/differences.md` | modified | 3 | 1 |

`docs/changes.md` (+11, -0 lines):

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
+
```

`docs/differences.md` (+3, -1 lines):

```diff
-- `rbegin()` returns the container's own type, not `std::reverse_iterator<iterator>`.
+- `std::string::iterator` and `std::vector<char>::iterator` are one type (as in libc++); `std::reverse_iterator` of
+  a trivially copyable iterator is trivially copyable.
+- `std::formatter` for `std::vector<bool>::reference` needs `<format>`.
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (53 files).

- Plugin files changed (2): `regex/re.cpp`, `sql/sql.cpp`

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.5 0.5.6 -- .github/`, per file.

No file under `.github/` differs.
