# FTLC 0.5.8

Released 2026-12-30, after 0.5.7. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 19 |
| of these, shown by a test on the released compilers | 16 |
| read from the source only | 3 |
| also stated by upstream (notes or a closing comment) | 18 |
| Issue examples that behave as expected from this release on | 0 |
| Issue examples that worked before and differ from this release on | 2 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

This release was read in two slices, and one editor joined the entries. It is mainly about loading shared libraries at run time: on Linux with the new experimental option -fdlopen, on macOS and Windows in every program; the facility is split here by what a user sees. The other changes concern static items of headers with several source files, and std::flat_map and std::flat_set. Two examples that were as expected up to 0.5.7 are rejected from 0.5.8 on, and still by 0.5.9: [#1760](https://github.com/rysana-os/ftlc/issues/1760) and [#1999](https://github.com/rysana-os/ftlc/issues/1999). The examples of [#1714](https://github.com/rysana-os/ftlc/issues/1714), [#1733](https://github.com/rysana-os/ftlc/issues/1733), [#1761](https://github.com/rysana-os/ftlc/issues/1761) and [#1910](https://github.com/rysana-os/ftlc/issues/1910) change here because older releases do not know -fdlopen; these are open reports about the new facility. Only the x64-linux compilers could be run: what is said about macOS, Windows, arm64 and WebAssembly was read in the source.

## Behaviour that changes (4)

**c++-library**

- The feature-test macros __cpp_lib_flat_map and __cpp_lib_flat_set are no longer defined; the headers <flat_map> and <flat_set> are still there. (**tested**, **upstream**; [#701](https://github.com/rysana-os/ftlc/issues/701)†) `c17`
  - Note: The reader's kind is removed; behaviour was taken because upstream states it as intended and gives the reason: the macros are not defined until the containers take container parameters. GCC and Clang define both, with libstdc++ and with libc++. Code that chooses by these macros takes its other branch. The two macros were new in 0.5.7.

**c-library**

- A program that calls a loaded library's function, or gives a library one of its own functions, with a type that FTLC cannot pass to code of other compilers, for example a struct by value, stops with a message on standard error. (**tested**, **upstream**) `c07`
  - Note: The reader's kind is new; behaviour was taken because GCC and Clang run both tests to the end and docs/shared-libraries.md states the limit as intended: a struct or union by value, __int128, long double (except on macOS) or a reference result ends the program with a message. Up to 0.5.7 the libraries could not be loaded at all. On 0.5.9 the tests give the same result. Run on x64-linux only.
- In a program built without -fdlopen on Linux, the text from dlerror after a failed dlopen, dlsym or dlclose is now "FTLC loads shared libraries only in a program built with -fdlopen" instead of "FTLC does not support dynamic loading". (**tested**, **upstream**; [#1061](https://github.com/rysana-os/ftlc/issues/1061), [#1205](https://github.com/rysana-os/ftlc/issues/1205)) `c09`
  - Note: The functions still fail without the option, which docs/shared-libraries.md states as intended; GCC and Clang load the library.

**diagnostics**

- The error messages for -shared and for a .so or .dylib input now say that FTLC does not build or link shared libraries, and for such an input name dlopen (on Linux with -fdlopen) as the way to open one at run time. (**tested**, **upstream**; [#669](https://github.com/rysana-os/ftlc/issues/669)†) `c11`
  - Note: Both releases reject these inputs.

## New (8)

**c-library**

- The new built-in function __builtin_ftl_callback converts a function pointer into one that a loaded library can call, for pointers that are not passed directly as arguments, such as one stored in a struct; on Linux, a library's call through an unconverted pointer ends the program with a message that names the built-in. (**tested**, **upstream**; [#1592](https://github.com/rysana-os/ftlc/issues/1592)†) `c04`
  - Note: The readers gave the areas other and c-library and the effects compile-accepts and missing-name; missing-name was taken because the new thing is a name. The built-in is FTLC's own and also works without -fdlopen. The message was run on x64-linux; its code is for Linux only.
- In a program built with -fdlopen on Linux, threads are created by the system's glibc, so loaded libraries can be used from the program's threads, and a library can call the program from threads that the library created. (**tested**, **upstream**) `c05`
  - Note: Before, the libraries could not be loaded at all. The arm64 part was read only.
- In a program built with -fdlopen on Linux, exit and fork go through the system's glibc, so exit handlers that a loaded library registered run at the end of the program and of a forked child, along with the program's own. (**tested**, **upstream**; [#1761](https://github.com/rysana-os/ftlc/issues/1761)) `c06`
  - Note: The test shows the exit handlers; that glibc's fork is used was read from the source.
- On macOS and Windows, dlopen, dlsym, dlclose, dlerror and dladdr now use the system's functions and work in every program without an option, and functions of the program can be passed to a loaded library as callbacks. (**tested**, **upstream**; [#1205](https://github.com/rysana-os/ftlc/issues/1205), [#1165](https://github.com/rysana-os/ftlc/issues/1165) (probable), [#496](https://github.com/rysana-os/ftlc/issues/496) (probable), [#1889](https://github.com/rysana-os/ftlc/issues/1889)†) `c08`
  - Note: Read in the source only; neither system could be run here. The option -fdlopen is accepted on both and not needed; targets that cannot load libraries reject it. The effect of the first entry was unknown; the other two give wrong-code, because the functions always failed before. docs/targets/wasm.md states that dlopen returns null on WebAssembly.

**driver-and-options**

- On Linux, the new experimental option -fdlopen builds a program that starts through glibc's loader and in which dlopen, dlsym, dlclose, dlerror and dladdr work on shared libraries, and the functions found this way can be called. (**tested**, **upstream**; [#1061](https://github.com/rysana-os/ftlc/issues/1061), [#1714](https://github.com/rysana-os/ftlc/issues/1714), [#1733](https://github.com/rysana-os/ftlc/issues/1733), [#1910](https://github.com/rysana-os/ftlc/issues/1910)) `c01`
  - Note: The option also takes effect when it was given for an object file that is linked; -fno-dlopen at the link turns it off. The second visible effect is that dlopen in such a program succeeds where it always failed before (effect wrong-code in the second reader's entry). The program is a dynamic executable at a fixed address and needs glibc at run time. Calls can pass up to 15 integer or pointer arguments and 8 floating-point ones. Upstream marks the facility as experimental and lists its limits in docs/shared-libraries.md. Upstream also states that programs that do not load libraries are unchanged; see the change about narrow results for one that does not need the option. The arm64 part was read only.
- In a program built with -fdlopen on Linux, a function of the program can be passed as an argument to a loaded library's function and called back by it, for example a comparison function given to glibc's qsort. (**tested**, **upstream**) `c02`
  - Note: Arguments whose type is a function pointer are converted at the call, and so is a function pointer that a callback returns; for other pointers there is __builtin_ftl_callback. By the source, an exception that leaves a callback ends the program; docs/shared-libraries.md says the same. The arm64 part was read only.
- In a program built with -fdlopen on Linux, variadic functions of a loaded library, such as snprintf, can be called through a pointer of variadic type. (**tested**, **upstream**) `c03`
  - Note: Every argument and the result have to be scalars of up to 8 bytes. The same code serves macOS and Windows, where it was read only; docs/shared-libraries.md gives a limit of 7 arguments after the fixed ones for macOS.
- The driver now notes that -static and -pie have no effect together with -fdlopen, also when -fdlopen comes from an input object file. (**tested**, **upstream**) `c10`

## Fixes (5)

**c++-library**

- Class template argument deduction now works for std::flat_map, flat_multimap, flat_set and flat_multiset from an iterator pair, a range with std::from_range, and an initializer list such as flat_set{3, 1, 2}. (**tested**, **upstream**) `c16`
  - Note: One of the three tests, flat_set from an iterator pair, is rejected inside the header by GCC and Clang with libstdc++ 16; Clang with libc++ accepts it and agrees with 0.5.8, as all references do for the other two.

**c/front-end**

- A call through a pointer to machine code that is not part of the program, for example code written into mmap memory, now uses only the low bits of a char, short or other narrow integer result. (**tested**, **upstream**) `c12`
  - Note: No -fdlopen is needed, so this also reaches programs that load no libraries, which upstream describes as unchanged. Upstream's bullet also names float arguments, for which no reader has an entry of their own in this release; the change for them is recorded at 0.5.7 ([#1035](https://github.com/rysana-os/ftlc/issues/1035)). Tested on x64-linux only.

**several-files**

- With several source files, a static variable template in a header is now a separate variable in each source file that includes the header. (**tested**, **upstream**; [#1759](https://github.com/rysana-os/ftlc/issues/1759), [#1760](https://github.com/rysana-os/ftlc/issues/1760)) `c13`
  - Note: [#1760](https://github.com/rysana-os/ftlc/issues/1760): the example was accepted and gave the expected result up to 0.5.7, and is rejected by 0.5.8 and 0.5.9; GCC and Clang accept it. The issue is open. The reader's test, whose template has a plain type, gives the result of GCC and Clang.
- With several source files, a local class, union, enumeration or lambda inside a static function of a header is now a distinct type in each source file, and so are the template instances made with it. (**tested**, **upstream**; [#1999](https://github.com/rysana-os/ftlc/issues/1999)) `c14`
  - Note: [#1999](https://github.com/rysana-os/ftlc/issues/1999): the example was accepted and gave the expected result up to 0.5.7, and is rejected by 0.5.8 and 0.5.9; GCC and Clang accept it. It concerns another function of such a header, one that is declared inline and defined without repeating inline. The issue is open.
- With several source files, naming a function template as a value, for example taking its address, no longer considers overloads of that template that only another source file declares. (*read*, **upstream**) `c15`
  - Note: Upstream states that the address of a static function template now belongs to each file; the reader read the code as leaving out templates that the current file does not see. The reader's three attempts showed no difference between the two releases; the last one is rejected by 0.5.7, 0.5.8 and 0.5.9 (use of undeclared identifier 'pack') and accepted by GCC and Clang.

## Internal (2)

<details><summary><b>build-and-release</b> (2)</summary>

- The release workflow now uses the version's own notes file as the text of the GitHub release instead of a fixed text with links. (*read*, **upstream**) `c18`
  - Note: Upstream's notes are in one file per release under docs/changes/ from this release on, in place of docs/changes.md.
- Internal: the version number is 0.5.8. (*read*) `c19`

</details>

## Issues linked by their text alone (4)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#669](https://github.com/rysana-os/ftlc/issues/669) (`c11`), [#701](https://github.com/rysana-os/ftlc/issues/701) (`c17`), [#1592](https://github.com/rysana-os/ftlc/issues/1592) (`c04`), [#1889](https://github.com/rysana-os/ftlc/issues/1889) (`c08`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

No issue example behaves as expected from this release on.

**Worked before and differ from 0.5.8 on (2), each read by hand:**

- [#1760](https://github.com/rysana-os/ftlc/issues/1760). Still differs on 0.5.9. Both file orders build and exit with 0 up to 0.5.7; on 0.5.8 and 0.5.9 both are rejected with the reported "use of undeclared identifier 'cell_width'", each time in the second file (reported for arm64 macOS, the same on x64-linux). The macro variant and the comparison of addresses, which the report also describes, were not run. Change: `c13`.
- [#1999](https://github.com/rysana-os/ftlc/issues/1999). Still differs on 0.5.9. The first example builds and exits with the expected 5 up to 0.5.7; on 0.5.8 and 0.5.9 it is rejected with the reported "multiple definition of 'f(int)'", which matches the report. The second form in the report, with everything in one header and a weak function, was not run. Change: `c14`.

<details><summary>Issues connected with this release that no change above could be linked to (2)</summary>

- [#295](https://github.com/rysana-os/ftlc/issues/295): An open report about memory use. Its result is marked as changing here only because the program prints a measured memory figure (208 MB, then 207 MB); no entry concerns it.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.8), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.8), [difference to 0.5.7](https://github.com/rysana-os/ftlc/compare/0.5.7...0.5.8).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.8/`](../../readings/0.5.8/) (the readers' entries and tests).
