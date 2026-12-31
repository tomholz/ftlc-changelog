# FTLC 0.5.1

Released 2026-12-28, after 0.5.0. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 2 |
| of these, shown by a test on the released compilers | 1 |
| read from the source only | 1 |
| also stated by upstream (notes or a closing comment) | 2 |
| Issue examples that behave as expected from this release on | 1 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

The source difference under src/ consists of the two changes listed here and the version number. Upstream's notes for this release have only the general bullet, which is linked to nothing.

## Fixes (2)

**build-and-release**

- FTLC's own source can again be compiled with Clang 23: an assignment through a conditional expression to one of two bit-fields is written as if/else; the version number is 0.5.1. (*read*, **upstream**; [#881](https://github.com/rysana-os/ftlc/issues/881)) `c02`
  - Note: Kind and effect changed from internal / none-visible: the issue shows that the change matters to people who build FTLC from source with Clang. FTLC's output is not affected. No build was made for this record. The issue's example is a test of Clang, not of FTLC, and compiles with FTLC on both releases.

**c++/overload-and-lookup**

- A call to a function with 16 or more overloads, one of which takes a std::string or std::vector, no longer ends in an internal compiler error, and that overload is no longer passed over for one with '...' when the argument's class is derived from std::string. (**tested**, **upstream**; [#880](https://github.com/rysana-os/ftlc/issues/880)) `c01`
  - Note: The second effect is wrong-code, shown by the issue's example: with an additional overload that takes '...', 0.5.0 compiles the call and selects that overload (exit status 1), 0.5.1 selects the one that takes std::string& (exit status 0). The issue's example also shows that the releases before 0.5.0 compile both variants as expected.

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.1 on (1):** [#880](https://github.com/rysana-os/ftlc/issues/880)

<details><summary>Issues connected with this release that no change above could be linked to (7)</summary>

- [#456](https://github.com/rysana-os/ftlc/issues/456): The maintainer's comment names 0.5.1 as a release where the example still fails, and a later one names 0.5.7 for the fix; its result is the same on both releases.
- [#525](https://github.com/rysana-os/ftlc/issues/525): The maintainer's comment names 0.5.1 as a release where the example still fails, and a later one names 0.5.7 for the fix; its result is the same on both releases.
- [#568](https://github.com/rysana-os/ftlc/issues/568): An open report about run time. The maintainer's comment names 0.5.1 as unchanged; no entry could be connected.
- [#613](https://github.com/rysana-os/ftlc/issues/613): The example compiles from 0.5.0 on; the maintainer's comment names 0.5.1 only to say so.
- [#693](https://github.com/rysana-os/ftlc/issues/693): Open. The maintainer's comment names 0.5.1 as a release where the example still fails; its result is the same on both releases.
- [#706](https://github.com/rysana-os/ftlc/issues/706): The maintainer's comments name 0.5.1 as a release where the example still fails and 0.5.5 for the fix; its result is the same on both releases.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.1), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.1), [difference to 0.5.0](https://github.com/rysana-os/ftlc/compare/0.5.0...0.5.1).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.1/`](../../readings/0.5.1/) (the readers' entries and tests).
