# FTLC 0.5.7: scripted record

Facts that a script read from the source of tags `0.5.6` and `0.5.7` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.7` |
| Previous release | `0.5.6` |
| Tag commit | `b4d0130073301882fcef1bbd54048f210fa94761` |
| Commit time (UTC) | 2026-12-30T15:22:43Z |
| Published on GitHub (UTC) | 2026-12-30T15:24:23Z |
| Commit to publication | 1 min 40 s |
| Since the previous release's commit | 7 h 36 min |
| Since the previous release's publication | 7 h 36 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `wasm32-wasi`, `wasm64-wasi`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 502 | `fd27678f664c4ea0` |
| `ftlc-a64-linux` | 23411008 | `013c20fe51445d0a` |
| `ftlc-a64-macos` | 24345264 | `6e631cd81f2c72f7` |
| `ftlc-wasm32-wasi.wasm` | 25244026 | `48d64f8c77780787` |
| `ftlc-wasm64-wasi.wasm` | 24473861 | `1d1917a436516612` |
| `ftlc-x64-linux` | 30171648 | `b8077dbda8b93850` |
| `ftlc-x64-windows` | 29399552 | `1c1e526f744c9216` |
| `latest.txt` | 6 | `79d7614c17275d8e` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.7 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.6 0.5.7` (renames detected by git at its default similarity).

**126 files changed, 4172 lines added, 1352 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 28 | 1359 | 369 |
| optimizer | src/ir/ | 15 | 500 | 99 |
| code-generators | src/arch/, src/backend/ | 7 | 180 | 37 |
| object-formats | src/os/ | 3 | 26 | 9 |
| driver | src/driver/ | 3 | 38 | 21 |
| plugin-support | src/plugin/ | 7 | 22 | 11 |
| library-cxx | src/rt/prelude/ | 34 | 1309 | 559 |
| library-c-runtime | src/rt/ (other) | 24 | 712 | 239 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 3 | 19 | 1 |
| top-level | other files | 1 | 6 | 6 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/front/preprocess.cpp` | 320 | 37 |
| `src/front/sema_templates.cpp` | 208 | 53 |
| `src/rt/runtime/math.c` | 115 | 67 |
| `src/front/parse_decls.cpp` | 125 | 39 |
| `src/ir/vectorize.cpp` | 118 | 34 |
| `src/ir/slp.cpp` | 130 | 16 |
| `src/front/parser.cpp` | 100 | 37 |
| `src/front/sema_overload.cpp` | 83 | 46 |
| `src/rt/arch/x64.c` | 116 | 8 |
| `src/rt/prelude/locale.hpp` | 80 | 44 |

<details><summary>Size of tag 0.5.7 by subsystem (364 files, 285899 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 51 | 105678 | 5210575 |
| optimizer | src/ir/ | 58 | 51907 | 2320932 |
| code-generators | src/arch/, src/backend/ | 33 | 24936 | 1152316 |
| object-formats | src/os/ | 5 | 2011 | 89907 |
| driver | src/driver/ | 9 | 7123 | 331664 |
| plugin-support | src/plugin/ | 10 | 4354 | 178476 |
| support | src/support/ | 16 | 5734 | 218633 |
| library-cxx | src/rt/prelude/ | 42 | 46162 | 2482103 |
| library-c-runtime | src/rt/ (other) | 39 | 30471 | 1394746 |
| training-programs | src/tools/train/ | 53 | 1430 | 47572 |
| build-tools | src/tools/ (other) | 3 | 452 | 19744 |
| source-top | src/ (files) | 3 | 353 | 13641 |
| plugins | plugins/ | 19 | 3922 | 165956 |
| docs | docs/ | 17 | 1080 | 62710 |
| github | .github/ | 3 | 203 | 9357 |
| top-level | other files | 3 | 83 | 4115 |
| **all** |  | 364 | 285899 | 13702447 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (182 lines, 88 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 248, 2: 71, 4: 1.

| Option | Before | After | First line of the error output after |
| --- | --- | --- | --- |
| `-fcaret-diagnostics` | 2 | 0 |  |
| `-fno-caret-diagnostics` | 2 | 0 |  |
| `-fno-objc-arc` | 2 | 0 |  |
| `-fobjc-arc` | 2 | 0 |  |
| `-mno-sse` | 0 | 2 | `ftlc: error: '-mno-sse': FTLC does not support x86-64 code without SSE2` |
| `-mno-sse2` | 0 | 2 | `ftlc: error: '-mno-sse2': FTLC does not support x86-64 code without SSE2` |

<details><summary>Same exit status, other first line of the error output (1)</summary>

```diff
-framework (exit status 2)
-ftlc: error: '-framework': not an option FTLC knows (FTLC accepts the -f options it implements and those that change nothing in its output)
+ftlc: error: '-framework': FTLC does not support Objective-C and Apple's frameworks yet
```

</details>

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

- `accepted_f_options` (107 entries), added (2): `-f[no-]caret-diagnostics`, `-f[no-]objc-arc`
- Option-like literals in the driver (253, approximate), added (5): `--stack`, `--stack=`, `-framework`, `-mno-sse`, `-mno-sse2`

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

- Mentioned, added (4): `FTLC_CHECK_TARGET_IR`, `FTLC_STRUCT_DISPATCH`, `FTLC_STRUCT_STATS`, `FTLC_STRUCT_VERIFY`

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

No difference: 79 entries, 78 different `-W` names.

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1707 different texts (error: 1328, note: 252, warning: 127) from 2102 calls, 1986 of them with a literal text.

<details><summary>Texts added (14)</summary>

```text
error: '%s': FTLC does not support x86-64 code without SSE2
error: '%s': expected --stack,<bytes>, at least 65536
error: '--stack': expected --stack,<bytes>
error: '-framework': FTLC does not support Objective-C and Apple's frameworks yet
error: 'decltype' cannot name the type of an overloaded function
error: 'visit' requires the visitor to return the same type for every alternative
error: '{}': import_module("*") needs the address to call as its first parameter
error: a conditional expression in a concept needs parentheses
error: a control or debug register only in 'mov' with a 64-bit register
error: conflicting types for '{}' (it returns '{}', declared before with '{}')
error: invalid application of 'sizeof' to an overloaded function
error: redefinition of '{}' as a different kind of entity: a concept
error: redefinition of concept '{}' as a different kind of entity
error: type occurs more than once in the variant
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

<details><summary>`//@section` names, added (13)</summary>

```text
arpa/inet.h
cstdlib
mach/thread_act.h
mach/thread_policy.h
net/route.h
netinet/icmp6.h
netinet/igmp.h
netinet/in.h
netinet/ip.h
netinet/ip6.h
netinet/ip_icmp.h
resolv.h
stdlib.h
```

</details>

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2184 definitions, 1387 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/arch/x64.c` |  |  | +4, -0 |
| `src/rt/os/linux.c` | `mount`, `umount`, `umount2` |  | +0, -0 |
| `src/rt/os/macos.c` | `backtrace`, `backtrace_symbols`, `pthread_get_stackaddr_np`, `pthread_get_stacksize_np`, `pthread_mach_thread_np` |  | +0, -0 |
| `src/rt/runtime/malloc.c` | `malloc_trim`, `mallopt` |  | +1, -0 |
| `src/rt/runtime/posix.c` | `IN6_IS_ADDR_MC_GLOBAL`, `IN6_IS_ADDR_MC_LINKLOCAL`, `IN6_IS_ADDR_MC_NODELOCAL`, `IN6_IS_ADDR_MC_ORGLOCAL`, `IN6_IS_ADDR_MC_SITELOCAL` |  | +0, -0 |
| `src/rt/runtime/posix_more.c` | `getlogin_r` |  | +0, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4903 | 76 | 2 |
| C library and runtime | 3865 | 48 | 0 |

<details><summary>C++ library: new identifiers (76)</summary>

```text
CD
Ctr
Size
active_count
affinity_tag
compressions
compressor_page_count
consteval
coshl
cow_faults
cvtepu32_pd
cvtepu32_ps
cvttps_epu32
decompressions
external_page_count
faults
free_count
gr_group
gr_interface
group_req
group_source_req
gsr_group
gsr_interface
gsr_source
hits
host_flavor_t
host_info64_t
host_page_size
host_statistics64
host_t
imr_address
imr_ifindex
imr_interface
imr_multiaddr
imr_sourceaddr
in_addr
inactive_count
internal_page_count
ip_mreq_source
ip_mreqn
l0
ll
lookups
mach_host_self
mon
nt
pageins
pageouts
permutexvar_epi8
purgeable_count
purges
reactivations
sendfile
sinhl
sockaddr_storage
speculative_count
swapins
swapouts
swapped_count
tanl
thread_affinity_policy
thread_affinity_policy_data_t
thread_affinity_policy_t
thread_array_t
thread_policy_flavor_t
thread_policy_set
thread_policy_t
throttled_count
total_uncompressed_pages_in_compressor
unsigned_num
vm_allocate
vm_statistics64
vm_statistics64_data_t
vm_statistics64_t
wire_count
zero_fill_count
```

</details>

- C++ library: identifiers gone (2): `strcasecmp`, `yes`

<details><summary>C library and runtime: new identifiers (48)</summary>

```text
IN6_IS_ADDR_MC_GLOBAL
IN6_IS_ADDR_MC_LINKLOCAL
IN6_IS_ADDR_MC_NODELOCAL
IN6_IS_ADDR_MC_ORGLOCAL
IN6_IS_ADDR_MC_SITELOCAL
PTHREAD_STACK_MIN
RFMA
af_alg_iv
backtrace
backtrace_symbols
coef
d_namlen
getlogin_r
ivlen
js_corr
js_event
lit
longest
malloc_trim
mallopt
mount
name_end
nosubs
number
plus
pthread_get_stackaddr_np
pthread_get_stacksize_np
pthread_mach_thread_np
sa_len
salg_family
salg_feat
salg_mask
salg_name
salg_type
sig_t
sin6_len
sin_len
sockaddr_alg
sockaddr_alg_new
source
ss_len
st_birthtimespec
sun_len
sys
uid_at
umount
umount2
uy
```

</details>

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 431 | 0 | 0 | 2 |
| C++ | 866 | 40 | 0 | 16 |

- C: value changed (2): `__FTLC_PATCHLEVEL__: 6 -> 7`, `__VERSION__: "ftlc 0.5.6" -> "ftlc 0.5.7"`

<details><summary>C++: macros added (40)</summary>

```text
__cpp_constexpr_in_decltype 201711L
__cpp_lib_adaptor_iterator_pair_constructor 202106L
__cpp_lib_addressof_constexpr 201603L
__cpp_lib_algorithm_iterator_requirements 202207L
__cpp_lib_array_constexpr 201811L
__cpp_lib_associative_heterogeneous_erasure 202110L
__cpp_lib_boyer_moore_searcher 201603L
__cpp_lib_chrono_udls 201304L
__cpp_lib_common_reference 202302L
__cpp_lib_common_reference_wrapper 202302L
__cpp_lib_constexpr_bitset 202202L
__cpp_lib_constexpr_char_traits 201811L
__cpp_lib_constexpr_dynamic_alloc 201907L
__cpp_lib_constexpr_functional 201907L
__cpp_lib_constexpr_iterator 201811L
__cpp_lib_constexpr_memory 202202L
__cpp_lib_constexpr_string_view 201811L
__cpp_lib_containers_ranges 202202L
__cpp_lib_enable_shared_from_this 201603L
__cpp_lib_flat_map 202207L
__cpp_lib_flat_set 202207L
__cpp_lib_format_uchar 202311L
__cpp_lib_generator 202207L
__cpp_lib_incomplete_container_elements 201505L
__cpp_lib_is_implicit_lifetime 202302L
__cpp_lib_list_remove_return_type 201806L
__cpp_lib_make_reverse_iterator 201402L
__cpp_lib_mdspan 202207L
__cpp_lib_move_iterator_concept 202207L
__cpp_lib_null_iterators 201304L
__cpp_lib_ranges_starts_ends_with 202106L
__cpp_lib_raw_memory_algorithms 201606L
__cpp_lib_robust_nonmodifying_seq_ops 201304L
__cpp_lib_shared_mutex 201505L
__cpp_lib_shared_ptr_arrays 201707L
__cpp_lib_shared_ptr_weak_type 201606L
__cpp_lib_shared_timed_mutex 201402L
__cpp_lib_smart_ptr_for_overwrite 202002L
__cpp_lib_start_lifetime_as 202207L
__cpp_lib_unwrap_ref 201811L
```

</details>

<details><summary>C++: value changed (16)</summary>

```text
__FTLC_PATCHLEVEL__: 6 -> 7
__VERSION__: "ftlc 0.5.6" -> "ftlc 0.5.7"
__cpp_concepts: 201907L -> 202002L
__cpp_constexpr: 201304L -> 202211L
__cpp_deduction_guides: 201703L -> 202207L
__cpp_generic_lambdas: 201304L -> 201707L
__cpp_inheriting_constructors: 200802L -> 201511L
__cpp_init_captures: 201304L -> 201803L
__cpp_lib_concepts: 202002L -> 202207L
__cpp_lib_expected: 202202L -> 202211L
__cpp_lib_format: 201907L -> 202304L
__cpp_lib_optional: 201606L -> 202110L
__cpp_lib_ranges: 201911L -> 202302L
__cpp_lib_string_view: 201606L -> 201803L
__cpp_lib_variant: 202102L -> 202106L
__cpp_multidimensional_subscript: 202110L -> 202211L
```

</details>

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

<details><summary>Entries added (40)</summary>

```text
__cpp_constexpr_in_decltype 201711
__cpp_lib_adaptor_iterator_pair_constructor 202106
__cpp_lib_addressof_constexpr 201603
__cpp_lib_algorithm_iterator_requirements 202207
__cpp_lib_array_constexpr 201811
__cpp_lib_associative_heterogeneous_erasure 202110
__cpp_lib_boyer_moore_searcher 201603
__cpp_lib_chrono_udls 201304
__cpp_lib_common_reference 202302
__cpp_lib_common_reference_wrapper 202302
__cpp_lib_constexpr_bitset 202202
__cpp_lib_constexpr_char_traits 201811
__cpp_lib_constexpr_dynamic_alloc 201907
__cpp_lib_constexpr_functional 201907
__cpp_lib_constexpr_iterator 201811
__cpp_lib_constexpr_memory 202202
__cpp_lib_constexpr_string_view 201811
__cpp_lib_containers_ranges 202202
__cpp_lib_enable_shared_from_this 201603
__cpp_lib_flat_map 202207
__cpp_lib_flat_set 202207
__cpp_lib_format_uchar 202311
__cpp_lib_generator 202207
__cpp_lib_incomplete_container_elements 201505
__cpp_lib_is_implicit_lifetime 202302
__cpp_lib_list_remove_return_type 201806
__cpp_lib_make_reverse_iterator 201402
__cpp_lib_mdspan 202207
__cpp_lib_move_iterator_concept 202207
__cpp_lib_null_iterators 201304
__cpp_lib_ranges_starts_ends_with 202106
__cpp_lib_raw_memory_algorithms 201606
__cpp_lib_robust_nonmodifying_seq_ops 201304
__cpp_lib_shared_mutex 201505
__cpp_lib_shared_ptr_arrays 201707
__cpp_lib_shared_ptr_weak_type 201606
__cpp_lib_shared_timed_mutex 201402
__cpp_lib_smart_ptr_for_overwrite 202002
__cpp_lib_start_lifetime_as 202207
__cpp_lib_unwrap_ref 201811
```

</details>

- Value changed (8): `__cpp_concepts: 201907 -> 202002`, `__cpp_lib_concepts: 202002 -> 202207`, `__cpp_lib_expected: 202202 -> 202211`, `__cpp_lib_format: 201907 -> 202304`, `__cpp_lib_optional: 201606 -> 202110`, `__cpp_lib_string_view: 201606 -> 201803`, `__cpp_lib_variant: 202102 -> 202106`, `__cpp_multidimensional_subscript: 202110 -> 202211`

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

No difference: 39 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.5.7` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.7/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.7 (2026-12-30)**
>
> - **Breaking, wasm32-wasi:** pointer parameters and return values of exported and imported functions are `i32`, no longer `i64`. JavaScript passes and receives them as Number: remove `BigInt(...)` around pointers and the `n` of pointer literals. `long long` values stay BigInt, and wasm64-wasi is unchanged (\#542).
> - Several source files in one command: headers, macros, unnamed namespaces, statics and templates of one file no longer leak into another or get lost (\#214, \#247, \#288, \#386, \#388, \#389, \#405, \#406, \#443, \#456, \#497, \#518, \#519, \#520, \#578, \#680, \#682, \#698, \#883, \#884, \#885, \#917, \#922, \#923, \#953, \#955, \#957, \#1006, \#1063, \#1074, \#1082, \#1083, \#1087, \#1090, \#1092, \#1094, \#1105, \#1106, \#1110, \#1152, \#1153).
> - More loops and straight-line code are vectorized, and many library functions are faster: byte loops, reductions, `!=` exits, `std::clamp`, `memmove`, `strcspn`, `ranges::copy`, `split`, `list::merge`, wide strings (\#231, \#233, \#234, \#483, \#526, \#539, \#556, \#797).
> - More Linux, macOS and Windows names: all arm64 `SYS_` numbers, `<linux/joystick.h>`, `mount`, source-specific multicast, AVX-512 intrinsics (\#85, \#279, \#280, \#281, \#283, \#294, \#710, \#744, \#872, \#875, \#911, \#931, \#939, \#940, \#971, \#1076, \#1113, \#1159).
> - Feature-test macros have the values of the features that the library provides (\#701).
> - Where GCC and the C++ standard disagree, FTLC follows the standard. New in this release: a bit-field in `?:` is promoted first, so with `unsigned a : 3`, `c ? b.a : -1` is an `int`; `a[i++] += i` evaluates the right side first; `std::format_to_n` with a negative size writes nothing; a negative duration's sign comes before the first conversion of its format; a failed `osyncstream::emit` sets `badbit`; `layout_stride::is_exhaustive`; `variant::swap` with a valueless side. `-fstrict-std` keeps libstdc++'s library behavior (\#755, \#756, \#809, \#826, \#828, \#850, \#860, \#985, \#988).
> - Invalid programs that compiled before and are now errors: copying a class whose copy is deleted, as in `H b = std::move(a);` with a destructor and a `std::unique_ptr` member (\#1167); a missing `;` after a default member initializer, reported when the class is used (\#979); an ambiguous unqualified `swap` (\#983); `decltype` and `sizeof` of an overloaded function (\#414); `std::variant` access by a type it holds twice (\#1003); a concept defined as `a ? b : c` without parentheses (\#488); `-mno-sse` on x86-64 (\#84).
> - Fixed from 0.5.6: iterators of strings and vectors of a program's own character or element type no longer pick up the program's operator templates.
> - A class with a deleted copy constructor is passed and returned in memory; a delegating constructor that throws destroys a virtual base once; `[[assume(e)]]` inside a lambda keeps its captures; `std::format` of `stack`, `queue` and `priority_queue`.
> - Plugins that share a function tell themselves apart by `out.plugin` or `in.plugin`; `.userdata` holds their own data.
> - `remainder`, `remquo`, `ilogb`, `logb`, `ldexp` and their `float` forms are 1.5 to 3 times faster, and `fmod` with a large exponent gap 1.6 times.
> - Various bug fixes and performance improvements (\#54, \#88, \#96, \#99, \#113, \#260, \#307, \#315, \#316, \#344, \#367, \#369, \#374, \#419, \#464, \#465, \#481, \#489, \#517, \#525, \#606, \#617, \#629, \#637, \#643, \#647, \#648, \#655, \#656, \#658, \#677, \#712, \#735, \#740, \#745, \#747, \#751, \#752, \#753, \#760, \#763, \#764, \#765, \#766, \#767, \#768, \#775, \#778, \#779, \#780, \#804, \#805, \#807, \#808, \#820, \#825, \#827, \#830, \#833, \#835, \#844, \#845, \#848, \#878, \#888, \#904, \#907, \#908, \#909, \#913, \#915, \#916, \#921, \#924, \#926, \#933, \#935, \#948, \#949, \#951, \#954, \#958, \#959, \#962, \#963, \#974, \#975, \#977, \#978, \#981, \#982, \#990, \#991, \#992, \#993, \#994, \#997, \#998, \#1000, \#1001, \#1002, \#1032, \#1034, \#1035, \#1036, \#1042, \#1043, \#1044, \#1045, \#1046, \#1047, \#1048, \#1049, \#1050, \#1052, \#1053, \#1054, \#1056, \#1058, \#1060, \#1064, \#1068, \#1070, \#1071, \#1073, \#1075, \#1078, \#1079, \#1080, \#1081, \#1084, \#1085, \#1086, \#1088, \#1091, \#1093, \#1095, \#1097, \#1100, \#1104, \#1107, \#1108, \#1109, \#1112, \#1116, \#1117, \#1118, \#1119, \#1120, \#1121, \#1122, \#1124, \#1125, \#1126, \#1127, \#1128, \#1129, \#1130, \#1131, \#1132, \#1133, \#1136, \#1137, \#1139, \#1141, \#1142, \#1143, \#1144, \#1145, \#1146, \#1149, \#1151, \#1158, \#1160, \#1161, \#1163).

<details><summary>Issue numbers in the section (`#n`) (261)</summary>

```text
54
84
85
88
96
99
113
214
231
233
234
247
260
279
280
281
283
288
294
307
315
316
344
367
369
374
386
388
389
405
406
414
419
443
456
464
465
481
483
488
489
497
517
518
519
520
525
526
539
542
556
578
606
617
629
637
643
647
648
655
656
658
677
680
682
698
701
710
712
735
740
744
745
747
751
752
753
755
756
760
763
764
765
766
767
768
775
778
779
780
797
804
805
807
808
809
820
825
826
827
828
830
833
835
844
845
848
850
860
872
875
878
883
884
885
888
904
907
908
909
911
913
915
916
917
921
922
923
924
926
931
933
935
939
940
948
949
951
953
954
955
957
958
959
962
963
971
974
975
977
978
979
981
982
983
985
988
990
991
992
993
994
997
998
1000
1001
1002
1003
1006
1032
1034
1035
1036
1042
1043
1044
1045
1046
1047
1048
1049
1050
1052
1053
1054
1056
1058
1060
1063
1064
1068
1070
1071
1073
1074
1075
1076
1078
1079
1080
1081
1082
1083
1084
1085
1086
1087
1088
1090
1091
1092
1093
1094
1095
1097
1100
1104
1105
1106
1107
1108
1109
1110
1112
1113
1116
1117
1118
1119
1120
1121
1122
1124
1125
1126
1127
1128
1129
1130
1131
1132
1133
1136
1137
1139
1141
1142
1143
1144
1145
1146
1149
1151
1152
1153
1158
1159
1160
1161
1163
1167
```

</details>

The sections of earlier releases are the same as in tag `0.5.6`.

### Documentation files

Source: `git diff -U0 0.5.6 0.5.7 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 15 | 0 |
| `docs/differences.md` | modified | 1 | 0 |
| `docs/plugins.md` | modified | 3 | 1 |

<details><summary>`docs/changes.md` (+15, -0 lines)</summary>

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
+
```

</details>

`docs/differences.md` (+1, -0 lines):

```diff
+- No Objective-C or Objective-C++ yet, and no `-framework`.
```

`docs/plugins.md` (+3, -1 lines):

```diff
-plugin's types in its own words. A function must not throw and may run on several threads at once.
+plugin's types in its own words. Plugins that share a function tell themselves apart by
+`out.plugin` or `in.plugin`, and `.userdata` holds anything of their own. A function must not throw and may run on
+several threads at once.
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (53 files).

Plugins: no difference (19 files in 6 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.6 0.5.7 -- .github/`, per file.

No file under `.github/` differs.
