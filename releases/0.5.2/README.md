# FTLC 0.5.2

Released 2026-12-28, after 0.5.1. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 20 |
| of these, shown by a test on the released compilers | 18 |
| read from the source only | 2 |
| also stated by upstream (notes or a closing comment) | 16 |
| Issue examples that behave as expected from this release on | 18 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have only the general bullet, which is linked to nothing. Every change except the version number is connected with an issue; most of these issues were closed by the maintainer as fixed in 0.5.2.

## Fixes (19)

**c++-library**

- push_back on a std::vector now accepts a non-const argument of another class type whose conversion function template is not const. (**tested**, **upstream**; [#301](https://github.com/rysana-os/ftlc/issues/301)) `c11`
  - Note: A second effect, wrong-code: with an aggregate as the element type, the issue's other example compiled and stored an empty element.
- Copy assignment of a std::shared_future to itself now keeps its shared state. (**tested**, **upstream**; [#743](https://github.com/rysana-os/ftlc/issues/743)) `c18`

**c++/classes**

- A new-expression for a volatile type, as in 'new const volatile T', now keeps volatile in the type of its result. (**tested**, **upstream**; [#379](https://github.com/rysana-os/ftlc/issues/379)) `c04`
  - Note: Effect changed from wrong-code to compile-accepts: in the issue's example the lost volatile made valid code fail to compile. The reader's test shows the changed type through std::is_same_v in a built program.
- Returning a local std::vector or std::string from a function whose return type is a class constructed from it now moves the object instead of copying it. (**tested**, **upstream**; [#302](https://github.com/rysana-os/ftlc/issues/302)) `c06`
  - Note: A second effect, compile-accepts: the issue's second example, a std::vector of std::unique_ptr, was rejected and now compiles.

**c++/constant-evaluation**

- The constant evaluator now keeps the elements of a constant object's flexible array member, so a constant expression can read them. (**tested**; [#215](https://github.com/rysana-os/ftlc/issues/215)†) `c08`
  - Note: The sources name two releases for the issue: its example stopped the compiler up to 0.4.28 and compiles from 0.5.0 on, the release the maintainer first named; the follow-up places the fix of the cause, a write outside the block, in 0.5.2. GCC and Clang both reject the reader's test, which is C++; flexible array members are an extension there.
- In constexpr and global objects, initializing an empty base class with {} no longer overwrites the first byte of another base. (**tested**, **upstream**; [#169](https://github.com/rysana-os/ftlc/issues/169)) `c09`
  - Note: Effect changed from unknown after the issue's example, whose program read a wrong value with the old release. The reader's own test shows no difference.
- A cast to an integer of a pointer that is a plain number, as in an offsetof written with casts, is now evaluated at compile time, so it can initialize constant data and give an array bound in C++. (**tested**, **upstream**; [#368](https://github.com/rysana-os/ftlc/issues/368)) `c10`
  - Note: A second effect, wrong-code: in the issue's example the initializer ran at run time, after code that already read the object. Casts of real object and function addresses are still refused, as the maintainer states. Clang accepts the reader's C++ test with a warning that the bound is an extension.

**c++/parse**

- A type declared in a block of a member function is now found when the class or one of its base classes has a member of the same name. (**tested**, **upstream**; [#681](https://github.com/rysana-os/ftlc/issues/681)) `c02`
  - Note: A second effect, wrong-code: in the issue's example the old release compiled and called the inherited function in place of the cast. The reader's base-class test showed no difference; the issue's example has two base classes and does.

**c++/templates**

- The parser now handles a template instantiation that gives no type before a nested name such as '::type', a case in which it read through a null pointer. (*read*; [#613](https://github.com/rysana-os/ftlc/issues/613)†) `c03`
  - Note: Effect changed from unknown to crash after the issue, whose example stopped the compiler up to 0.4.28. That example already compiles from 0.5.0 on, the release the maintainer first named; the follow-up places the null check itself in 0.5.2. The reader found no program that behaves differently between 0.5.1 and 0.5.2.
- A member template conversion operator whose target starts with '::' is now recognized as a conversion. (**tested**; [#347](https://github.com/rysana-os/ftlc/issues/347)) `c12`
  - Note: The maintainer stated that 0.5.2 fixes the case of the issue's title, 0.5.3 a second one, and that a third remained; the issue was closed after a retest with 0.5.7.
- The type of a non-type template parameter is now looked up where the template is declared, not in the class that uses the template. (**tested**, **upstream**; [#300](https://github.com/rysana-os/ftlc/issues/300)) `c13`
  - Note: A second effect, compile-accepts: the issue's enum example was rejected before. The reader found that an unqualified global alias, hidden by a class of the same name at the place of use, is rejected by both releases and accepted by GCC and Clang.

**c-library**

- sem_open now applies the process umask to the mode of a semaphore it creates. (**tested**, **upstream**; [#812](https://github.com/rysana-os/ftlc/issues/812)) `c19`
  - Note: The maintainer adds that a successful call now leaves errno as it was; the difference has code for that (errno is saved and restored).

**codegen-x64**

- In assembly, an .else or .elseif branch after an .elseif whose condition is false is now assembled. (**tested**, **upstream**; [#703](https://github.com/rysana-os/ftlc/issues/703)) `c01`

**headers-and-os-names**

- SSE and AVX load and store intrinsics for float and double now work on memory that holds objects of another type. (**tested**, **upstream**; [#331](https://github.com/rysana-os/ftlc/issues/331), [#330](https://github.com/rysana-os/ftlc/issues/330)) `c17`

**linker-and-objects**

- A variable declared extern inside a function no longer counts as defined there: its definition is taken from an archive, a missing definition is an error at link time, and the address of an undefined weak variable is null. (**tested**, **upstream**; [#220](https://github.com/rysana-os/ftlc/issues/220)) `c05`
  - Note: Two entries of one hunk joined. Kind and effect of the first changed from stricter / compile-rejects: the issue's example read a zero variable in place of the one in the archive. The second effect remains: a program without any definition is now rejected, as with GCC and Clang. The maintainer states that inside an inline function the old behaviour is kept on purpose. The source also takes '#pragma weak' into account here, while docs/differences.md of this release lists '#pragma weak' as not supported; the reader's test uses the attribute only.

**optimizer**

- With optimization, a function that gets the address of a local struct twice in one call, whole and as a member, now sees its own write through the second pointer. (**tested**, **upstream**; [#333](https://github.com/rysana-os/ftlc/issues/333)) `c14`
- With optimization, a value stored to a local 8-bit or 16-bit variable is now narrowed to the variable's width unless it is known to fit, so high bits of a wider value no longer show up in later reads. (**tested**, **upstream**; [#615](https://github.com/rysana-os/ftlc/issues/615)) `c15`
  - Note: Effect changed from unknown after the issue's example, which printed a wrong value at -O1 and -O3 with the old release. The reader's own test shows no difference.
- Loops with a bound of the form start + constant are no longer fully unrolled when the additions may wrap around. (**tested**, **upstream**; [#616](https://github.com/rysana-os/ftlc/issues/616)) `c16`

**several-files**

- In a program with C and C++ files, a virtual member function defined or implied in a header is no longer compiled for the first C++ file that includes it, where a class it uses may still be incomplete. (**tested**, **upstream**; [#211](https://github.com/rysana-os/ftlc/issues/211)) `c07`
  - Note: Kind and effect changed from behaviour / unknown after the issue, whose example printed a wrong size with the old release. The reader's test, which has C++ files only, shows no difference; the issue's example needs a C file in the command.

## Internal (1)

<details><summary><b>build-and-release</b> (1)</summary>

- Internal: the version number changes. (*read*) `c20`

</details>

## Issues linked by their text alone (2)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: none.

Closed: [#215](https://github.com/rysana-os/ftlc/issues/215) (`c08`), [#613](https://github.com/rysana-os/ftlc/issues/613) (`c03`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.2 on (18):** [#169](https://github.com/rysana-os/ftlc/issues/169), [#211](https://github.com/rysana-os/ftlc/issues/211), [#220](https://github.com/rysana-os/ftlc/issues/220), [#300](https://github.com/rysana-os/ftlc/issues/300), [#301](https://github.com/rysana-os/ftlc/issues/301), [#302](https://github.com/rysana-os/ftlc/issues/302), [#330](https://github.com/rysana-os/ftlc/issues/330), [#331](https://github.com/rysana-os/ftlc/issues/331), [#333](https://github.com/rysana-os/ftlc/issues/333), [#347](https://github.com/rysana-os/ftlc/issues/347), [#368](https://github.com/rysana-os/ftlc/issues/368), [#379](https://github.com/rysana-os/ftlc/issues/379), [#615](https://github.com/rysana-os/ftlc/issues/615), [#616](https://github.com/rysana-os/ftlc/issues/616), [#681](https://github.com/rysana-os/ftlc/issues/681), [#703](https://github.com/rysana-os/ftlc/issues/703), [#743](https://github.com/rysana-os/ftlc/issues/743), [#812](https://github.com/rysana-os/ftlc/issues/812)

<details><summary>Issues connected with this release that no change above could be linked to (7)</summary>

- [#456](https://github.com/rysana-os/ftlc/issues/456): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails on 0.5.2; the last comment names 0.5.7, and the example shows no change here.
- [#525](https://github.com/rysana-os/ftlc/issues/525): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails on 0.5.2; the last comment names 0.5.7, and the example shows no change here.
- [#693](https://github.com/rysana-os/ftlc/issues/693): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails on 0.5.2; the example shows no change here.
- [#706](https://github.com/rysana-os/ftlc/issues/706): The example's result is the same as on 0.5.1; the maintainer first named 0.5.0, reopened the issue and then named 0.5.5.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#902](https://github.com/rysana-os/ftlc/issues/902): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#929](https://github.com/rysana-os/ftlc/issues/929): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.2), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.2), [difference to 0.5.1](https://github.com/rysana-os/ftlc/compare/0.5.1...0.5.2).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.2/`](../../readings/0.5.2/) (the readers' entries and tests).
