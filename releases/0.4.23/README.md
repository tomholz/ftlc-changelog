# FTLC 0.4.23

Released 2026-12-26, after 0.4.22. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 21 |
| of these, shown by a test on the released compilers | 14 |
| read from the source only | 7 |
| also stated by upstream (notes or a closing comment) | 3 |
| Issue examples that behave as expected from this release on | 1 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have one specific bullet, on the executables for arm64 Linux and macOS, and one general bullet; the general one is linked to nothing. Most changes rest on the source difference alone.

## Behaviour that changes (2)

**codegen-x64**

- In assembly code, `movl $imm, %reg32` is encoded in 5 bytes (6 for r8d to r15d), one byte shorter than before. (**tested**) `c02`

**preprocessor**

- `__cpp_range_based_for` is now 202211 (before: 201603). (**tested**) `c08`
  - Note: The reader's test prints 202211 with GCC and Clang too. Only the macro's value was seen in the source difference, no change to the lifetime rule it stands for.

## New (4)

**build-and-release**

- Executables for arm64 Linux (a64-linux) and macOS on Apple silicon (a64-macos) are now part of the release, next to the one for x86-64 Linux. (*read*, **upstream**; [#4](https://github.com/rysana-os/ftlc/issues/4)†) `c01`
  - Note: Rests on upstream's bullet 1, checksums.txt and the documents, not on a reader's entry; upstream's documents call both targets experimental. No class of effect fits a new release file, so it stands as unknown. The issue also reports that building from source with Clang on macOS stops at several places; this change does not concern that part. According to the documents, the installation script and 'ftlc upgrade' work on both systems, the arm64 Linux executable needs a CPU with ARMv8.1 (LSE atomics), and the macOS executable is not notarized, so a copy downloaded with a browser needs its quarantine attribute removed.

**diagnostics**

- `#pragma GCC diagnostic` (or clang) accepts four more warning names as other names of FTLC's own: tautological-compare and logical-op (redundant-expr), reorder-ctor (reorder), delete-non-abstract-non-virtual-dtor (delete-non-virtual-dtor). (**tested**) `c19`

**driver-and-options**

- On hosts other than x86-64 Linux, `--version`, the help texts, `ftlc upgrade` and the internal-error message also print a line saying that FTLC on that system is experimental. (*read*) `c03`
  - Note: Not tested: the code is absent from the x64-linux build. The arm64 Linux and macOS executables that upstream's bullet 1 names are in a change of their own.
- On arm64 Linux, an ftlc built by FTLC checks at start-up for LSE atomics (ARMv8.1) and, where they are missing, exits with status 1 and a message naming the CPUs it needs. (*read*, **upstream**) `c04`
  - Note: Read from the source only. Upstream's docs/targets/a64-linux.md describes the same message and exit status, and adds that a program built by FTLC still starts on such a CPU and stops when it executes an atomic operation.

## Fixes (9)

**c++-library**

- An explicit call of the assignment operator, `s.operator=(x)` or `v.operator=(x)`, is accepted for std::string and std::vector objects. (**tested**) `c13`

**c++/overload-and-lookup**

- In a class derived from std::vector or std::string, `obj.vector::size()` or `obj.basic_string::length()` now calls the base class's member; before, it called a member of the same name in the derived class. (**tested**) `c06`

**c++/parse**

- A variable initialised in parentheses with a static member of a nested class of a template instance, as in `int x(Alias::Inner::value);`, is accepted where the instance was not yet completed. (**tested**) `c05`
  - Note: Old message in the reader's test: "expected ')' but found '::'".
- In a generic lambda without a capture, a constant local variable of the enclosing function used as the right operand of a binary '&', as in 'flags & mask', no longer ends in an internal compiler error; taking the address of such a variable is now reported as 'is not captured'. (**tested**, **upstream**; [#1](https://github.com/rysana-os/ftlc/issues/1)) `c07`
  - Note: Effect changed from diagnostic to crash and area from diagnostics to c++/parse: the issue shows the visible effect of the second half of the entry, which the reader's test e06b.cpp (a parenthesised '&(n)') did not show. According to the issue, whether the old release stopped also depended on the function's other local variables. The second effect is the new message: for '&n' without a capture both releases exit with status 1, the old one without a message. The issue names Lowerer::var_slot as the place where the old compiler stopped; the consistency check added there (internal change of this release) exists only in checked builds.

**c++/templates**

- The initialiser of a non-constexpr variable template array of class type is now built in the start-up function instead of in the function that first uses the template. (*read*) `c09`
  - Note: Not shown by a test: the reader's program, whose elements take temporaries with a destructor, ends in an internal compiler error (signal 11) with both releases and is accepted by GCC and Clang.
- In a local class of a function template, a class-type template parameter can now be used where the use is resolved after the class body, such as in a generic lambda in a member function; before, it was an undeclared identifier. (**tested**) `c10`
- Template argument deduction now compares the type of an `auto` template argument with the literal in the pattern, so that partial specialisations and overloads for `V<1, T>` and `V<1L, T>` are told apart. (**tested**) `c11`
- Class template argument deduction through an alias template keeps the type, address or template of a fixed argument, as in `template<class T> using A = Box<T, 'a'>`; before, only an integer value was kept. (**tested**) `c12`
  - Note: The second effect is compile-accepts: with a pointer or a template as the fixed argument the old release rejected the reader's program.
- Names in the arguments of a partial specialisation are looked up where the specialisation was declared, not in the class that uses the template; a member with the same name no longer changes which specialisation is chosen. (**tested**) `c15`

## Speed and memory (4)

**c++-library**

- std::binomial_distribution uses a rejection method with tables made in the constructor when min(p, 1-p) times t is large, and draws far fewer random numbers per value; the values for a given seed differ from the previous release. (**tested**) `c16`
  - Note: The C++ standard leaves the sequence of values open. The distribution object is larger, because it holds the tables.

**c++/templates**

- Partial specialisations whose fixed template-id arguments or literal arguments differ from the given ones are ruled out sooner: a full match is no longer tried when a specialisation without parameters has another literal value. (*read*) `c14`
  - Note: Compile time only; not measured.

**c-library**

- strcasestr takes linear time on inputs with many long partial matches; before, the time could grow with the product of both lengths. (**tested**) `c17`
- calloc of a large block that reuses a freed one clears only its first 8 MB and leaves the rest, already given back to the system, untouched, so that less memory becomes resident. (**tested**) `c18`

## Internal (2)

<details><summary><b>build-and-release</b> (1)</summary>

- The release workflow builds FTLC's two build tools with the previous release's compiler and falls back to g++-14 if that fails. (*read*) `c21`

</details>

<details><summary><b>other</b> (1)</summary>

- Internal changes without a visible effect: comma() called without a null check, pre-interned symbols compared instead of strings, fewer copies, shared helpers, unused includes and a parameter removed, a new check in checked builds, the version number. (*read*) `c20`

</details>

## Issues linked by their text alone (1)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: none.

Closed: [#4](https://github.com/rysana-os/ftlc/issues/4) (`c01`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.4.23 on (1):** [#1](https://github.com/rysana-os/ftlc/issues/1)

<details><summary>Issues connected with this release that no change above could be linked to (3)</summary>

- [#902](https://github.com/rysana-os/ftlc/issues/902): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64 that, by its title, starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#1602](https://github.com/rysana-os/ftlc/issues/1602): An open report about memory use when a constructor throws while a std::vector grows. Its result is marked as changing here only because the printed memory figure differs by 4 KB; the growth it describes is the same on both releases, and no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.23), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.23), [difference to 0.4.22](https://github.com/rysana-os/ftlc/compare/0.4.22...0.4.23).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.23/`](../../readings/0.4.23/) (the readers' entries and tests).
