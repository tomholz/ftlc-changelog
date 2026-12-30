# FTLC 0.4.27

Released 2026-12-27, after 0.4.26. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 15 |
| of these, shown by a test on the released compilers | 6 |
| read from the source only | 9 |
| also stated by upstream (notes or a closing comment) | 2 |
| Issue examples that behave as expected from this release on | 0 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have one specific bullet, on the executable for Windows, and one general bullet; the general one is linked to nothing. Three issues are linked that the digest does not list for this release (79, 222, 523); each link says why.

## Behaviour that changes (2)

**c++/overload-and-lookup**

- An alias attribute on a function whose name begins with 'operator' (for example operator new) no longer replaces the name's lookup entry by the alias target. (*read*) `c07`
  - Note: No difference was shown: three programs with an aliased operator new behaved the same with both releases. Upstream's docs/differences.md states, in this release and the one before, that containers and strings do not call a replaced operator new.

**c-library**

- On arm64 Linux, a program that defines its own getpagesize no longer changes the page size that FTLC's library uses internally. (*read*) `c11`
  - Note: Read from the source only. On other targets the library uses a constant page size.

## New (1)

**build-and-release**

- An executable for x86-64 Windows (x64-windows) is now part of the release, with an installation script for PowerShell. (*read*, **upstream**; [#79](https://github.com/rysana-os/ftlc/issues/79)†) `c01`
  - Note: Rests on upstream's bullet 1, checksums.txt and the documents, not on a reader's entry; upstream's documents call the target experimental. No class of effect fits a new release file, so it stands as unknown. The issue stays open: its other items (Windows headers, native build instructions and others) are not part of this change.

## Fixes (11)

**c++-library**

- After fseek or freopen on stdin, input that std::cin had already buffered is marked as out of date also when the read position happens to be the same. (*read*) `c14`
  - Note: No difference was shown by three programs. In one of them, which reads through rdbuf()->sgetc() around fseek, both releases return the old character where GCC and Clang return the new one.

**c-library**

- In C++ programs, volatile accesses inside FTLC's own C runtime are now kept as volatile; for example std::sin called under FE_UPWARD now returns the value GCC and Clang print. (**tested**) `c04`
  - Note: Shown by a test for std::sin under FE_UPWARD; exp, pow and log, and the other rounding modes, gave the same results with both releases. That the function __ftl_directed is behind the difference is inferred from the source.
- When the program defines its own malloc, storage obtained by new, std::map nodes and other runtime allocations now comes from that malloc instead of FTLC's internal free lists. (**tested**, **upstream**; [#516](https://github.com/rysana-os/ftlc/issues/516)) `c05`
  - Note: Upstream's docs/differences.md states the new behaviour in a line added at this release: a program that defines its own malloc and free gets the library's allocations through them too. The issue is open and describes a case that starts with this change: when the program's malloc returns an address that is not aligned enough, aligned_alloc returns a block of FTLC's own, which the program later passes to its own free. The issue's example exits with 2 (address not aligned) before this release and with 1 (block unknown to the program's free) from this release on; GCC and Clang builds of it also exit with 1 on the machine used. The variants for calloc, exceptions and aligned allocation were read by the reader, not tested.
- A C library function replaced through __attribute__((alias(...))), such as malloc or realloc, is now also used by the calls that FTLC's own library makes and by source files that stand before the replacement on the command line. (**tested**; [#87](https://github.com/rysana-os/ftlc/issues/87)) `c06`
  - Note: Sources differ on the release: the maintainer's comment names 0.5.0 for the issue, while its example changes from '0 1' to '1 1' at 0.4.27 and stays so. The part on the order of files comes from the issue; the reader's test shows the library's own calls. GCC and Clang print '0 1' for the example with the command as given; the report's expected output is for GCC with -fno-builtin.
- In C++, an extern "C" definition in the program of a C library function, with the same parameter types as FTLC's own, now also replaces the library's function in source files that stand before it on the command line, as was already done in C. (*read*; [#523](https://github.com/rysana-os/ftlc/issues/523)†) `c08`
  - Note: Effect changed from unknown to wrong-code after the issue's table (caller first: -1 with 0.4.26, 42 with 0.4.27); that variant was not run for this record. The reader's three programs, each run with both releases, showed no difference. The issue's main example, where a parameter type differs from FTLC's own, is not covered by this change; the maintainer's comment names 0.5.3 for it.
- On arm64 Linux systems with pages larger than 4 KiB, freed memory is now returned to the system in whole pages of the actual size, so that live memory next to a freed block is not cleared. (*read*; [#222](https://github.com/rysana-os/ftlc/issues/222)†) `c12`
  - Note: Effect changed from memory to wrong-code: the issue reports that the system rounds the length up to its own page size and so clears neighbouring live allocations; the reader had noted only that the call could fail. Not run for this record. Sources differ on the release: the maintainer's comment names 0.5.0, while the source of these two functions changes at 0.4.27. The other places the issue lists (lengths for mmap and mremap in malloc.c, a reused thread stack in linux.c) still round to 4096 at the tags 0.4.27 and 0.5.0.
- freopen on a stream other than stdin, stdout and stderr keeps the old descriptor open until the new file is opened, so reopening through /proc/self/fd/N or /dev/fd/N works. (**tested**) `c13`

**c/front-end**

- A float or double passed as input to an inline assembly statement with an empty or barrier template no longer goes through a conversion to integer, so no inexact or invalid exception flag is raised. (**tested**) `c09`

**codegen-a64**

- On arm64, the floating-point comparisons <, <=, > and >= now raise the invalid exception flag when an operand is a quiet NaN; == and != do not. (*read*) `c02`
  - Note: Read from the source only: arm64 compilers were not run for this record.

**codegen-x64**

- On x64, when several floating-point registers are exchanged at once and a temporary register is needed, a register that already holds a finished result of the exchange is no longer chosen as the temporary. (*read*) `c03`
  - Note: Read from the source; the reader's two programs gave the same, correct output with both releases.

**optimizer**

- When four neighbouring floats are loaded directly after stores that may overlap them, the vectorized load is no longer placed ahead of the vectorized store. (**tested**) `c10`

## Internal (1)

<details><summary><b>build-and-release</b> (1)</summary>

- The version number is 0.4.27. (*read*) `c15`

</details>

## Issues linked by their text alone (3)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#79](https://github.com/rysana-os/ftlc/issues/79) (`c01`).

Closed: [#222](https://github.com/rysana-os/ftlc/issues/222) (`c12`), [#523](https://github.com/rysana-os/ftlc/issues/523) (`c08`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

No issue example behaves as expected from this release on.

<details><summary>Issues connected with this release that no change above could be linked to (2)</summary>

- [#882](https://github.com/rysana-os/ftlc/issues/882): A report about the clock's step on a64-macos. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.27), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.27), [difference to 0.4.26](https://github.com/rysana-os/ftlc/compare/0.4.26...0.4.27).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.27/`](../../readings/0.4.27/) (the readers' entries and tests).
