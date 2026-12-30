# FTLC 0.5.5: scripted record

Facts that a script read from the source of tags `0.5.4` and `0.5.5` of [FTLC](https://github.com/rysana-os/ftlc) and from the two released x64-linux compilers: what differs, without interpretation.

Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); every field, how it is read and how far it can be trusted is described in [`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Release

Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of the tag, `ftlc --version` of the released compiler.

| Fact | Value |
| --- | --- |
| Version | `0.5.5` |
| Previous release | `0.5.4` |
| Tag commit | `04df8fc49ed89a7cdd3d308a9ba25953f9fbec10` |
| Commit time (UTC) | 2026-12-29T14:00:33Z |
| Published on GitHub (UTC) | 2026-12-29T14:02:16Z |
| Commit to publication | 1 min 43 s |
| Since the previous release's commit | 10 h 37 min |
| Since the previous release's publication | 10 h 37 min |
| Targets with a binary | `a64-linux`, `a64-macos`, `wasm32-wasi`, `wasm64-wasi`, `x64-linux`, `x64-windows` |

| Release file | Bytes | SHA-256 (first 16 digits) |
| --- | ---: | --- |
| `LICENSE` | 2233 | `c5bb7ace7bcf5b8c` |
| `apache-2.0.txt` | 11068 | `2397b88c94279a8b` |
| `checksums.txt` | 502 | `e43b2415d9fb3df4` |
| `ftlc-a64-linux` | 22708704 | `cb258aa6f0f1b2d1` |
| `ftlc-a64-macos` | 23634624 | `96dd94016a05bb8e` |
| `ftlc-wasm32-wasi.wasm` | 24497347 | `b15929e6a1e40e2b` |
| `ftlc-wasm64-wasi.wasm` | 23792115 | `19fcd086816f9304` |
| `ftlc-x64-linux` | 29341088 | `2d10f303ee3d57c4` |
| `ftlc-x64-windows` | 28587520 | `d0db73805c26686a` |
| `latest.txt` | 6 | `ac3bf208eb88be65` |

- Release files added (2): `ftlc-wasm32-wasi.wasm`, `ftlc-wasm64-wasi.wasm`

Cross-checks:

| Check | Result |
| --- | --- |
| `src/version.h` has the tag's version | yes |
| First heading of `docs/changes.md` is the tag's version | yes |
| Its date is the commit's date in UTC | yes |
| GitHub's release points at the tag's commit | yes |
| Every line of `checksums.txt` equals the digest of the release file | yes |
| `ftlc --version` names the tag's version (`ftlc 0.5.5 (x64-linux)`) | yes |
| The compiler that was asked is the release file `ftlc-x64-linux` | yes |

- Warning names in the source table but not in `ftlc help warnings`: `perf`; in the help but not in the table: none.

## Size of the change

Source: `git diff --numstat -M 0.5.4 0.5.5` (renames detected by git at its default similarity).

**110 files changed, 5275 lines added, 2101 lines removed.**

| Subsystem | Paths | Files changed | Lines added | Lines removed |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 31 | 2835 | 564 |
| optimizer | src/ir/ | 9 | 131 | 8 |
| code-generators | src/arch/, src/backend/ | 5 | 132 | 49 |
| object-formats | src/os/ | 2 | 5 | 3 |
| driver | src/driver/ | 1 | 113 | 9 |
| plugin-support | src/plugin/ | 2 | 13 | 7 |
| support | src/support/ | 3 | 8 | 3 |
| library-cxx | src/rt/prelude/ | 25 | 901 | 182 |
| library-c-runtime | src/rt/ (other) | 13 | 905 | 1058 |
| training-programs | src/tools/train/ | 7 | 105 | 191 |
| build-tools | src/tools/ (other) | 1 | 44 | 0 |
| source-top | src/ (files) | 1 | 1 | 1 |
| plugins | plugins/ | 2 | 29 | 8 |
| docs | docs/ | 6 | 45 | 12 |
| github | .github/ | 1 | 2 | 2 |
| top-level | other files | 1 | 6 | 4 |

- Files added (2): `src/tools/train/options.h`, `src/tools/train/registry.h`

Largest changes (lines added plus removed):

| File | Added | Removed |
| --- | ---: | ---: |
| `src/rt/runtime/charconv.c` | 2 | 943 |
| `src/front/preprocess.cpp` | 730 | 150 |
| `src/rt/prelude/c_headers.hpp` | 460 | 4 |
| `src/front/parse_decls.cpp` | 362 | 82 |
| `src/rt/runtime/posix.c` | 301 | 38 |
| `src/front/sema_templates.cpp` | 290 | 44 |
| `src/front/sema_classes.cpp` | 221 | 72 |
| `src/rt/os/linux.c` | 226 | 20 |
| `src/front/sema_overload.cpp` | 214 | 11 |
| `src/rt/runtime/printf.c` | 173 | 12 |

<details><summary>Size of tag 0.5.5 by subsystem (363 files, 282674 lines)</summary>

| Subsystem | Paths | Files | Lines | Bytes |
| --- | --- | ---: | ---: | ---: |
| front-end | src/front/ | 50 | 104698 | 5150951 |
| optimizer | src/ir/ | 58 | 51499 | 2297056 |
| code-generators | src/arch/, src/backend/ | 33 | 24788 | 1143564 |
| object-formats | src/os/ | 5 | 1994 | 89180 |
| driver | src/driver/ | 9 | 7105 | 330169 |
| plugin-support | src/plugin/ | 10 | 4343 | 177934 |
| support | src/support/ | 16 | 5734 | 218633 |
| library-cxx | src/rt/prelude/ | 42 | 45078 | 2417450 |
| library-c-runtime | src/rt/ (other) | 39 | 29939 | 1367553 |
| training-programs | src/tools/train/ | 53 | 1430 | 47572 |
| build-tools | src/tools/ (other) | 3 | 452 | 19744 |
| source-top | src/ (files) | 3 | 352 | 13608 |
| plugins | plugins/ | 19 | 3927 | 166134 |
| docs | docs/ | 17 | 1049 | 56831 |
| github | .github/ | 3 | 203 | 9357 |
| top-level | other files | 3 | 83 | 4115 |
| **all** |  | 363 | 282674 | 13509851 |

</details>

## Command line

### Help text of the compiler

Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.

`ftlc help all` (+3, -3 lines):

```diff
-    invalid-paste switch-non-integer read-only-assignment
-    rvalue-reference-to-lvalue reorder-init-list constexpr-off-end
-    incomplete-parameter range-for-list-decay integer-complex musttail
+    invalid-paste read-only-assignment rvalue-reference-to-lvalue
+    reorder-init-list constexpr-off-end incomplete-parameter
+    range-for-list-decay integer-complex musttail
```

### Options tried on the compiler

Source: `ftlc -fsyntax-only tiny.c <option>` for each of 320 option spellings found in the driver source of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value are tried without one.

By exit status: 0: 246, 2: 73, 4: 1.

| Option | Before | After | First line of the error output after |
| --- | --- | --- | --- |
| `-fkeep-inline-dllexport` | 2 | 0 |  |
| `-fno-keep-inline-dllexport` | 2 | 0 |  |

### Option tables in the source

Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes and that change nothing. *Approximate:* the option-like literals are all string literals of `src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of FTLC (parts of target names, for example).

- `accepted_f_options` (105 entries), added (1): `-f[no-]keep-inline-dllexport`
- Option-like literals in the driver (248, approximate), added (1): `-windows`

### Environment variables

*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in `getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form `FTLC_NAME` or `FTLC_NAME=`.

No difference: 43 names read, 0 more mentioned.

## Diagnostics

### Warning names

Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).

- `-W` names, removed (1): `switch-non-integer`
- Table entries removed (identifiers) (1): `SwitchNonInteger`

### Message texts

*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions (`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not seen. A reworded text shows as one removed and one added.

1701 different texts (error: 1322, note: 252, warning: 127) from 2088 calls, 1972 of them with a literal text.

<details><summary>Texts added (19)</summary>

```text
error: ' has no VEX form
error: 'alignas' cannot be applied to a bit-field
error: a deletion reason requires C++26
error: an index into a parameter pack needs `-std=c++26`
error: call to deleted default constructor of '{}'{}
error: call to deleted {} '{}': {}
error: call to deleted {} assignment operator of '{}'{}
error: call to deleted {} {} of '{}'{}
error: expected an integral constant in template for
error: expected an ordinary string literal as the deletion reason
error: numeric and conditional escapes are not allowed in a deletion reason
error: only braced lists are supported in template for
error: out of room for the tokens templates produce: {} reserved (a limit on address space may allow no more)
error: pack index {} is out of bounds for a pack of size {}
error: redefinition of 'extern "C"' function '{}'
error: switch condition of type '{}' converts to both '{}' and '{}': ambiguous
error: template for requires a constexpr integral variable here
error: the argument of '__builtin_clear_padding' is not a pointer
error: the argument of '__builtin_clear_padding' points to a const object
```

</details>

<details><summary>Texts removed (4)</summary>

```text
error: call to deleted default constructor of '{}'
error: call to deleted {} assignment operator of '{}'
error: call to deleted {} {} of '{}'
error: std::function needs a function type
```

</details>

<details><summary>Same text, other class (1)</summary>

```text
warning -> error: switch condition has type '{}', not an integer or enumeration type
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

<details><summary>`__has_include` as C: newly accepted (23)</summary>

```text
linux/aio_abi.h
linux/capability.h
linux/fiemap.h
linux/hidraw.h
linux/if.h
linux/if_addr.h
linux/if_link.h
linux/input-event-codes.h
linux/input.h
linux/ioctl.h
linux/landlock.h
linux/magic.h
linux/mempolicy.h
linux/neighbour.h
linux/netlink.h
linux/openat2.h
linux/rtnetlink.h
linux/taskstats.h
linux/types.h
linux/version.h
linux/xattr.h
net/if.h
sys/xattr.h
```

</details>

<details><summary>`__has_include` as C++: newly accepted (23)</summary>

```text
linux/aio_abi.h
linux/capability.h
linux/fiemap.h
linux/hidraw.h
linux/if.h
linux/if_addr.h
linux/if_link.h
linux/input-event-codes.h
linux/input.h
linux/ioctl.h
linux/landlock.h
linux/magic.h
linux/mempolicy.h
linux/neighbour.h
linux/netlink.h
linux/openat2.h
linux/rtnetlink.h
linux/taskstats.h
linux/types.h
linux/version.h
linux/xattr.h
net/if.h
sys/xattr.h
```

</details>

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

2167 definitions, 1371 of them without a leading underscore.

| File | Added | Removed | With underscore |
| --- | --- | --- | --- |
| `src/rt/os/linux.c` | `copy_file_range`, `dup3`, `fgetxattr`, `flistxattr`, `fremovexattr`, `fsetxattr`, `getxattr`, `lgetxattr`, `listxattr`, `llistxattr`, `lremovexattr`, `lsetxattr`, `preadv2`, `pwritev2`, `removexattr`, `sendfile64`, `setns`, `settimeofday`, `setxattr`, `unshare`, `waitid` |  | +0, -0 |
| `src/rt/os/macos.c` |  | `futimes` | +0, -0 |
| `src/rt/runtime/cstring.c` | `isalnum_l`, `isalpha_l`, `isblank_l`, `iscntrl_l`, `isdigit_l`, `isgraph_l`, `islower_l`, `isprint_l`, `ispunct_l`, `isspace_l`, `isupper_l`, `isxdigit_l`, `strcasecmp_l`, `strcoll_l`, `strerror_l`, `strncasecmp_l`, `strxfrm_l`, `tolower_l`, `toupper_l` |  | +1, -0 |
| `src/rt/runtime/malloc.c` |  |  | +1, -0 |
| `src/rt/runtime/posix.c` | `IN6_IS_ADDR_V4COMPAT`, `fstat64`, `fstatat64`, `fstatfs64`, `ftruncate64`, `futimes`, `futimesat`, `getsubopt`, `hstrerror`, `lchmod`, `lseek64`, `lstat64`, `lutimes`, `mkostemps`, `mkstemps`, `mmap64`, `open64`, `openat64`, `pread64`, `pwrite64`, `stat64`, `statfs64`, `truncate64` |  | +1, -0 |
| `src/rt/runtime/wchar.c` | `iswalnum_l`, `iswalpha_l`, `iswblank_l`, `iswcntrl_l`, `iswctype_l`, `iswdigit_l`, `iswgraph_l`, `iswlower_l`, `iswprint_l`, `iswpunct_l`, `iswspace_l`, `iswupper_l`, `iswxdigit_l`, `towctrans_l`, `towlower_l`, `towupper_l`, `wctrans_l`, `wctype_l` |  | +0, -0 |

### Identifiers of the library source

*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in `src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime): which occur in this tag and not in the previous one, and the reverse. Parameter and local names are among them; a name the library already used elsewhere does not show as new.

| Part | Identifiers | New | Gone |
| --- | ---: | ---: | ---: |
| C++ library (`src/rt/prelude/`) | 4835 | 64 | 1 |
| C library and runtime | 3826 | 389 | 2 |

<details><summary>C++ library: new identifiers (64)</summary>

```text
Restore
Ty
builtin
centset
change
clean
cls
discriminator
eat
fetch_max
fetch_min
fn_move_ttp
fn_ttp
getservbyname_r
getservbyport
getservbyport_r
in_lambda
in_local
in_targs
is_f
is_t
is_type
keep_last
known
l_addr
l_ld
l_name
l_next
l_prev
last_targs
link_map
listed
mine
monw
name_out
nk
no_keep_fn
noret
number
official
ops
outer
pack
port
proto_out
restore
seen_pack
source_name
strstr
subst
sunw
targs
template_args
tmpl
tparam
tparam_end
tup2
type_at
unqualified
untouched
was
with
with_ret
yset
```

</details>

- C++ library: identifiers gone (1): `ports`

<details><summary>C library and runtime: new identifiers (389)</summary>

```text
IN6_IS_ADDR_V4COMPAT
ac_btime
ac_btime64
ac_comm
ac_etime
ac_exe_dev
ac_exe_inode
ac_exitcode
ac_flag
ac_gid
ac_majflt
ac_minflt
ac_nice
ac_pad
ac_pid
ac_ppid
ac_sched
ac_stime
ac_stimescaled
ac_tgetime
ac_tgid
ac_uid
ac_utime
ac_utimescaled
aio_buf
aio_context_t
aio_data
aio_fildes
aio_flags
aio_key
aio_lio_opcode
aio_nbytes
aio_offset
aio_reqprio
aio_reserved2
aio_resfd
aio_rw_flags
alias
attack_length
attack_level
base_addr
blkio_count
blkio_delay_max
blkio_delay_min
blkio_delay_total
bustype
button
cancel_lock
cancel_pending
cancel_wait
cancelable
cancelled_write_bytes
cap_user_data_t
cap_user_header_t
center
codes_ptr
codes_size
compact_count
compact_delay_max
compact_delay_min
compact_delay_total
condition
constant
copy_file_range
coremem
cpu_count
cpu_delay_max
cpu_delay_min
cpu_delay_total
cpu_run_real_total
cpu_run_virtual_total
cpu_scaled_run_real_total
cstamp
custom_data
custom_len
deadband
delay
direction
dirent64
dma
effective
end_level
envelope
extend
extend_low
extend_plane
fade_length
fade_level
fe_flags
fe_length
fe_logical
fe_physical
fe_reserved
fe_reserved64
ff_condition_effect
ff_constant_effect
ff_effect
ff_envelope
ff_periodic_effect
ff_ramp_effect
ff_replay
ff_rumble_effect
ff_trigger
fgetxattr
fields
fiemap
fiemap_extent
flat
flistxattr
fm_extent_count
fm_extents
fm_flags
fm_length
fm_mapped_extents
fm_reserved
fm_start
fn_arg
freepages_count
freepages_delay_max
freepages_delay_min
freepages_delay_total
fremovexattr
fsetxattr
fstat64
fstatat64
fstatfs64
ftruncate64
futimesat
fuzz
gethostbyaddr
getsubopt
getxattr
gflags
hidraw_devinfo
hidraw_report_descriptor
hiwater_rss
hiwater_vm
hstrerror
idtype_t
ifa_broadaddr
ifa_cacheinfo
ifa_dstaddr
ifa_family
ifa_index
ifa_prefered
ifa_prefixlen
ifa_scope
ifa_valid
ifaddrmsg
ifc_buf
ifc_len
ifc_req
ifconf
ifi_change
ifi_family
ifi_flags
ifi_index
ifi_type
ifinfomsg
ifmap
ifr_addr
ifr_bandwidth
ifr_broadaddr
ifr_data
ifr_dstaddr
ifr_flags
ifr_hwaddr
ifr_ifindex
ifr_map
ifr_metric
ifr_mtu
ifr_name
ifr_netmask
ifr_newname
ifr_qlen
ifr_slave
ifreq
inheritable
input_absinfo
input_event
input_event_sec
input_event_usec
input_id
input_keymap_entry
input_mask
io_event
iocb
irq
irq_count
irq_delay_max
irq_delay_min
irq_delay_total
isalnum_l
isalpha_l
isblank_l
iscntrl_l
isdigit_l
isgraph_l
islower_l
isprint_l
ispunct_l
isspace_l
isupper_l
iswalnum_l
iswalpha_l
iswblank_l
iswcntrl_l
iswctype_l
iswdigit_l
iswgraph_l
iswlower_l
iswprint_l
iswpunct_l
iswspace_l
iswupper_l
iswxdigit_l
isxdigit_l
keycode
known
lchmod
left_coeff
left_saturation
length
lgetxattr
listxattr
llistxattr
lremovexattr
lseek64
lsetxattr
lstat64
lutimes
magnitude
maximum
mem_end
mem_start
minimum
mkostemps
mkstemps
mmap64
name_out
nda_cacheinfo
ndm_confirmed
ndm_family
ndm_flags
ndm_ifindex
ndm_pad1
ndm_pad2
ndm_refcnt
ndm_state
ndm_type
ndm_updated
ndm_used
ndmsg
nivcsw
nl_family
nl_groups
nl_pad
nl_pid
nl_pktinfo
nla_bitfield32
nla_len
nla_type
nlattr
nlmsg_flags
nlmsg_len
nlmsg_pid
nlmsg_seq
nlmsg_type
nlmsgerr
nlmsghdr
np_low
np_plane
nvcsw
obj
official
open64
openat64
periodic
permitted
phase
plane
preadv2
proto
proto_out
pwritev2
read_bytes
read_char
read_syscalls
readdir64
removexattr
replay
resolution
right_coeff
right_saturation
rta_cacheinfo
rta_clntref
rta_error
rta_expires
rta_id
rta_lastuse
rta_len
rta_ts
rta_tsage
rta_type
rta_used
rtattr
rtgen_family
rtgenmsg
rtm_dst_len
rtm_family
rtm_flags
rtm_protocol
rtm_scope
rtm_src_len
rtm_table
rtm_tos
rtm_type
rtmsg
rtnexthop
rtnh_flags
rtnh_hops
rtnh_ifindex
rtnh_len
rumble
s6_addr16
s6_addr32
scancode
selector
sendfile64
setns
settimeofday
setxattr
shares
sockaddr_nl
stack_size
stack_top
start_level
stat64
statfs64
strcasecmp_l
strcoll_l
strerror_l
strncasecmp_l
strong_magnitude
strxfrm_l
suffix
swapin_count
swapin_delay_max
swapin_delay_min
swapin_delay_total
taskstats
tcm__pad1
tcm__pad2
tcm_family
tcm_handle
tcm_ifindex
tcm_info
tcm_parent
tcmsg
thrashing_count
thrashing_delay_max
thrashing_delay_min
thrashing_delay_total
tokens
tolower_l
toupper_l
towctrans_l
towlower_l
towupper_l
trigger
truncate64
tstamp
types
unshare
vendor
version
virtmem
waitid
waveform
wctrans_l
wctype_l
weak_magnitude
wpcopy_count
wpcopy_delay_max
wpcopy_delay_min
wpcopy_delay_total
write_bytes
write_char
write_syscalls
```

</details>

- C library and runtime: identifiers gone (2): `timed`, `udp`

## Language and targets

### Predefined macros

Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers (default options, so `gnu23` and `gnu++23`).

| Language | Macros | Added | Removed | Value changed |
| --- | ---: | ---: | ---: | ---: |
| C | 431 | 3 | 0 | 1 |
| C++ | 826 | 3 | 0 | 1 |

- C: macros added (3): `__FTLC_MAJOR__ 0`, `__FTLC_MINOR__ 5`, `__FTLC_PATCHLEVEL__ 5`
- C: value changed (1): `__VERSION__: "ftlc" -> "ftlc 0.5.5"`
- C++: macros added (3): `__FTLC_MAJOR__ 0`, `__FTLC_MINOR__ 5`, `__FTLC_PATCHLEVEL__ 5`
- C++: value changed (1): `__VERSION__: "ftlc" -> "ftlc 0.5.5"`

### Feature-test macro table in the source

Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).

No difference: 173 entries.

### Features the source lists as unsupported

Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "FTLC does not support ..." errors).

<details><summary>Entries added (1)</summary>

```text
ext_vector_type: Clang's `ext_vector_type` attribute (`vector_size` works)
```

</details>

- Entries removed (1): `` clear_padding: `__builtin_clear_padding` ``

## Documentation

### Upstream's notes for this release

Quoted in full from `docs/changes.md` of tag `0.5.5` ([upstream file](https://github.com/rysana-os/ftlc/blob/0.5.5/docs/changes.md), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a number is written `\#`, so that issue numbers do not link to this repository; the text is otherwise unchanged.

> **0.5.5 (2026-12-29)**
>
> - Many more Linux library names: the `<linux/input.h>`, netlink, capability and `<linux/hidraw.h>` definitions, the extended-attribute calls, `dup3`, `waitid`, `copy_file_range`, `setns`, `unshare`, the `*64` file functions and others. `__has_include` finds the Linux headers the library provides.
> - `__builtin_clear_padding`, `__cxa_demangle`.
> - `std::print` and `std::println` are declared only with `<print>`.
> - A `switch` on a floating-point or pointer value is an error, as in GCC and Clang (it was a warning).
> - The release has FTLC itself as a WebAssembly module (experimental): `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm`.
> - Various bug fixes and performance improvements.

The section names no issue number.

The sections of earlier releases are the same as in tag `0.5.4`.

### Documentation files

Source: `git diff -U0 0.5.4 0.5.5 -- docs/ readme.md`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `docs/build.md` | modified | 6 | 1 |
| `docs/changes.md` | modified | 9 | 0 |
| `docs/differences.md` | modified | 11 | 5 |
| `docs/install.md` | modified | 4 | 2 |
| `docs/targets.md` | modified | 4 | 3 |
| `docs/targets/wasm.md` | modified | 11 | 1 |

`docs/build.md` (+6, -1 lines):

```diff
-With an installed `ftlc`, from the release's top directory:
+With an installed `ftlc` on x86-64 Linux, from the release's top directory (on another machine see
+[other targets](#other-targets)):
+On an arm64 machine, build for that target from the start: use the installed `ftlc` in place of `build/stage2`, and the
+last command is not needed: `build/cross-$target` runs there. On arm64 Linux give `-fsigned-char` to every one of these
+commands, also to the one that builds `mkembed`; on macOS leave out `-static`.
+
```

`docs/changes.md` (+9, -0 lines):

```diff
+## 0.5.5 (2026-12-29)
+
+- Many more Linux library names: the `<linux/input.h>`, netlink, capability and `<linux/hidraw.h>` definitions, the extended-attribute calls, `dup3`, `waitid`, `copy_file_range`, `setns`, `unshare`, the `*64` file functions and others. `__has_include` finds the Linux headers the library provides.
+- `__builtin_clear_padding`, `__cxa_demangle`.
+- `std::print` and `std::println` are declared only with `<print>`.
+- A `switch` on a floating-point or pointer value is an error, as in GCC and Clang (it was a warning).
+- The release has FTLC itself as a WebAssembly module (experimental): `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm`.
+- Various bug fixes and performance improvements.
+
```

<details><summary>`docs/differences.md` (+11, -5 lines)</summary>

```diff
-- A missing system header (`<sys/...>`, `<linux/...>` ...) is read as empty; `__has_include` gives 0.
-  `-D_FORTIFY_SOURCE` and `-D_GLIBCXX_ASSERTIONS` have no effect. `-fhardened` turns on heap checks and stack
-  canaries on x86-64 (not `-pie`); other targets warn and go without canaries.
-  (`202400`) adds contracts (experimental).
-- Threads cannot be canceled (`pthread_cancel` returns `ENOSYS`); robust mutexes behave as normal ones; no
+- A system header FTLC does not provide (`<sys/...>`, `<linux/...>` ...) is read as empty when included, and
+  `__has_include` gives 0 for it; on Linux, `__has_include` gives 1 for the kernel and glibc headers the library
+  provides (such as `<linux/input.h>`, `<linux/netlink.h>`, `<sys/xattr.h>`).
+  `-D_FORTIFY_SOURCE` and `-D_GLIBCXX_ASSERTIONS` have no effect. `-fhardened` turns on heap checks, bounds checks
+  for `[]`, `front` and `back` of `std::vector`, `std::string`, `std::string_view`, `std::array` and `std::span` and
+  for `*` and `->` of an empty `std::optional`, and stack canaries on x86-64 (not `-pie`); other targets warn and go
+  without canaries.
+  (`202400`) adds contracts and pack indexing (experimental).
+- No Clang `ext_vector_type`; GCC's `vector_size` works.
+- Thread cancellation is deferred only, and only `pthread_testcancel` and the condition variable waits act on it,
+  not `read`, `sleep` or other blocking calls; robust mutexes behave as normal ones; no
```

</details>

`docs/install.md` (+4, -2 lines):

```diff
-The release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux, macOS on Apple silicon and x86-64 Windows. The
-ftlc upgrade   # the newest release (ftlc upgrade 0.5.4: that version)
+The release has binaries for x86-64 (2013+) Linux and, experimental, arm64 Linux, macOS on Apple silicon and x86-64 Windows,
+and FTLC as a [WebAssembly module](targets/wasm.md) (`ftlc-wasm64-wasi.wasm`, `ftlc-wasm32-wasi.wasm`: experimental; the
+installer does not fetch them). The
+ftlc upgrade   # the newest release (ftlc upgrade 0.5.5: that version)
```

`docs/targets.md` (+4, -3 lines):

```diff
-| WebAssembly (WASI) | experimental; built from `src/` | [wasm](targets/wasm.md) |
-but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). WebAssembly:
-[build from source](build.md).
+| WebAssembly (WASI) | experimental; released as modules | [wasm](targets/wasm.md) |
+but has had little real use: please [report bugs](https://rysana.com/ftlc/issues). The WebAssembly files are
+FTLC itself as a module, for a WASI engine; a compiler that runs on Linux and writes modules is
+[built from source](build.md).
```

`docs/targets/wasm.md` (+11, -1 lines):

````diff
-Experimental: `ftlc-wasm64-wasi` (64-bit memory) and `ftlc-wasm32-wasi` (32-bit memory), WASI preview 1.
+Experimental: `wasm64-wasi` (64-bit memory) and `wasm32-wasi` (32-bit memory), WASI preview 1.
+
+The release's `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm` are FTLC itself as a module: each runs in a WASI
+engine and compiles to a module of its own target, on one thread. With Wasmtime:
+
+```sh
+wasmtime run --dir . ftlc-wasm32-wasi.wasm hello.c -o hello.wasm
+wasmtime run hello.wasm
+```
+
+A compiler that runs on Linux and writes modules is [built from source](../build.md).
````

## Training programs and plugins

Source: the files of `src/tools/train/` and `plugins/` of the tag; `ftlc --plugins` of the released compiler.

- Training programs added (2): `options.h`, `registry.h`
- Training programs changed (5): `options.cpp`, `options_threads.cpp`, `registry.cpp`, `registry_noexc.cpp`, `registry_threads.cpp`

- Plugin files changed (2): `build.sh`, `si/si.cpp`

`ftlc --plugins` of the released x64-linux compiler prints nothing.

## Release workflow and `.github`

Source: `git diff -U0 0.5.4 0.5.5 -- .github/`, per file.

| File | Status | Lines added | Lines removed |
| --- | --- | ---: | ---: |
| `.github/workflows/release.yml` | modified | 2 | 2 |

`.github/workflows/release.yml` (+2, -2 lines):

```diff
-            name=${name#\*} target=${name#ftlc-} target=${target%.exe}
-              wasm64-wasi) hosted=-Wno-unused-function ;;
+            name=${name#\*} target=${name#ftlc-} target=${target%.exe} target=${target%.wasm}
+              wasm64-wasi | wasm32-wasi) hosted=-Wno-unused-function ;;
```
