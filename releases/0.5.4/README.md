# FTLC 0.5.4

Released 2026-12-29, after 0.5.3. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 5 |
| of these, shown by a test on the released compilers | 4 |
| read from the source only | 1 |
| also stated by upstream (notes or a closing comment) | 4 |
| Issue examples that behave as expected from this release on | 2 |
| Issue examples that worked before and differ from this release on | 1 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Both specific bullets of upstream's notes are linked; the general one is linked to nothing. Every change with a visible effect is connected with an issue.

## New (2)

**codegen-x64**

- The musttail attribute, in the spellings __attribute__((musttail)), [[gnu::musttail]] and [[clang::musttail]], is now read: a call returned with it is not inlined and is made as a jump when all its arguments are passed in registers, on x86-64 and WebAssembly at -O0 as well. (**tested**, **upstream**; [#408](https://github.com/rysana-os/ftlc/issues/408)†, [#1839](https://github.com/rysana-os/ftlc/issues/1839)) `c01`
  - Note: The issue stays open: its example passes seven arguments, one of them on the stack; that call is still an ordinary call, and the example's result is the same on both releases. Shown by a test at -O0 on x64-linux; the effect on inlining and the WebAssembly part were read. Upstream's docs/differences.md adds the condition that nothing in the caller's frame can reach the callee. The example of [#1839](https://github.com/rysana-os/ftlc/issues/1839), such a call through a function pointer with six integer arguments, prints 30000001 at -O2 up to 0.5.3; from 0.5.4 on it builds without a warning and ends with a segmentation fault.

**diagnostics**

- A new warning, -Wmusttail, on by default, tells when a musttail return does not become a tail call, and why. (**tested**, **upstream**; [#408](https://github.com/rysana-os/ftlc/issues/408)†) `c02`
  - Note: Sources differ on other compilers: upstream's docs/differences.md says that GCC and Clang reject a musttail call that FTLC leaves as an ordinary call. In the reader's tests both reject the forms with a value that is not a call and with a destructor, both accept the form with arguments on the stack, and for a call through a pointer at -O0 GCC accepts and Clang rejects. The table's result for the issue's example does not change, because a warning does not change the exit status.

## Fixes (2)

**c-library**

- A single output of more than 64 KiB to stdout is now written completely after a short write, and a failed write sets errno and the error state of stdout. (**tested**, **upstream**; [#524](https://github.com/rysana-os/ftlc/issues/524)) `c04`
  - Note: The setting of errno is shown by the issue's example, not by the reader's tests. According to the maintainer's comment a write interrupted before anything was written (EINTR) is not repeated, as in glibc.

**driver-and-options**

- An -O option on a command that links object files is now the optimization level of that link, also when the objects were compiled with a higher one; without the option the highest level among the inputs is used, as before. (**tested**, **upstream**; [#392](https://github.com/rysana-os/ftlc/issues/392)) `c03`
  - Note: Kind changed from behaviour to fix: the issue reports that -O0 on the command had no effect, and its example gives the expected result from this release on. The effect stays unknown because no class fits: what differs is the generated code and, according to the issue, the debug information, not the program's output. In the reader's test, which links only an object file, GCC and Clang make the same program at both levels, because their object files hold finished machine code.

## Internal (1)

<details><summary><b>build-and-release</b> (1)</summary>

- Internal: the release workflow can use another runner and prints a summary with the time of the self-compilation, and the version number changes. (*read*) `c05`

</details>

## Issues linked by their text alone (1)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#408](https://github.com/rysana-os/ftlc/issues/408) (`c01`), [#408](https://github.com/rysana-os/ftlc/issues/408) (`c02`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.4 on (2):** [#392](https://github.com/rysana-os/ftlc/issues/392), [#524](https://github.com/rysana-os/ftlc/issues/524)

**Worked before and differ from 0.5.4 on (1), each read by hand:**

- [#1839](https://github.com/rysana-os/ftlc/issues/1839). Still differs on 0.5.9. At -O2 the program prints the expected 30000001 up to 0.5.3; from 0.5.4 to 0.5.9 it compiles without a warning and ends with a segmentation fault (exit code 139), which is the reported outcome. The report names only 0.5.9; gcc and clang print the expected number. Change: `c01`.

<details><summary>Issues connected with this release that no change above could be linked to (8)</summary>

- [#429](https://github.com/rysana-os/ftlc/issues/429): An open report about run time. The maintainer's comment names 0.5.4 only as the release to which 0.5.5 is compared; no entry could be connected.
- [#502](https://github.com/rysana-os/ftlc/issues/502): An open report about run time. The maintainer's comment names 0.5.4 only as the release to which 0.5.5 is compared; no entry could be connected.
- [#503](https://github.com/rysana-os/ftlc/issues/503): An open report about run time. The maintainer's comment names 0.5.4 only as the release to which 0.5.5 is compared; no entry could be connected.
- [#526](https://github.com/rysana-os/ftlc/issues/526): A report about run time. The maintainer names 0.5.4 only as the release to which 0.5.5 is compared, and 0.5.7 for the fix; no entry could be connected.
- [#549](https://github.com/rysana-os/ftlc/issues/549): An open report about run time. The maintainer's comment names 0.5.4 only as the release to which 0.5.5 is compared; no entry could be connected.
- [#882](https://github.com/rysana-os/ftlc/issues/882): A report about the clock's step on a64-macos. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#1942](https://github.com/rysana-os/ftlc/issues/1942): The example prints an address as its second number, and only that number changes here. The first number is the same on both releases.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.4), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.4), [difference to 0.5.3](https://github.com/rysana-os/ftlc/compare/0.5.3...0.5.4).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.4/`](../../readings/0.5.4/) (the readers' entries and tests).
