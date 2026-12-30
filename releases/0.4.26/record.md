# FTLC 0.4.26: scripted record

Facts that a script read from the source of tags `0.4.25` and `0.4.26` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.4.26` |
| Previous release | `0.4.25` |
| Tag commit | `1f1750fd631ca694f7b655a78a16da50b08518c6` |
| Commit time (UTC) | 2026-12-27T02:44:41Z |
| Published on GitHub (UTC) | 2026-12-27T02:46:54Z |
| Commit to publication | 2 min 13 s |
| Since the previous release's commit | 6 h 23 min |
| Since the previous release's publication | 6 h 24 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `x64-linux` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 243 | `90042dcac4c3acc9` |
| `ftlc-a64-linux` | 21087312 | `8f9d91d1361ac087` |
| `ftlc-a64-macos` | 21922336 | `e1c5d3385ac5a2ac` |
| `ftlc-x64-linux` | 27754192 | `35bc9b7788f7ef1c` |
| `latest.txt` | 7 | `6e4558bf796cfc69` |

Same set of release files as the previous release.

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | no |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.4.26 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- `docs/changes.md` dates the release 2026-12-26; the commit's UTC date is 2026-12-27.
- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.4.25 0.4.26` (renames detected by git at its default similarity).

**56 files changed, 1571 lines added, 256 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 20 | 655 | 135 |
| optimizer | src/ir/ | 15 | 444 | 57 |
| code-generators | src/arch/, src/backend/ | 3 | 124 | 19 |
| driver | src/driver/ | 1 | 26 | 6 |
| support | src/support/ | 2 | 9 | 3 |
| library-cxx | src/rt/prelude/ | 4 | 192 | 22 |
| library-c-runtime | src/rt/ (other) | 6 | 109 | 8 |
| source-top | src/ (files) | 1 | 1 | 1 |
| docs | docs/ | 3 | 8 | 2 |
| top-level | other files | 1 | 3 | 3 |

No file was added, removed or renamed.

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/prelude/intrinsics.hpp` | 164 | 20 |
| `src/ir/inline.cpp` | 140 | 5 |
| `src/ir/memory.cpp` | 144 | 1 |
| `src/front/parse_decls.cpp` | 94 | 41 |
| `src/arch/x64/codegen.cpp` | 109 | 17 |
| `src/front/sema_templates.cpp` | 79 | 13 |
| `src/front/sema_overload.cpp` | 76 | 14 |
| `src/front/preprocess.cpp` | 75 | 8 |
| `src/front/parse_stmts.cpp` | 66 | 9 |
| `src/front/sema_classes.cpp` | 55 | 8 |

<details><summary>Size of tag 0.4.26 by subsystem (340 files, 260057 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 98275 | 4789189 |
| optimizer | src/ir/ | 51 | 43057 | 1891216 |
| code-generators | src/arch/, src/backend/ | 25 | 21074 | 943844 |
| object-formats | src/os/ | 5 | 1831 | 80039 |
| driver | src/driver/ | 9 | 6759 | 312759 |
| plugin-support | src/plugin/ | 10 | 4342 | 177431 |
| support | src/support/ | 16 | 5395 | 205874 |
| library-cxx | src/rt/prelude/ | 42 | 43521 | 2335994 |
| library-c-runtime | src/rt/ (other) | 39 | 29352 | 1342010 |
| training-programs | src/tools/train/ | 51 | 1516 | 50777 |
| build-tools | src/tools/ (other) | 3 | 407 | 17981 |
| source-top | src/ (files) | 3 | 337 | 12864 |
| plugins | plugins/ | 13 | 3041 | 124978 |
| docs | docs/ | 17 | 871 | 45242 |
| github | .github/ | 3 | 199 | 9086 |
| top-level | other files | 3 | 80 | 3801 |
| **all** |  | 340 | 260057 | 12343085 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

The help text is the same (179 lines, 87 options).

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 234, 2: 85, 4: 1.

| Option | Before | After | First line of the error output after |
| --- | --- | --- | --- |
| `-mavx256-split-unaligned-load` | 2 | 0 |  |
| `-mavx256-split-unaligned-store` | 2 | 0 |  |
| `-mno-avx256-split-unaligned-load` | 2 | 0 |  |
| `-mno-avx256-split-unaligned-store` | 2 | 0 |  |

<details><summary>Same exit status, other first line of the error output (2)</summary>

```diff
--embed-directory (exit status 2)
-ftlc: error: unrecognized command-line option '--embed-directory'
+ftlc: error: '--embed-directory': missing argument
-nostdlib++ (exit status 2)
-ftlc: error: unrecognized command-line option '-nostdlib++'
+ftlc: error: '-nostdlib++': FTLC does not support it: every program gets FTLC's own C and C++ runtime
```

</details>

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

- Option-like literals in the driver (240, approximate), added (8): `--embed-dir=`, `--embed-directory`, `--embed-directory=`, `-mavx256-split-unaligned-load`, `-mavx256-split-unaligned-store`, `-mno-avx256-split-unaligned-load`, `-mno-avx256-split-unaligned-store`, `-nostdlib++`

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

<details><summary>Texts added (2)</summary>

```text
error: internal: '{}': bad kind
warning: a call through this pointer does not reach '{}' (or another function of type '{}') in FTLC and returns 0
```

</details>

<details><summary>Texts removed (1)</summary>

```text
error: invalid inline assembly: {} in "{}"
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

- `__has_include` as C: newly accepted (3): `asm/unistd.h`, `linux/perf_event.h`, `sys/personality.h`
- `__has_include` as C++: newly accepted (3): `asm/unistd.h`, `linux/perf_event.h`, `sys/personality.h`

### Header tables in the source

Source: `known_system_header` and `cxx_standard_header` in `src/front/preprocess.cpp`, and the names on the `//@section` lines of `src/rt/prelude/` (the headers a part of the C++ library text belongs to). The tables cover every target, not only x64-linux.

| Table | Names |
| --- | ---: |
| `known_system_header` | 204 |
| `cxx_standard_header` | 111 |
| `//@section` names | 147 |

- `known_system_header`, added (3): `asm/unistd.h`, `linux/perf_event.h`, `sys/personality.h`

### Functions of the C runtime

*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a name can be new for one target only. Names with a leading underscore are counted, not listed.

2046 definitions, 1267 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/os/linux.c` | `personality` |  | +0, -0 |
| `src/rt/runtime/posix.c` | `alphasort`, `scandir`, `versionsort` |  | +1, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4735 | 59 | 0 |
| C library and runtime | 3412 | 68 | 0 |

<details><summary>C++ library: new identifiers (59)</summary>

```text
AS
MX
MY
PS
add_pd
add_ps
and_pd
and_ps
andnot_pd
andnot_ps
callback
cvtepi32_pd
cvtepi64_pd
cvtpd_epi32
cvtpd_ps
cvtph_ps
cvtps_pd
cvttpd_epi32
div_pd
div_ps
dl_iterate_phdr
dl_phdr_info
dlpi_addr
dlpi_adds
dlpi_name
dlpi_phdr
dlpi_phnum
dlpi_subs
dlpi_tls_data
dlpi_tls_modid
la
lb
lib_vec_reverse_types
max_pd
max_ps
min_pd
min_ps
mul_pd
or_pd
or_ps
permutevar_pd
permutevar_ps
ph
si64
slli_epi16
slli_epi32
slli_epi64
sqrt_pd
sqrt_ps
srai_epi16
srai_epi32
srai_epi64
srli_epi16
srli_epi32
srli_epi64
sub_pd
sub_ps
xor_pd
xor_ps
```

</details>

<details><summary>C library and runtime: new identifiers (68)</summary>

```text
alphasort
aux_output
aux_sample_size
aux_watermark
bp_addr
bp_len
bp_type
bpf_event
branch_sample_type
build_id
cgroup
clockid
comm
comm_exec
compar
config
config1
config2
config3
context_switch
disabled
enable_on_exec
exclude_callchain_kernel
exclude_callchain_user
exclude_guest
exclude_host
exclude_hv
exclude_idle
exclude_kernel
exclude_user
filter
freq
inherit_stat
inherit_thread
kprobe_addr
kprobe_func
ksymbol
mmap2
mmap_data
namespaces
perf_event_attr
persona
personality
pinned
precise_ip
probe_offset
read_format
remove_on_exec
sample_freq
sample_id_all
sample_max_stack
sample_period
sample_regs_intr
sample_regs_user
sample_stack_user
sample_type
scandir
sig_data
sigtrap
task
text_poke
uprobe_path
use_clockid
versionsort
wakeup_events
wakeup_watermark
watermark
write_backward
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

No difference: 40 entries.

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.4.26` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.4.26/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.4.26 (2026-12-26)**
>
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.4.25`.

### Documentation files

Source: `git diff -U0 0.4.25 0.4.26 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/changes.md` | modified | 4 | 0 |
| `docs/differences.md` | modified | 3 | 1 |
| `docs/install.md` | modified | 1 | 1 |

`docs/changes.md` (+4, -0 lines):

```diff
+## 0.4.26 (2026-12-26)
+
+- Various bug fixes and performance improvements.
+
```

`docs/differences.md` (+3, -1 lines):

```diff
-- No DNS: `getaddrinfo` takes numeric addresses, `localhost` and `/etc/hosts` names.
+- `scanf` follows the C standard where glibc does not: a field that only begins a number (`"12e+3"` read with `%4lf`, `"0xZ"` with `%x`, `"0b2"` with `%b`) is a matching failure, not 12 or 0.
+- No DNS on Linux: `getaddrinfo` takes numeric addresses, `localhost` and `/etc/hosts` names.
+  On macOS and Windows it uses the system's resolver.
```

`docs/install.md` (+1, -1 lines):

```diff
-ftlc upgrade   # the newest release (ftlc upgrade 0.4.25: that version)
+ftlc upgrade   # the newest release (ftlc upgrade 0.4.26: that version)
```

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

Training programs: no difference (51 files).

Plugins: no difference (13 files in 3 folders).

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.4.25 0.4.26 -- .github/`, per file.

No file under `.github/` differs.
