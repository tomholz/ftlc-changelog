# FTLC 0.5.0

Released 2026-12-28, after 0.4.28. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 405 |
| of these, shown by a test on the released compilers | 181 |
| read from the source only | 224 |
| also stated by upstream (notes or a closing comment) | 45 |
| Issue examples that behave as expected from this release on | 14 |
| Issue examples that worked before and differ from this release on | 9 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

This is the largest release of the record: about 30,000 changed lines, read in 52 slices; six editors joined the 687 entries, each for a group of areas, and a seventh settled the 42 places where two parts described the same thing. Half of the changes are speed changes (201 of 405), most of them in the optimizer and in the arm64 code generator. No speed change was timed for this record, and changes for arm64, macOS, Windows and WebAssembly were read in the source only, because only the x64-linux compilers could be run. The plugins are not in the released binaries, so their changes are read only as well. Upstream's notes have four specific bullets, all linked. Nine issue examples that worked up to 0.4.28 differ from 0.5.0 on by the table's rule. Three are connected with a change and are as expected again later: [#880](https://github.com/rysana-os/ftlc/issues/880) from 0.5.1 on (e054), [#1032](https://github.com/rysana-os/ftlc/issues/1032) and [#1201](https://github.com/rysana-os/ftlc/issues/1201) from 0.5.7 on (a073, d001). Five are connected with a change and still differ on 0.5.9: [#1671](https://github.com/rysana-os/ftlc/issues/1671) (d001), [#1699](https://github.com/rysana-os/ftlc/issues/1699) (e049), [#1793](https://github.com/rysana-os/ftlc/issues/1793) (a073), [#1937](https://github.com/rysana-os/ftlc/issues/1937) (d057) and [#1998](https://github.com/rysana-os/ftlc/issues/1998) (a078). [#1389](https://github.com/rysana-os/ftlc/issues/1389) still differs on 0.5.9, and no change could be connected with it. Two more examples change at this release without being counted by that rule; both are listed at the end: [#203](https://github.com/rysana-os/ftlc/issues/203), whose example stops with an internal error from 0.5.0 to 0.5.4, and [#1184](https://github.com/rysana-os/ftlc/issues/1184), whose example was rejected before and ends the compiler with a signal from 0.5.0 on. For 14 issues the maintainer's comment names 0.5.0 but no entry of this release could be connected; for five of them the change that fits is in 0.4.26 or 0.4.27, and for five the maintainer later wrote that the report still holds. 26 issues are linked by their text alone (marked †). docs/differences.md of this release also describes that a merge between unordered containers with different hash functions moves the elements to new nodes for integer, enum or pointer keys; the separate path for such a merge was in the source of 0.4.28 already. docs/plugins.md also documents parts of the plugin interface that were in the source of 0.4.28 already.

## Programs that compiled before and are now rejected or warned about (17)

**c++-library**

- Inserting a copy of a key that cannot be copied into an associative or unordered container, or moving a key that cannot be moved into an unordered one, is now a compile error with a message that says so; before, the program compiled and stopped at the insertion. (**tested**) `b054`
  - Note: GCC and Clang, with libstdc++ and with libc++, also reject both test programs. In the source, the check for a moved key is only in the unordered containers. [#1192](https://github.com/rysana-os/ftlc/issues/1192), a later report, is about the ordered containers accepting such a key; its example behaves the same with 0.4.28, 0.5.0 and 0.5.7, so it is not linked.

**c++/constant-evaluation**

- A reinterpret_cast to a pointer to another type inside a constexpr or consteval function is now rejected during constant evaluation, with the message 'a reinterpret_cast is not a constant expression'. (**tested**) `e001`
  - Note: Four readers saw the declaration, the marking of the cast and the check in the evaluator. GCC and Clang also reject the tests.
- Negating the lowest value of signed __int128 in a constant expression is now rejected as a signed overflow. (**tested**) `e002`
  - Note: GCC and Clang also reject it.
- A shift of an __int128 by a negative count or by 128 or more is now rejected in a constant expression; the message names the shift count. (**tested**) `e003`
  - Note: GCC and Clang also reject the tests.
- Writing through a const_cast to a const local scalar, or to a const local array of scalars, is now rejected during constant evaluation; for a scalar x the message is "write to 'x', a constant". (**tested**) `e004`
  - Note: GCC and Clang also reject the tests.
- A constexpr variable whose initializer calls a pure virtual function, for example from a base class constructor, is now rejected with the message 'call to pure virtual function'. (**tested**) `e005`
  - Note: With 0.4.28 the test compiled and the program ended abnormally at run time. GCC and Clang also reject it.
- A constexpr variable whose initializer calls through a null function pointer is now rejected with the message 'call through a null function pointer'. (**tested**) `e006`
  - Note: GCC and Clang also reject it. A call through a null function pointer at run time is a different matter and is not part of this change.

**c++/overload-and-lookup**

- When 'a < b' is rewritten to '(a <=> b) < 0' and operator<=> returns a class type, the comparison with 0 no longer uses operator<=> again, so the expression is rejected unless the result has a relational operator of its own. (**tested**) `e050`
  - Note: The same change removes an internal compiler error (signal 11) of 0.4.28 when operator<=> returns the same class type again. The result of a concept that tests such an expression changes from true to false. GCC and Clang agree with 0.5.0 in all three tests.
- A call of a function template that would bind an rvalue to a non-const reference parameter whose type does not depend on the template parameters, such as f(1, 2) for template <class T> int f(T, int&), is now rejected, also for static member templates. (**tested**) `e051`
  - Note: GCC and Clang also reject these calls. Both entries also describe that a temporary holding a class prvalue now counts as an rvalue here; the tests for that part show no difference between the releases.

**c++/parse**

- A digit separator that no digit follows, as in 100'u, is now rejected in an integer literal; before, it was ignored. (**tested**) `d048`
  - Note: GCC and Clang reject the test too, with messages about the digit separator; 0.5.0 reports a missing numeric literal operator.
- A structured binding with more than one initializer, such as auto [x, y](p, q), is now rejected; before, the first one was used. (**tested**) `d051`
  - Note: GCC and Clang reject the test too. The same check also covers the empty initializer. Related: 0.5.0-d050.

**codegen-a64**

- On arm64 Linux, a program whose thread-local data does not fit 32-bit offsets now gets the error 'thread-local data too large for 32-bit addressing'; before, the offset was cut to 32 bits without a message. (*read*) `c019`
  - Note: Read in the source only: arm64 code cannot be run for this record.

**driver-and-options**

- `-Wl,-shared`, `-Wl,--shared` and `-Wl,-Bshareable`, and on Linux `-Xlinker -shared`, are now an error that says FTLC does not support shared libraries; before, they were ignored and an ordinary executable was written. (**tested**) `f005`
  - Note: GCC and Clang support the option; in the tests their links fail for reasons of the test itself (no -fPIC, start files of an executable). 0.5.7 gives the same error as 0.5.0. The -Xlinker form is a result of the change that treats -Xlinker like -Wl,.

**linker-and-objects**

- With -pie on Linux, an asm block that uses the absolute address of a variable, string or label is rejected with a message that suggests a rip-relative form or -no-pie. (*read*, **upstream**) `c002`
  - Note: Read in the source; the reader's tests did not reach the message, because both releases reject the forms tried for other reasons. GCC and Clang fail at the link for those forms with -pie. Upstream's docs/differences.md states the error as intended for x86-64.

**preprocessor**

- An #else, #elif, #elifdef or #elifndef that follows the #else of the same conditional is now rejected, also inside a group that is being skipped. (**tested**) `d027`
  - Note: GCC and Clang reject the tests too. The check is made only in the preprocessor's strict mode (read, not tested).
- In the definition of a function-like macro, a # that is not followed by a parameter is now an error ("'#' is not followed by a macro parameter"). (**tested**) `d028`
  - Note: GCC and Clang reject the test too. By the source, the check is left out when __ASSEMBLER__ is defined.
- A regular source file larger than 2 GiB is now refused from its size, before it is read. (*read*) `d029`
  - Note: Read from the source, not run. What 0.4.28 did with such a file after reading it was not determined.

## Behaviour that changes (18)

**c++-library**

- std::hypot with three arguments no longer scales ordinary values, which changes the last digit of some results. (**tested**) `b045`
  - Note: In the test, 11 triples of integers with an integer result, the old release is inexact for one triple in double and one in float and the new release for none. libc++ agrees with the new release, libstdc++ with the old one. 0.5.7 is as 0.5.0. That it is faster was read from the code, not measured.
- Division of double complex numbers, in C and with std::complex, now gives the exact quotient in all tested cases where it can be represented; std::complex<float> division gives the exact quotient in a few more cases. (**tested**) `b046`
  - Note: For double, libstdc++, libc++ and C programs built with GCC and Clang give inexact quotients in the tests, as the old release did (7792 of 24336 in the C++ test, now 0); for float the old release had 16 and the new one none, as the references. 0.5.7 is as 0.5.0. Kind of 0.5.0-s47-e02 (fix) replaced by behaviour, because the references agree with the old results for double. [#564](https://github.com/rysana-os/ftlc/issues/564) is about the speed of the same function for very large operands; in the source these still take the scaled path, so it is not linked.
- The unordered containers place elements in other buckets than before, because the constant by which hash values are multiplied has changed. (**tested**) `b065`
  - Note: Visible through bucket(), bucket_size() and local iterators, whose results the standard leaves open. The order of iteration is unchanged in the test. libstdc++ and libc++ use other schemes and differ from both releases; 0.5.7 is as 0.5.0.
- An unordered container with an enumeration or pointer key now stores the hash value when the hash function of the key may throw, so rehash() does not call a user-written std::hash again. (**tested**) `b066`
  - Note: The number of hash calls is now the same as with libstdc++ and libc++.

**c++/templates**

- In a template's pattern, an alias template that contains decltype and is given dependent arguments now stays dependent, also when its type looks fixed. (*read*) `e031`
  - Note: Read from the source; the reader's attempts showed no difference and the affected case was not found.

**c-library**

- log1p now computes its result directly instead of through log and expm1, and more of its results are correctly rounded, so the last bit of many results changes. (**tested**; [#351](https://github.com/rysana-os/ftlc/issues/351)† (probable)) `b083`
  - Note: In a test of 20,000 arguments, 4,666 results were not correctly rounded before, none now, and 1,765 with glibc; the new results therefore differ from glibc in some last bits. 0.5.7 is as 0.5.0. The speed was not measured.
- sinf and cosf use a new reduction and new polynomials, and far more of their results are correctly rounded, so the last bit of some results changes. (**tested**) `b084`
  - Note: Of 2,000,000 arguments, about 26,000 results per function differed from the rounded double result before, as with glibc, and about 600 now. The new results therefore differ from glibc in some last bits. 0.5.7 is as 0.5.0. The code also looks meant to be faster; that was not measured.
- acosh and log10 return another last bit for some arguments; asinh, acosh, atanh and log10 now use one table-based logarithm. (**tested**; [#428](https://github.com/rysana-os/ftlc/issues/428)† (probable), [#431](https://github.com/rysana-os/ftlc/issues/431)† (probable)) `b085`
  - Note: The test compares hashes of 200,000 results per function: acosh now agrees with glibc, log10 differs from glibc with both releases, and asinh and atanh are unchanged. In another test of 20,000 arguments all results of log10 and acosh are correctly rounded with both releases. 0.5.7 is as 0.5.0. The speed was not measured.
- log1pf returns another result for some arguments in the rounding modes upward, downward and toward zero. (**tested**) `b088`
  - Note: The test compares hashes: the new one for upward equals glibc's, those for downward and toward zero differ from glibc's with both releases. 0.5.7 is as 0.5.0. Which results are the correctly rounded ones was not examined. It goes with the new float calculation. Related: 0.5.0-b087.

**codegen-a64**

- On targets other than x64, an asm goto statement with a template known to FTLC no longer goes to the x64 assembly path. (*read*) `c009`
  - Note: Read in the source; what a program sees could not be run. The entry also names wasm as a target.
- On arm64 Linux, optimized functions no longer set up a frame pointer (x29) unless they need one or -g or -fno-omit-frame-pointer is given; the link register, and on Linux the frame pointer, can hold ordinary values, and stack frames are smaller. (*read*, **upstream**) `c017`
  - Note: Read in the source only: arm64 code cannot be run for this record. Two entries have the kind speed; behaviour is used because upstream's docs/targets/a64-linux.md states the change as intended and names -O0 as a further case that keeps the chain. Tools that walk the stack by frame pointers see fewer frames; in 0.4.28 the arm64 code generator did not read -fno-omit-frame-pointer. The use of the link register applies to macOS too.

**codegen-x64**

- On x64, __builtin_prefetch for writing, and _m_prefetchw, now give the prefetchw instruction only where the target has it (-mprfchw, a matching -march or a target attribute), and otherwise the read prefetch of the requested locality. (*read*) `c042`
  - Note: Only the generated assembly differs; the new release gives the same instructions as GCC and Clang in the readers' tests. The effect was unknown in one entry and speed in the other.
- On x64 Linux, after x87 operations and conversions to long double, the six bytes of the 16-byte object that hold no part of the value are now zero; before, they kept what was in memory. (**tested**) `c043`
  - Note: The new release differs from GCC and Clang, which leave the bytes unchanged in the reader's test; C leaves their value unspecified. 0.5.7 behaves as 0.5.0. Upstream's notes do not mention the change.

**diagnostics**

- After an earlier error, a `static_assert` whose condition contains a failed substitution is no longer evaluated. (*read*) `f026`
  - Note: Read from the source; the reader's test gives the same messages with both releases.

**driver-and-options**

- The warning for `-fPIC`, `-fpic`, `-fPIE` and `-fpie` now follows the last of these options and is not given together with `-pie`; on Linux it says that the option only defines its macros and that `-pie` makes a position-independent executable. (**tested**, **upstream**) `f003`
  - Note: GCC and Clang give no such warning; 0.5.7 gives the same one as 0.5.0. Upstream's docs/differences.md states that these options alone only define the macros. By the code, the warning is no longer given for macOS. The area of 0.5.0-s12-e04 was diagnostics.

**optimizer**

- In optimized C++ code, a test whether the address of a reference parameter is null is now decided at compile time as never null, also when the address reaches the test through an inlined function's pointer parameter. (**tested**) `a012`
  - Note: Only a program with undefined behaviour (a null pointer bound to a reference) gives another result; GCC and Clang agree with the new one. With -fno-delete-null-pointer-checks the test is kept.
- Calls in the arms of an `if`/`else if` chain that compares one variable with constants are now treated as in the cases of a switch: small inline and in-class functions are inlined there, and function templates of more than minimal size are left as calls. (*read*) `a056`
  - Note: One change of the code with opposite results for the two kinds of function; the kind of the first entry was speed. In the test for templates GCC and Clang inline the calls, as 0.4.28 did. The tests of 0.5.0-s31-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0.

**plugins**

- When the support text of a compiler plugin contains a preprocessor directive, the compiler now stops with a message that names the plugin and points to `support_headers`. (*read*) `f039`
  - Note: Read only. This concerns authors of plugins.

## New (23)

**c++-library**

- The C++17 Bessel functions std::cyl_bessel_i, cyl_bessel_j, cyl_bessel_k, cyl_neumann, sph_bessel and sph_neumann, with their f and l forms, are now available in <cmath>; before, using one was a compile error. (**tested**, **upstream**) `b001`
  - Note: For a negative argument the new release returns NaN where libstdc++ throws std::domain_error, and for cyl_bessel_i(0, infinity) it returns infinity where libstdc++ throws; the other values printed by the tests agree. The libc++ used does not have these functions, so it gives no reference. 0.5.7 behaves as 0.5.0. docs/differences.md now lists the functions as provided and says that __cpp_lib_math_special_functions stays undefined.
- The unordered containers now have the constructors (first, last, allocator), (initializer list, allocator), (from_range, range, allocator) and (from_range, range, n, hash, equal, allocator). (**tested**) `b055`
  - Note: libstdc++ accepts the tests; the libc++ used rejects them, as the old release did.

**c-library**

- On arm64 Linux, the runtime library now has the function __clear_cache, which cleans the data cache and invalidates the instruction cache for an address range. (*read*) `b003`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s03-e05 names both arm64 targets; the other entries say Linux only. The builtin __builtin___clear_cache is still reported as not supported on arm64 at this release. The readers gave the areas c-library and codegen-a64. Related: 0.5.0-c007, whose entry 0.5.0-s51-e07 also covers the function.

**codegen-a64**

- Programs built for arm64 Linux that use atomic operations now also run on ARMv8.0 processors: they check at start for the LSE atomic instructions and otherwise use load/store-exclusive loops; -march=armv8.1-a or later, or +lse, leaves the check out. (*read*, **upstream**) `c004`
  - Note: Read in the source only: arm64 code cannot be run for this record. The readers' kinds (new, fix, behaviour) and effects (wrong-code, unknown) differed; new is used because upstream presents it as support for more processors, and 0.4.28 stated ARMv8.1 as its requirement. On macOS LSE is always used. Before, -march= and -mcpu= were accepted on arm64 without effect. That earlier programs stop with an illegal instruction on such a processor is stated in upstream's earlier docs and was not observed here. Upstream's bullet also covers the ftlc program itself. Related: 0.5.0-f023.
- On arm64, inline assembly now accepts wfe, wfi, sev, sevl, csdb, dmb and dsb with every named domain, mrs reads of ten system registers (among them cntvct_el0, tpidr_el0, ctr_el0 and fpcr), and msr writes of fpcr and fpsr. (*read*, **upstream**; [#72](https://github.com/rysana-os/ftlc/issues/72)†) `c007`
  - Note: Read in the source only: arm64 code cannot be run for this record. Upstream's bullet names arm64 Linux; by the source the instructions are accepted for arm64 macOS as well. The registers are cntvct_el0, cntvctss_el0, cntpct_el0, cntfrq_el0, tpidr_el0, ctr_el0, dczid_el0, midr_el1, fpcr and fpsr. 0.5.0-s51-e07 also covers __clear_cache. Related: 0.5.0-b003.
- On arm64, functions can now take and return 128-bit vector values, also inside a 16-byte struct, in vector registers; before, the code generator stopped with "vector arguments and results are not supported on arm64". (*read*) `c010`
  - Note: Read in the source only: arm64 code cannot be run for this record. The readers' values differed: two entries read this as newly accepted programs, three as faster code. The message is in the source of 0.4.28 and not in that of 0.5.0; whether a source program could reach it in 0.4.28 was not established (0.5.0-s07-e03).

**diagnostics**

- A compilation that would need more than 4,294,967,295 tokens now ends with an error that names this limit. (*read*) `f024`
  - Note: Not tested: such an input is too large. The readers' kinds differed (new and behaviour). 0.5.0-s28-e12 also records that inserted token sequences now end with two end markers instead of one, for which no visible effect was found.

**driver-and-options**

- With `-pie`, the assembly written by `-S` shows jump tables as label differences such as `.quad .L2-.L1`, together with their labels. (**tested**, **upstream**) `f002`
  - Note: GCC writes such tables in the same form; Clang writes them with labels of another form, which the test's command does not count. Related: 0.5.0-c001.
- `-fno-profile-generate` and `-fno-profile-use` are now accepted and cancel an earlier `-fprofile-generate` or `-fprofile-use`. (**tested**) `f010`
- `-fprofile-generate=` and `-fprofile-use=` now accept an existing directory; the profile is then the file `<output name>.ftlprof` in it. (**tested**) `f011`
  - Note: GCC and Clang also take a directory.
- A program built with `-fprofile-generate` now prints `ftlc: cannot write the profile <path>: <reason>` on standard error when it cannot open its profile file. (**tested**) `f014`
  - Note: The program's exit code stays the same. GCC and Clang write profiles in another way and are no reference.
- On Linux, the new environment variable `FTLC_UNIT_JOBS=<n>` lets `-c` and `-fsyntax-only` with several source files compile up to n of them at the same time; messages still come out in the order of the sources, and the default stays one after the other. (**tested**, **upstream**) `f018`
  - Note: The tests count compiler processes and compare the order in which objects are finished; no time was measured. The variable has no effect with -o together with -c, dependency output, --fix, plugin output or sources with the same object name. 0.5.0-s51-e12 holds the part that sets each process's share of the threads, and some reformatted tables without a visible effect.
- `ftlc help` now lists `-pie`, the linker options `-pie` and `-no-pie`, and the environment variable `FTLC_UNIT_JOBS`. (**tested**, **upstream**) `f019`
  - Note: GCC and Clang have no such command.
- The file written by `--facts` names four further ways in which a loop was vectorized: "byte permutation", "bit masks", "float groups" and "bitmap expansion". (**tested**) `f021`
  - Note: Related, for the loops themselves: 0.5.0-a077, 0.5.0-a078, 0.5.0-a079. GCC and Clang do not have the option.
- The file written by `--facts` has the further name "mixed-width lanes" for how a loop was vectorized, and new reasons why that pass left a loop alone. (**tested**) `f022`
  - Note: The area was diagnostics; it is set to the one of the other entry about --facts. GCC and Clang do not have the option. Related: 0.5.0-a065.

**headers-and-os-names**

- On arm64 Linux, the macros HWCAP_* and HWCAP2_* (HWCAP_ASIMD, HWCAP_CRC32, HWCAP_ATOMICS, HWCAP2_BTI and others) are now available. (*read*) `b002`
  - Note: Read from the code; arm64 programs could not be run.

**linker-and-objects**

- On Linux (x86-64 and arm64), -pie, also written -static-pie or -Wl,-pie, now produces a static position-independent executable that is loaded at a random address, and a later -no-pie turns this off again; before, -pie gave a warning that it has no effect and the program was linked at a fixed address. (**tested**, **upstream**; [#224](https://github.com/rysana-os/ftlc/issues/224)† (probable)) `c001`
  - Note: The readers' effect values differed (output-format, and wrong-code in 0.5.0-s46-e02); output-format is used, and the area is linker-and-objects, although some entries have a code generation area or driver-and-options. Tested on x64 Linux, where the new release agrees with GCC and Clang when -fPIE -pie is given; the arm64 part was read in the source only. With -Wl,-pie or -Xlinker -pie and no -pie, GCC and Clang stop at the link in the reader's test, while 0.5.0 links a position-independent program; upstream's docs name -Wl,-pie as a form of the option, and 0.5.7 behaves the same. By the source, a -pie program whose data needs more than page alignment can stop at its start with a message that it needs Linux 6.10 or newer; no test reached this. The default stays an executable at a fixed address. Upstream's docs/differences.md adds that -fhardened gives no stack canaries together with -pie. Related: 0.5.0-f002.

**optimizer**

- `-fprofile-use` now keeps using a profile after a part of the program changed: unchanged functions use it as recorded, changed ones approximately or not at all, and the warning gives their numbers; before, the whole profile was ignored. Separate warnings name a damaged file, a profile in an older compiler's format and a profile of another program. (**tested**; [#1568](https://github.com/rysana-os/ftlc/issues/1568)†) `a015`
  - Note: The tests show the messages, not the speed of the program. The new and changed warnings are the second visible effect (diagnostic). The line printed with FTLC_PGO_DEBUG=1 now has counts of functions. That a profile outlives a change of compiler release was read, not tested. GCC stops with an error (coverage-mismatch) for the changed function of one test; the profile formats of GCC and Clang differ, so they are no reference for the messages. With 0.5.7 the messages of the tests are the same except for the number of functions (29 instead of 28).
- Profiles now also cover functions of the C and C++ library that are compiled into the program (such as qsort or std::map::operator[]), so that -fprofile-use can optimize them for the recorded run. (**tested**) `a019`
  - Note: The test shows the functions' names in the profile file; the effect on speed was not measured. The tests of 0.5.0-s36-e06 that differ from GCC give the same output with 0.5.7 as with 0.5.0.

**plugins**

- A new plugin `layout` checks how a struct lies in memory: `[[layout::tight]]` rejects padding, `[[layout::fits(N)]]` a size above N bytes and `[[layout::alone]]` a field that shares its cache line; the structs with these attributes or `[[layout::show]]` are drawn in the file layout.svg. (*read*, **upstream**) `f035`
  - Note: Read only. For `tight`, notes say where the padding is and which order of the fields takes less space.
- A new plugin `si` adds quantity literals with units, such as si`9.81 m/s^2`, whose types carry the unit, so that adding or comparing quantities of different dimensions is a compile error; mistakes in a literal are reported at their place, and messages name the quantities. (*read*, **upstream**) `f036`
  - Note: Read only. The readers' tests show only that both released compilers have no such literals.
- A new plugin `soa` adds the attribute `[[soa::layout]]` for a struct and the container `soa::Vector<T>`, which stores each field of the struct in an array of its own. (*read*, **upstream**) `f037`
  - Note: Read only. The reader's test shows only that both released compilers have no such container.
- `plugins/build.sh` now builds eight plugins by default instead of five: si, soa and layout are added to json, csv, toml, sql and re. (*read*, **upstream**) `f038`
  - Note: Read only. The list applies when plugins/ftlc_plugins.inc is missing.

## Fixes (126)

<details><summary><b>c++-library</b> (31)</summary>

- The arguments of std::string members with a position (substr, erase, insert, replace, compare, copy, append, assign) and of the constructor from string, position and length are now all evaluated before the position is checked, and in one consistent order. (**tested**) `b004`
  - Note: That all arguments are evaluated before std::out_of_range is thrown agrees with libstdc++ and libc++. The order itself is left open by C++: on x64 the members go from right to left, as GCC does, and the constructor from left to right, as Clang does, so a program that uses both matches neither compiler completely (test e07 of slice 20; 0.5.7 is unchanged there). Kind of 0.5.0-s20-e07 (behaviour) replaced by that of the other two entries.
- std::basic_string_view<char> now means std::string_view also where the program has a type or alias of its own named string_view. (**tested**; [#258](https://github.com/rysana-os/ftlc/issues/258)) `b005`
  - Note: The maintainer's closing comment says that the issue no longer reproduces as of 0.5.5; its example already compiles with 0.5.0. According to a comment in the issue, the same cause could also change the result of a program without a message.
- After a using-declaration for a std::ranges algorithm, such as using std::ranges::max, a call with a braced list such as max({3, 9, 4}) is now accepted. (**tested**) `b006`
- Building a std::vector from an initializer list, or assigning a std::initializer_list object to one, now copies the elements from const objects, so T(const T&) is chosen over T(T&). (**tested**) `b007`
  - Note: Insertion and growth of a vector changed in the same way. Related: 0.5.0-b008.
- When std::vector copies elements for an insertion or while growing, it now copies them from const objects, so a constructor that takes a non-const lvalue, such as a forwarding constructor template, is no longer chosen instead of the copy constructor. (**tested**) `b008`
  - Note: Concerns element types that are not trivially relocatable. Related: 0.5.0-b007.
- A std::vector of a type that can be neither copied nor moved can now be constructed from a pair of iterators when its elements can be constructed from the values. (**tested**, **upstream**; [#254](https://github.com/rysana-os/ftlc/issues/254)) `b009`
  - Note: Related: 0.5.0-b010.
- A program's explicit specialization of std::swap for its own class is now used by std::swap, by an unqualified swap after using std::swap, by the swap of std::pair and for arrays of the class. (**tested**) `b015`
  - Note: std::iter_swap and std::reverse still do not call the specialization with the new release; libstdc++ and libc++ do. 0.5.7 behaves as 0.5.0 there.
- std::min and std::max now return a reference to the original object when an argument is a const variable with a known constant value and the call is under & or in the return statement of a function that returns a reference. (**tested**) `b016`
  - Note: Related: 0.5.0-d065 (functions that return auto& or auto&&). The reader notes, from an earlier form of the test, that passing std::max(a, b) of const local variables directly to a const int& parameter still gave the address of another object, unlike GCC and Clang.
- std::visit on a variant that lost its value because the constructor of a trivially copyable type larger than 256 bytes threw now throws std::bad_variant_access; before, the visitor was called. (**tested**) `b017`
- A callable stored in a std::function is now called on the stored object itself, so this in its call operator equals the address returned by target(); before, each call ran on a temporary copy. (**tested**) `b021`
  - Note: Related: 0.5.0-b022.
- A call through a std::function now reads the function to call after the arguments are evaluated, so f((f = g, 1)) calls the new target. (**tested**) `b022`
  - Note: The flag that selects this behaviour is set in the code of a related change: 0.5.0-b021.
- Assigning a comma expression that ends in a function name to a std::function, as in f = (++n, twice), is now accepted. (**tested**) `b023`
- When a null pointer value is assigned to a std::function or used to construct one, the side effects of the expression that gives it now take place. (**tested**) `b024`
- std::atomic<T> operations such as load and exchange now compile for a class T of 1, 2, 4 or 8 bytes that has no default constructor. (**tested**) `b025`
- std::to_chars of a long double that is a power of two now gives the shortest text that reads back equal; for some powers it was one digit longer before. (**tested**) `b039`
  - Note: The reader's run over the exponents -16440 to 16383 found 796 powers of two with another text, now the same as with libstdc++; the GCC result stored with the short test is a compile error of the test itself (a missing include). libc++ prints fewer digits, which do not read back equal. 0.5.7 is as 0.5.0.
- std::chrono::parse now reads only as many fractional digits of the seconds as the target duration can hold and leaves the rest in the stream; before, it read all digits. (**tested**; [#753](https://github.com/rysana-os/ftlc/issues/753)) `b042`
  - Note: libstdc++ agrees; the libc++ used has no std::chrono::parse. For the %5S part of the example of [#753](https://github.com/rysana-os/ftlc/issues/753), 0.5.0 prints what GCC prints, while the reporter expects a width that counts all characters of the field; 0.5.7 prints the value the reporter expects. The %F part of the example is unchanged in 0.5.0.
- std::chrono::parse into a floating-point duration of whole seconds or longer units now reads the fractional part of the seconds; before, it stopped at the decimal point. (**tested**) `b043`
  - Note: libstdc++ agrees; the libc++ used has no std::chrono::parse.
- std::hypot with three arguments now returns NaN when any argument is NaN and none is infinite; before, it returned 0 for a NaN in the second or third place with zeros elsewhere. (**tested**) `b044`
  - Note: libc++ agrees with the new release; libstdc++ gives the result of the old one. 0.5.7 is as 0.5.0.
- std::regex_search no longer overflows the stack for a pattern with a back-reference when a repeated character class, followed by a character outside the class, matches a very long run. (**tested**) `b047`
  - Note: The run in the test is 1,000,000 characters long.
- On targets other than x64, a search for a string no longer reads past the end of the searched text in a rare case. (*read*) `b048`
  - Note: Read from the code, which is not compiled for x64. The reader names searches for three or more characters and adds that two-character searches use the function as well.
- emplace on map and on the unordered maps now accepts one argument that converts to pair<const Key, T>, such as an object of a class with that conversion. (**tested**) `b051`
- Inserting a pair of other types into an unordered_multimap now constructs the element in place, so mapped types that cannot be copied or moved are accepted and no move of the value is made. (**tested**) `b052`
- Inserting a range into set or unordered_set now works when the key type can be neither copied nor moved and is constructed from the range element; before, the program compiled and stopped at the insertion. (**tested**) `b053`
- unordered_map and unordered_multimap can now be constructed from an initializer_list<pair<const K, V>> variable together with a bucket count and optionally a hash and a comparison. (**tested**) `b056`
- Class template argument deduction for the unordered containers now covers more forms: an allocator without or with a bucket count and hash, from_range with further arguments, and lists of pair<const K, V>. (**tested**) `b058`
  - Note: For a list of pair<const int, long> the new release deduces the key type int, as libc++ does; libstdc++ rejects it. 0.5.7 is as 0.5.0.
- The const_local_iterator of an unordered container no longer counts as convertible to local_iterator. (**tested**) `b059`
- An empty unordered container whose max_load_factor is set to a small value (below 1/16) now keeps its load factor within that maximum after the first insertion. (**tested**) `b060`
- When the key comparison of an unordered_multimap or unordered_multiset throws during an insertion, with or without a hint, the container now stays as it was; before, its size and its elements could disagree afterwards. (**tested**) `b061`
  - Note: For the insertion with a hint, the test program built with libstdc++ ends with exit code 139, so it gives no reference; libc++ agrees with the new release.
- Copying an unordered container now copies each element from a const element, so a mapped type with another constructor for non-const arguments is copied with its copy constructor. (**tested**) `b062`
  - Note: libstdc++ agrees with the new release; libc++ gives the result of the old one.
- Range views that remember their first element (filter, drop_while, drop, reverse, chunk_by) now give an iterator into the copy after they were copied or moved; before, with a source such as std::array, begin() of the copy pointed into the original object. (**tested**) `b073`
  - Note: Shown for filter and drop_while; read from the code for the others.
- views::filter applied to a std::span now gives a std::ranges::filter_view with the members base() and pred(). (**tested**) `b074`

</details>

<details><summary><b>c++/classes</b> (9)</summary>

- A static data member of a C++ class that is declared but not defined in a file is no longer taken as defined there: a definition in a static library is now used, and a program that uses the member without any definition is rejected. (**tested**; [#871](https://github.com/rysana-os/ftlc/issues/871), [#1937](https://github.com/rysana-os/ftlc/issues/1937)) `d057`
  - Note: The reader's values were `stricter` and `compile-rejects`, for a program without any definition: 0.4.28 built it, 0.5.0 says "'S::x' is declared but never defined", and GCC and Clang report it at link time. The example of [#871](https://github.com/rysana-os/ftlc/issues/871) shows a second effect that the reader could not see, a wrong value in a built program, so the values are `fix` and `wrong-code`. Entry 0.5.0-s18-e13 holds the other half: the definition of the member clears the mark; its reader found no test that shows it. The maintainer's comment on [#871](https://github.com/rysana-os/ftlc/issues/871) names no release; the reporter confirms 0.5.0. The example of [#1937](https://github.com/rysana-os/ftlc/issues/1937), a static member of type reference to function that is defined with a parenthesised declarator, exits 0 up to 0.4.28; from 0.5.0 on it is rejected with "'V<int>::rf' is declared but never defined".
- A static or namespace-scope reference to a class that its initializer has to be converted to now refers to the converted object; before, it referred to the bytes of the initializer itself. (**tested**) `d058`
  - Note: Tested with a conversion function, a converting constructor, and a pointer to characters for std::string. The same function serves static reference data members (read, not tested). Related, corrections of the same function: 0.5.0-d059, 0.5.0-d060.
- A static or namespace-scope reference to a pointer type that only adds const at an inner level (const int* const& r = p, with int* p) now refers to the pointer itself; before, it referred to a copy. (**tested**) `d059`
  - Note: Related: 0.5.0-d058, 0.5.0-d060.
- A static or namespace-scope std::string& that refers to an object of a class with std::string as a base that is not its first one now refers to that base; before, it referred to the start of the object. (**tested**) `d060`
  - Note: Related: 0.5.0-d058, 0.5.0-d059.
- Temporaries created in the initializer of a standard-library base class (such as std::string) in a constructor's initializer list are now destroyed at the end of that initializer; before, their destructors were not run. (**tested**) `d061`
- static_cast from a base lvalue to a derived class reference now refers to the original object when the operand is a comma expression and the base is not at offset zero. (**tested**) `d062`
- A constructor-inheriting using-declaration that names the base through an alias template (using Alias<int>::Alias) now also inherits the constructors when the alias reaches the base class indirectly. (**tested**) `d063`
- 'new std::string{...}' with a list of characters now compiles. (**tested**) `d064`
- A function with return type auto& or auto&& can now return std::max or std::min of constants by reference; before, it was rejected with "cannot take the address of an rvalue". (**tested**) `d065`
  - Note: Related: 0.5.0-b016.

</details>

<details><summary><b>c++/constant-evaluation</b> (3)</summary>

- Reading, in a constant expression, a local variable of a call that has returned is now also rejected when the pointer was copied inside an object whose size is not a multiple of the pointer size, such as a packed struct. (**tested**) `e007`
  - Note: With 0.4.28 the test's program printed 8, the value of an unrelated variable. GCC rejects the test. Clang reports that the initializer is not constant and then stops abnormally, so its result is only partly a reference.
- A constexpr reference declared in a function can now be used in a lambda without being captured, and a member read through it is a constant expression there. (**tested**, **upstream**; [#305](https://github.com/rysana-os/ftlc/issues/305)) `e008`
  - Note: The reader's test shows the use without a capture; the use with a capture default in a function template is shown by the first example of [#305](https://github.com/rysana-os/ftlc/issues/305).
- Memory that a constant evaluation allocates with new and frees with delete is now given back and reused, so the 4 GiB limit applies to storage held at one time. (**tested**) `e012`
  - Note: The test limits the compiler's address space to about 3 GB: 0.4.28 then stops with an internal compiler error (signal 6), 0.5.0 compiles it. GCC accepts the test; Clang rejects it because of its limit on the size of an array in a constant expression.

</details>

<details><summary><b>c++/overload-and-lookup</b> (10)</summary>

- A globally qualified name that starts with std and goes on with a non-ASCII character or a universal character name, such as ::stdé, now refers to the global scope; before, the leading :: was ignored. (**tested**) `e044`
  - Note: The reverse also holds: such a name that does not exist in the global scope was accepted and is now rejected, as with GCC and Clang. Related: 0.5.0-d023.
- A call with explicit template arguments, f<3>(x), now also finds a function template through its argument's namespace when the visible template f takes another kind of template argument (a type instead of a value, or the reverse). (**tested**) `e045`
- Several overloads of a function can now be declared in one block and are all considered in a call, and a function declared in a block refers to the one of the enclosing namespace even when a local variable or parameter of the same name is in scope. (**tested**) `e046`
  - Note: With 0.4.28 one of the declared functions was called whatever the arguments were, or the program was rejected (an invalid conversion, or 'declared but never defined'). Related, for default arguments of such declarations: 0.5.0-d052.
- A constructor that becomes usable for implicit conversion through a default argument in its out-of-class definition is now taken into account by later calls. (**tested**) `e047`
  - Note: Two tests show it: a function template already called before that definition chose another overload with 0.4.28, and a call with a set of 16 or more overloads was rejected ('no matching function').
- With 16 or more overloads, a repeated call with the same argument types is now resolved again when a default argument has been added or a class has been completed in between; before, the earlier choice was reused. (**tested**) `e048`
  - Note: The entry 0.5.0-s23-e21 describes the raising of the revision number that this uses; its own test shows no difference between the releases, and GCC and Clang disagree on it.
- Argument-dependent lookup no longer searches the namespaces of the template arguments of an argument's base classes: for struct D : B<N::X>, a call find(D()) does not find N::find. (**tested**; [#1699](https://github.com/rysana-os/ftlc/issues/1699)) `e049`
  - Note: A program that relied on the wider lookup can now be rejected or call another function, as with GCC and Clang. In the library itself, std::function carries its signature only as a template argument of its base class: the example of [#1699](https://github.com/rysana-os/ftlc/issues/1699), which finds a function through that signature, exits 0 up to 0.4.28, as with GCC and Clang, and is rejected from 0.5.0 on with "use of undeclared identifier 'use'".
- A deleted member function in a derived class now hides member function templates of the same name in a base class. (**tested**) `e052`
  - Note: Shown through a requires-expression whose value changes from true to false; that a direct call is now rejected was not tested.
- Overloads constrained by a long chain of concepts, each defined with the previous one, are now ordered up to a depth of 256; before, the chain was followed for 24 levels and a longer one could make the call ambiguous. (**tested**) `e053`
  - Note: The test uses a chain of 40 concepts.
- A namespace alias to a program's own namespace called 'views' or 'ranges', reached through a using-directive, now names that namespace instead of the standard library's. (**tested**) `e058`
- The operands of an overloaded non-member <<, >>, comma, &&, || or ->* written as an operator are now evaluated left to right on x64 and WebAssembly. (**tested**) `e059`
  - Note: Tested on x64-linux; x64-windows and WebAssembly were read from the source. An explicit call operator<<(a, b) is evaluated left to right as well, because the code goes by the function's name. arm64 is not affected.

</details>

<details><summary><b>c++/parse</b> (4)</summary>

- __builtin_assume no longer runs the destructor of a temporary object in its operand, which is not evaluated. (**tested**) `d049`
  - Note: GCC has no __builtin_assume; Clang gives the result of the new release, with libstdc++ and with libc++.
- A structured binding with an empty initializer, such as auto [x, y]{}, now gives an error message instead of an internal compiler error. (**tested**) `d050`
  - Note: The same new check (exactly one initializer) also rejects two or more initializers, which is a change of its own. Related: 0.5.0-d051.
- Default arguments given by several declarations of a function in the same block are now combined. (**tested**) `d052`
  - Note: Related: 0.5.0-e046.
- A lambda init-capture written with parentheses or braces may now contain a pack expansion that gives exactly one value, as in [x(t...)]. (**tested**) `d053`

</details>

<details><summary><b>c++/templates</b> (16)</summary>

- A class nested in a class template can now derive from a class that is still incomplete at that point, such as a member class defined further down or the enclosing template itself. (**tested**) `e020`
  - Note: The base must be written as a plain name. For a nested class that derives from the enclosing template GCC and Clang disagree: GCC accepts the test as 0.5.0 does, Clang rejects it (base class has incomplete type).
- A partial specialization that is declared first and defined later with equal arguments spelled differently, for example through an alias, is now one specialization; before, its uses were rejected as ambiguous. (**tested**) `e021`
  - Note: The comparison answers 'different' where a decltype or a non-type argument is involved.
- An explicit specialization of a member function template written inside the class (template <> int f<int>(int) {...}) is now used. (**tested**) `e022`
  - Note: With 0.4.28 the outcome depended on the form: the specialization was ignored without a message, the compiler stopped with an internal error (signal 11), or a specialization of operator() was rejected with 'expected a type'. The new release differs from GCC, which rejects explicit specializations at class scope; Clang accepts them and agrees with 0.5.0. 0.5.7 behaves as 0.5.0.
- An explicit specialization of a variable template is now defined where it is written, so its initializer runs even if the program does not use it. (**tested**) `e023`
  - Note: Specializations declared constexpr are excepted. Beside this change, one reader noted that the same non-inline specialization in two source files is linked without a message by both releases and by 0.5.7, while GCC and Clang report a multiple definition.
- An explicit specialization of a variable template can now have no initializer (template <> D v<int>;) or a parenthesized one (template <> int v<int>(5);); before, both were rejected as a redefinition. (**tested**) `e024`
  - Note: GCC accepts both forms. The Clang used here accepts the form without an initializer and rejects the parenthesized one.
- An explicit specialization for an lvalue argument (template <> int f(int&)) of a function template that takes a forwarding reference (T&&) is now used for lvalue arguments, also for member function templates. (**tested**) `e025`
  - Note: With 0.4.28 the general template was called.
- A partial specialization with decltype written in its argument list is now checked by substituting the deduced arguments back before it is selected, so one that names a missing member is no longer chosen. (**tested**, **upstream**; [#285](https://github.com/rysana-os/ftlc/issues/285)) `e026`
  - Note: The effect is set to 'wrong-code' from [#285](https://github.com/rysana-os/ftlc/issues/285); the readers gave 'unknown', because none of their six tests shows a difference between the two releases. In two of those tests both releases differ from GCC and Clang for a class template argument that contains decltype, such as Box<T, decltype(T() + 1)>; with 0.5.7 they agree with GCC. In a third, decltype(T() + 1)[3] is rejected with "creating array of 'void'" by both releases and still by 0.5.7. The entry 0.5.0-s19-e21 also covers the early rejection by fixed arguments. Related: 0.5.0-e039.
- Partial specializations for templates that take a pack of types and for templates that take a pack of templates are no longer ambiguous. (**tested**) `e027`
  - Note: In a second test, which selects between function templates by an explicit template argument, both releases and 0.5.7 print 1 1 where GCC and Clang print 1 2. 0.5.0-e028 concerns the same kind of parameter in another function.
- A partial specialization with a template template parameter whose own parameter is a pack of templates now matches; before, the primary template was used. (**tested**) `e028`
  - Note: See also 0.5.0-e027.
- Inside the expansion of an alias template that is named like a template of the enclosing namespace, other uses of that name now mean the alias; before, they could mean the outer template. (**tested**) `e029`
- When substitution fails in an alias template, the compiler now continues with a placeholder type instead of an empty result, which could end in an internal compiler error on typename alias<...>::type. (**tested**, **upstream**; [#613](https://github.com/rysana-os/ftlc/issues/613)) `e030`
  - Note: The effect is set to 'crash' from [#613](https://github.com/rysana-os/ftlc/issues/613); the reader gave 'unknown', because the test shows no difference. By the maintainer's later comment, 0.5.2 adds a null check at the two places where the result of an alias can come back empty.
- An out-of-line definition of a member function of a nested class of a class template is now found when the enclosing class also has an alias for the nested class; before, the function was reported as declared but never defined. (**tested**, **upstream**; [#313](https://github.com/rysana-os/ftlc/issues/313)) `e032`
- A constrained template that is named with concrete arguments inside the argument list of a partial specialization is now checked like any other use; before, a constraint that holds could be reported as failed there. (**tested**) `e033`
- A generic lambda can now name, in an unevaluated operand such as sizeof, a variable of a function further out or a parameter of a requires-expression. (**tested**) `e034`
  - Note: The first case is seen from a nested lambda with a capture default.
- When a function template was only declared at its first use and several later templates have a similar declaration, the definition is now chosen by comparing the parameter types. (*read*) `e035`
  - Note: Read from the source; three tests gave the same result with both releases.
- __PRETTY_FUNCTION__ of a function template instance now lists the namespace-scope type aliases written in its return type and parameters after the template arguments, for example '[with T = int; std::string = std::__cxx11::basic_string<char>]'. (**tested**; [#122](https://github.com/rysana-os/ftlc/issues/122)) `e036`
  - Note: The list follows GCC's format. The new release still differs from GCC in the signature itself: it prints the resolved type of a non-dependent parameter or return type (long unsigned int) where GCC prints the alias; 0.5.7 does the same. Clang uses another format.

</details>

<details><summary><b>c-library</b> (3)</summary>

- strtold, and std::from_chars for long double, now round decimal numbers with more than 800 significant digits correctly, and use big-number arithmetic only where a 128-bit calculation cannot decide. (**tested**; [#834](https://github.com/rysana-os/ftlc/issues/834)) `b041`
  - Note: Kind and effect corrected from speed: the reader's comparison of about 9000 numbers shows no difference, but the example of [#834](https://github.com/rysana-os/ftlc/issues/834) gives another result with 0.5.0, the same as GCC and Clang. In the difference, the number of digits taken into the exact calculation rises from 800 to 11520. The speed was not measured. Related: 0.5.0-b040.
- remquo no longer raises the inexact floating-point exception for an exact result. (**tested**) `b091`
  - Note: GCC and Clang, both with glibc, agree. Values and quotients are the same in both releases for about 400,000 argument pairs. Related: 0.5.0-b092.
- realloc of a large block now succeeds when the kernel cannot move its mapping, for example after madvise on a part of the block; before, it returned a null pointer with ENOMEM. (**tested**) `b099`
  - Note: glibc also succeeds; it leaves errno at 14 after the call of the test, the new release leaves it at 0. 0.5.7 is as 0.5.0.

</details>

<details><summary><b>c/front-end</b> (2)</summary>

- In C with optimization, an `if` on `__builtin_constant_p` of an inline function's parameter is now decided after inlining and can be true; before, it was taken as false while the function was parsed and the branch was dropped. (**tested**, **upstream**; [#796](https://github.com/rysana-os/ftlc/issues/796)) `a011`
  - Note: Tested with -O2. Either value of __builtin_constant_p is permitted; at -O2 GCC and Clang take the branch as 0.5.0 does. Without optimization, one reader's test prints 1 with 0.5.0 and 2 with GCC and Clang. In C++ the readers' tests show no difference: the branch for a constant is not taken with either release, nor with 0.5.7 in the test that was run there, while GCC and Clang take it at -O2. The conditional operator form gave the same result in both releases. The readers gave the areas optimizer, c/front-end and c++/constant-evaluation; c/front-end is used because the tests that show the difference are C. 0.5.0-s23-e19 saw only the declaration of the flag (kind behaviour, effect unknown); [#796](https://github.com/rysana-os/ftlc/issues/796) and the other entries show more. Related: 0.5.0-b082.
- In C, assigning to or reading from a large structure that is both volatile and _Atomic no longer stops the compiler with an internal error. (**tested**) `d043`
  - Note: GCC gives the result of the new release; Clang compiles the tests but needs libatomic to link them, which the command does not name.

</details>

<details><summary><b>codegen-a64</b> (2)</summary>

- On arm64, a vector value that has no assigned location is now set to zero when it is moved between blocks; before, the code read it from a stack address computed from the marker for 'no location'. (*read*) `c015`
  - Note: Read in the source only: arm64 code cannot be run for this record. Which source programs reach this case was not determined.
- On arm64, a vector value in a loop or region that contains a call is no longer kept in a register of which a call preserves only the lower half. (*read*) `c016`
  - Note: Read in the source only: arm64 code cannot be run for this record. That 0.4.28 gave a wrong result for some program is the reader's inference from the code.

</details>

<details><summary><b>codegen-wasm</b> (1)</summary>

- With -fprofile-generate for WebAssembly, the call that writes the profile is now inserted at the program's exit; before, the exit was not recognised there. (*read*) `c059`
  - Note: Read in the source; WebAssembly programs cannot be run for this record.

</details>

<details><summary><b>driver-and-options</b> (8)</summary>

- On Linux, an option given with `-Xlinker` is now handled like one given with `-Wl,`, so `-Xlinker -l<name>` links the library; before, `-Xlinker` and its argument were ignored. (**tested**) `f004`
- In a `-Wl,` list, a two-character flag such as `-s` no longer takes the next item as its value, so `-Wl,-s,-lfoo` now links libfoo. (**tested**) `f006`
  - Note: Only -l, -L and -z now take the next item as their value.
- `-fno-trapv` is now accepted, and of `-ftrapv` and `-fwrapv` the last one given applies; before, `-fno-trapv` was an unknown option and `-ftrapv -fwrapv` still stopped the program at a signed overflow. (**tested**) `f007`
  - Note: Two effects: the changed result of -ftrapv -fwrapv (wrong-code) and the accepted option (compile-accepts, the value of 0.5.0-s11-e04). The new release agrees with GCC on both; Clang still stops the program for -ftrapv -fwrapv and does not know -fno-trapv.
- With `-fwrapv`, `-fsanitize=undefined` no longer reports signed overflow. (**tested**) `f008`
  - Note: By the code, the check of the shifted value (shift-base) is switched off in the same way; the test shows only the overflow check. GCC and Clang agree with the new release.
- `--pgo-train` together with `-c`, `-S`, `-E` or `-fsyntax-only` no longer starts a training run; before, `-c` ran the training command on an object file and warned that no profile was written. (**tested**) `f013`
  - Note: Only -c was tested. GCC and Clang do not have the option.
- When the profile path of a program built with `-fprofile-generate` is a symbolic link, the file it points to is now written and the link stays; before, the link was replaced by a file. (**tested**) `f016`
  - Note: The check is compiled for Linux only. GCC and Clang are no reference for this test.
- Programs built with `-fprofile-generate` that end at the same time no longer lose each other's counts in a shared profile file. (**tested**) `f017`
  - Note: The file is now locked while it is updated, on Linux only. The old result depends on timing; it was the same in both runs of the test. GCC and Clang are no reference for this test.
- With `-c`, a header found through a `-I` directory that is a symbolic link keeps the directory's name as given, for example in `__FILE__`; before, the link was resolved. (**tested**) `f020`
  - Note: By the code, the same holds when several inputs are linked; only -c was tested. GCC and Clang agree with the new release.

</details>

<details><summary><b>linker-and-objects</b> (1)</summary>

- A variable that is declared extern but never used no longer pulls the member that defines it out of a static library. (**tested**) `c003`
  - Note: The new release agrees with GCC and Clang in the reader's test, where the member has a constructor function.

</details>

<details><summary><b>optimizer</b> (15)</summary>

- At -O2, a vectorized loop that ends on `!=` over a 64-bit unsigned index or byte offset no longer runs past its end when the index or offset passes 2^63 on the way. (**tested**) `a001`
  - Note: The test programs built with 0.4.28 stop with a segmentation fault; tested on x64-linux with double and int elements. One helper (guard_walk) serves the floating-point and the integer vectorizer.
- A vectorized loop that reads one array both forwards (a[i]) and backwards (a[k - i]) now gives the right result when the array it writes overlaps the part read forwards. (**tested**) `a002`
- A search loop over 16- or 32-bit elements now finds an element that is there when the loop's bound is far larger than the array (for example LONG_MAX); before, it could report that nothing was found. (**tested**) `a003`
- Two nested loops that the optimizer merges into one now give the right result when the value of the inner loop's end test is also used in the loop's body. (**tested**) `a004`
  - Note: The step does not run on arm64.
- A loop in which one floating-point comparison chooses both between two pairs of doubles held in vector registers and between two scalar results now computes the right values. (**tested**) `a005`
- A loop that reads a byte and combines it with a second value from memory no longer reuses the sum of the previous iteration after that second value was changed. (**tested**) `a006`
- Four 64-bit integer stores that go through two pointers in pairs are no longer combined into vector stores in an order that gives a wrong result when the two pairs overlap. (**tested**) `a007`
- A loop with a constant start whose tested value (the counter plus a constant) passes the largest int is no longer unrolled with a wrong number of rounds. (**tested**; [#616](https://github.com/rysana-os/ftlc/issues/616)† (probable)) `a008`
  - Note: Issue [#616](https://github.com/rysana-os/ftlc/issues/616) reports another loop shape in the same function; its example still differs on 0.5.0 and gives the expected result from 0.5.2, the release the maintainer names.
- With -frounding-math, a floating-point comparison that does not change in a loop is no longer moved in front of the loop when the loop might not have executed it, so it raises no exception flag that the program does not raise. (**tested**) `a009`
- In a function with many live values, the stack slot of a value that is stored once at its definition is now reserved from the start of the value's earliest part, so another value is no longer given the same slot for that time. (*read*) `a010`
  - Note: Read from the source; that 0.4.28 gave a wrong result for some program is the reader's inference.
- With `-fsanitize=undefined`, a shift count of a 64-bit type is now checked and reported with its full value; before, it was cut to 32 bits first, so a count such as 1LL << 32 was not reported. (**tested**) `a013`
- With `-fsanitize=undefined`, `__attribute__((nonnull(N)))` on a member function now counts `this` as parameter 1, so the check looks at the parameter that the attribute names. (**tested**) `a014`
  - Note: GCC and Clang report the same source line as the new release.
- A program built with -fprofile-generate now also writes its profile when it ends through _exit, _Exit or quick_exit, and before execve or fexecve replaces it. (**tested**) `a016`
  - Note: Differs from GCC and Clang for _exit and quick_exit: neither writes a profile there. Before execve GCC writes one and Clang does not. _exit was tested by both readers; _Exit and fexecve were read, not tested. The tests of 0.5.0-s36-e03 that differ from GCC give the same output with 0.5.7 as with 0.5.0. 0.5.0-s50-e10 also covers the counters after fork. Related: 0.5.0-a017.
- In a program built with -fprofile-generate that calls fork, what ran before the fork is now counted once; before, a child that ended normally added the parent's counts to the profile again. (**tested**) `a017`
  - Note: A child made with fork now starts with zero counters. GCC and Clang write profiles under other names and in other formats, so they are no reference for the tests. The tests of 0.5.0-s36-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0. Related: 0.5.0-a016, whose entry 0.5.0-s50-e10 also covers the fork.
- With -fprofile-generate, code that runs while a thread ends, such as destructors of thread_local objects, is now counted in the profile. (**tested**) `a018`
  - Note: The tests of 0.5.0-s36-e07 that differ from GCC give the same output with 0.5.7 as with 0.5.0.

</details>

<details><summary><b>other</b> (1)</summary>

- When a single large allocation of the compiler's own memory pools fails, the compiler now ends with the error "out of memory"; before, the result was used without a check. (*read*) `f025`
  - Note: Read from the source. Three attempts under a memory limit did not reach this allocation: both releases reported "out of memory" from another place. The area of 0.5.0-s51-e05 was diagnostics.

</details>

<details><summary><b>preprocessor</b> (6)</summary>

- The leading :: of ::std is now kept in the output of -E and in strings made with the # operator; before, ::std::string came out as std::string. (**tested**) `d023`
  - Note: Six entries describe one change: the lexer marks the token, and the # operator and the -E output print the mark. The main effect is that a program printing such a string prints another text; the output of -E is the other effect. In '3)<::std' the -E output has a blank before the '::' where GCC and Clang print none, also in 0.5.7. A second test of entry 0.5.0-s16-e01 is about name lookup: with a nested namespace user::std, both releases take std:: inside user to be the global std, where GCC and Clang take the nested one; 0.5.7 does the same as 0.5.0. Related: 0.5.0-e044 (a global name that starts with std and goes on with a non-ASCII character).
- A character literal that directly follows a number, as in the macro argument 1'+', is now read as a separate token; before, the program could be rejected with "unterminated argument list invoking macro". (**tested**) `d024`
- In a string made with # from an argument that contains a literal with a user-defined suffix ("a"_n + 1), the space after the literal now follows the source; before, one could be missing or added. (**tested**) `d025`
  - Note: Only the arguments of a direct macro call were tested; the same function also serves macro bodies and other argument scans.
- The string made by #__VA_OPT__(...) now keeps the white space before it, which shows when the result is turned into a string again. (**tested**) `d026`
- With -E, a blank is now written between a number and a directly following character literal that come from a macro expansion. (**tested**) `d030`
  - Note: GCC writes the blank too; Clang does not.
- With -E, the suffix of a user-defined literal after a raw string that spans several lines is now written directly after the string, so that the output can be compiled. (**tested**) `d031`

</details>

<details><summary><b>several-files</b> (14)</summary>

- When several C++ files are compiled in one command, the functions and variables that a shared header declares in an unnamed namespace, and static variables next to one, are now separate in each file. (**tested**; [#181](https://github.com/rysana-os/ftlc/issues/181), [#923](https://github.com/rysana-os/ftlc/issues/923), [#1201](https://github.com/rysana-os/ftlc/issues/1201) (probable), [#1671](https://github.com/rysana-os/ftlc/issues/1671)) `d001`
  - Note: Three entries describe parts of one change: the preprocessor no longer reuses the reading of such a header for the next file, and the parser gives the names internal linkage in each file. Where the variable was used only from the source files themselves, both releases kept the copies separate (reader's test). Two issue examples change at 0.5.0 without being as expected there. [#923](https://github.com/rysana-os/ftlc/issues/923): up to 0.4.28 the example built and exited 1, because the two C++ files shared one variable; from 0.5.0 to 0.5.6 it is rejected with 'multiple definition' of the function; on 0.5.7 it builds and exits 0. [#1201](https://github.com/rysana-os/ftlc/issues/1201): up to 0.4.28 the example built and exited 0; from 0.5.0 to 0.5.6 it is rejected with "call to 'f' is ambiguous"; on 0.5.7 it builds and exits 0 again. The hand check of the issue table found the same. The maintainer's comment on [#181](https://github.com/rysana-os/ftlc/issues/181) closes it as tracked in [#90](https://github.com/rysana-os/ftlc/issues/90) and names no release; the example changes at 0.5.0. [#1671](https://github.com/rysana-os/ftlc/issues/1671): up to 0.4.28 the example built and gave the result that the report expects; from 0.5.0 on it is rejected with "no matching function for call to 'g(bool(char))'".
- When several C++ files are compiled in one command, a non-const static variable that a shared header declares through a macro is now separate in each file, if the macro comes from an earlier include or its body has more than one token. (**tested**) `d002`
  - Note: Two forms still differ from GCC and Clang in 0.5.0 and also in 0.5.7: a macro whose body is only the word static, defined in the same header, and a macro defined in a header that this header includes; there the files share one variable (tests e02a and e02b print '6 7', the references '6 1').
- When several C++ files are compiled in one command, a static variable in a file without an include guard that a guarded header includes is now separate in each source file. (**tested**; [#890](https://github.com/rysana-os/ftlc/issues/890)†) `d003`
  - Note: [#890](https://github.com/rysana-os/ftlc/issues/890) is about the cost of the new conditions and says that the results are correct. Related: 0.5.0-d004, 0.5.0-d005.
- When several C++ files are compiled in one command, a shared header that relies on another header included earlier is now reused for a later file only if that file has included the other header too; before, macros could be missing there, or the files could share a static variable. (**tested**, **upstream**; [#390](https://github.com/rysana-os/ftlc/issues/390), [#890](https://github.com/rysana-os/ftlc/issues/890)†) `d004`
  - Note: The reader's test has a header with a static variable; the case of missing macros comes from [#390](https://github.com/rysana-os/ftlc/issues/390) and from the source. [#890](https://github.com/rysana-os/ftlc/issues/890) reports a cost of the new conditions, with correct results: a header that includes one with a static function declaration is read again for every file, where 0.4.28 reused it. The time and memory figures there are the reporter's and were not measured for this record; the results of its example are the same on every release. Related: 0.5.0-d003, 0.5.0-d005.
- When several C++ files are compiled in one command, a header whose content depends on a macro is now read with the macro value of the current file, also when an earlier file had included it before the header that sets the macro. (**tested**; [#388](https://github.com/rysana-os/ftlc/issues/388)† (probable), [#890](https://github.com/rysana-os/ftlc/issues/890)†) `d005`
  - Note: With an enumerator in place of a constexpr variable, 0.4.28 compiled the test and used the wrong value, and 0.5.0 rejects it with "redefinition of 'mode_seen'"; GCC and Clang accept it, and 0.5.7 still rejects it (test e06). Both releases give the same message when two files give the header different macro values directly (e06c), also still in 0.5.7. The first example of [#388](https://github.com/rysana-os/ftlc/issues/388), the one in the issue table, is not changed by 0.5.0; it is as expected on 0.5.7. [#890](https://github.com/rysana-os/ftlc/issues/890) is about the cost of the new conditions. Related: 0.5.0-d003, 0.5.0-d004.
- When several C++ files are compiled in one command, a group in a shared header that tests a library macro such as M_PI, alloca, pthread_cleanup_push or _MM_SHUFFLE with #ifdef keeps its text; before, the text was dropped as if the macro were undefined. (**tested**) `d006`
  - Note: The two entries hold the list of names (pp_library_defined_name) and its use (IncludeText::name_state). When the dropped group held a whole function, 0.4.28 rejected the program instead (undeclared identifier). The reader of entry 0.5.0-s20-e24 tested a single file, where both releases behave the same. No effect was found for the names that start with __cpp_.
- When several C++ files are compiled in one command, a #define written after a comment on the same line, or with a comment between # and define, is now taken into account for the #ifdef groups of a shared header. (**tested**) `d007`
  - Note: With the directive spelled %:define both releases reject the program, while GCC and Clang accept it; 0.5.7 still rejects it (test e02c).
- When several C++ files are compiled in one command, a shared header may now have a skipped line with a number followed by an apostrophe that is not a digit separator (such as 5') before a quoted /*; before, this was reported as an unterminated conditional directive. (**tested**) `d008`
- When several C++ files are compiled in one command, a class or enum that one source file defines itself and a later one gets from a header with the same definition is now one type; before, functions taking it could be reported as declared but never defined. (**tested**) `d009`
- When several C++ files are compiled in one command, a class that one file only declares is now matched with its definition in another file even when the declaring file defines a class of the same name in a different namespace; before, functions taking it were reported as declared but never defined. (**tested**) `d010`
  - Note: Two readers saw the declaration and the definition of the same function (unit_defines_tag, tu_unit_defines_same).
- The comparison of a class that several C++ files define no longer finds a difference when friend and the specifier next to it are swapped, or when __FILE__ gives two spellings of the path of one file. (**tested**, **upstream**; [#115](https://github.com/rysana-os/ftlc/issues/115)) `d011`
  - Note: The reader's value of the effect was `diagnostic` (a -Wodr warning, shown with -Werror); it is corrected to `compile-accepts` because the example of [#115](https://github.com/rysana-os/ftlc/issues/115) was rejected without any warning option. The warning is the other effect. The __FILE__ part covers two spellings of the path of one file; [#371](https://github.com/rysana-os/ftlc/issues/371), about two copies of a header, was still reported with 0.5.1, and the maintainer names 0.5.3 for it.
- When several C++ files are compiled in one command, each file's own copy of a static object with a destructor in a shared header is now destroyed once at exit; before, the destructor ran twice for one copy and not for the other. (**tested**) `d012`
  - Note: Three entries describe one change: a flag (no_static_pick_) that wrap_main_for_statics sets and header_static_pick reads. In two of the tests the files also read the same object with 0.4.28 and their own with 0.5.0; the readers did not look for the cause of that part, which may belong to the changes on shared headers.
- When several C++ files are compiled in one command, a call to a function template that a file only declares now uses the definition whose parameter types match; before, the definition of another overload could be used. (**tested**) `d013`
  - Note: The test of entry 0.5.0-s28-e09 printed 2 with 0.4.28 and prints 1 with 0.5.0, as GCC and Clang do. The three forms that the reader of entry 0.5.0-s20-e22 tried gave the same result with both releases.
- When several C files are compiled in one command, macros that _GNU_SOURCE with <string.h> (strerror_r) or __STDC_WANT_IEC_60559_TYPES_EXT__ with <float.h> (FLT32_DIG and others) switch on in one file no longer stay on in the files that follow. (**tested**) `d014`
  - Note: The other effect is on the running program: two of the three tests built with 0.4.28 and saw the macro of the earlier file. Clang does not define FLT32_DIG in the first file of one test and is no reference there.

</details>

## Now accepted or no longer warned about (5)

**build-and-release**

- The arm64 Linux build of ftlc no longer stops at its start on processors without the ARMv8.1 atomic instructions (LSE). (*read*, **upstream**) `f023`
  - Note: Read only: only the x86-64 Linux compilers can be run. Upstream states that ftlc and the programs it builds now run on ARMv8.0 processors. Related, for the generated code: 0.5.0-c004.

**c++-library**

- The iterator-range constructors of the unordered containers now take part in overload resolution only for types that can be dereferenced and incremented. (**tested**) `b057`
  - Note: A call such as s(8, 8) with a hash constructible from int now selects (bucket count, hash), and is_constructible for two arguments of a class that is no iterator is now false. libstdc++ and libc++ both reject the first and say true for the second, as the old release did. 0.5.7 is as 0.5.0.

**c++/constant-evaluation**

- In a constant evaluation that has run for more than 16,384 steps, results of calls with at most four arithmetic parameters and an arithmetic result are reused, so a plain deep recursion such as a naive Fibonacci of 40 or 45 no longer reaches the step limit. (**tested**) `e009`
  - Note: One reader gave the kind 'looser', the other 'speed'; 'looser' is kept because programs that were rejected now compile. The new release differs from GCC and Clang here: both reject the tests at their own default evaluation limits. 0.5.7 accepts them as 0.5.0 does. Related: 0.5.0-e014, whose entry 0.5.0-s20-e25 also mentions the table of results.
- A constant evaluation in which very many calls each leave behind the address of a local object no longer ends at the limit of 1,000,000 live objects; objects that have ended are no longer counted and their storage is reused. (**tested**) `e010`
  - Note: One reader gave the kind 'fix', the other 'looser'; 'looser' is kept because the change concerns a limit of the implementation. The new release differs from GCC and Clang here: both reject the tests at their own default evaluation limits. 0.5.7 accepts them as 0.5.0 does.

**driver-and-options**

- The options `-f[no-]profile-correction`, `-f[no-]profile-partial-training`, `-fprofile-update=`, `-f[no-]profile-values` and `-f[no-]profile-reorder-functions` are now accepted and have no effect; before, they were rejected as unknown. (**tested**) `f009`
  - Note: GCC accepts them all; Clang does not accept -fprofile-partial-training and -fprofile-reorder-functions.

## Speed and memory (201)

<details><summary><b>c++-library</b> (37)</summary>

- Assigning a range to a std::vector whose element type cannot be moved now frees the old block before the larger one is allocated. (*read*) `b010`
  - Note: Read from the code; the tests give the same result with both releases. The caller is in the function that also constructs a vector from a range. Related: 0.5.0-b009.
- Inserting one element into a full std::vector of a type that is not trivially relocatable no longer clears the new memory block first. (*read*) `b011`
  - Note: Read from the code; no time was measured.
- Constructing or assigning a std::vector that has a non-default allocator from std::deque iterators now copies scalar elements block by block. (*read*) `b012`
  - Note: Read from the code; no time was measured.
- Constructing a std::string from std::deque<char> iterators now copies the characters block by block. (*read*) `b013`
  - Note: Read from the code; no time was measured.
- Filling a std::deque of simple element types and inserting ranges into it now makes room at the front in blocks and copies in bulk. (*read*) `b014`
  - Note: Read from the code; no time was measured. The contents after the insertions of the test are the same in both releases, GCC and Clang.
- The code made for std::visit now reads the variant's index once instead of once for each alternative. (*read*) `b018`
  - Note: Read from the code; no time was measured.
- Assigning a trivially copyable value to a std::variant whose alternatives are all trivially destructible no longer tests which alternative is active. (*read*) `b019`
  - Note: Read from the code; no time was measured.
- A small trivially copyable callable with a non-const call operator or mutable members, such as a mutable lambda, is now stored inside the std::function object instead of in separately allocated memory. (**tested**) `b020`
  - Note: The test checks where the callable lies; libstdc++ and libc++ also store it inside the object.
- On arm64, the reference counts of shared_ptr, weak_ptr, stop_token and the future types now use relaxed increments and acquire-release decrements. (*read*) `b027`
  - Note: Read from the code; arm64 programs could not be run. Related: 0.5.0-b026, on which it builds.
- The checks behind the swap functions of std::array, std::tuple and std::pair, the default-constructor check of pair and tuple for scalar types, and the local iterators of the unordered containers take less work to compile. (*read*) `b028`
  - Note: Read from the code. Kind and effect of 0.5.0-s46-e15 (unknown) corrected: the reordered conditions of array and tuple are the same edit as that of pair, seen in the difference. The test of that entry, a swap whose return type cannot be formed, compiles with both releases and with 0.5.7, and is rejected by GCC and Clang, with libstdc++ and with libc++.
- Library functions for floating-point text conversion (std::to_chars, std::from_chars, std::format, stream input and output) are no longer brought in by library code that only mentions them, but when a program uses them. (*read*) `b030`
  - Note: Read from the code: the internal helpers now have the name prefix __ftl_od_, which the compiler leaves out when it notes what a library function needs. Compile time was not measured and no other effect was found. The three entries of kind internal describe the renaming; 0.5.0-s50-e17 also records another integer type of the same size for a bit pattern, without effect.
- Each compilation does less work, and needs less memory, to find which parts of the built-in standard library a source file needs: the lookup from a name to its library records is now stored in the compiler, and the records are read in place instead of being copied. (*read*) `b031`
  - Note: Read from the source; neither time nor memory was measured. The readers gave the effects memory and speed and the areas c++-library and several-files. Related: 0.5.0-d019.
- Helper classes of the associative and unordered containers (node handles, insert results, local iterators) are now instantiated only when they are needed. (*read*) `b032`
  - Note: Read from the code; compile time was not measured. A test with node handles of an incomplete type gives the same result with both releases and with 0.5.7; GCC and Clang, with libstdc++ and with libc++, reject it.
- iter_value_t, iter_reference_t, iter_rvalue_reference_t and iter_difference_t of pointers, and internal iterator aliases for arrays and vectors, are now answered directly by the compiler. (*read*) `b033`
  - Note: Read from the code; compile time was not measured. Related: 0.5.0-e037, whose entry 0.5.0-s20-e27 also covers these aliases.
- The checks of the constrained range algorithms and of the iterator and object concepts take shorter paths for pointers, the default projection and common reference types. (*read*) `b034`
  - Note: Read from the code; compile time was not measured. The results in the tests are the same in both releases; for indirectly_readable<volatile X*> with a class X both, and 0.5.7, say true, where libstdc++ and libc++ say false. Related: 0.5.0-e037 (concepts answered by the compiler).
- std::stable_sort of 256 or more int, unsigned, long or unsigned long values with std::less or std::greater now uses the std::sort path. (*read*) `b035`
  - Note: Read from the code; no time was measured.
- std::stable_sort with a comparison function takes its temporary buffer for more than 16 elements without clearing it first. (*read*) `b036`
  - Note: Read from the code; no time was measured.
- push_range of std::stack, std::queue and std::priority_queue now calls the range's end() once, not once per element. (**tested**) `b037`
  - Note: The test counts the calls.
- std::to_chars of a 128-bit integer in base 10 now converts blocks of 19 digits instead of dividing the 128-bit value once per digit. (*read*) `b038`
  - Note: Read from the code; no time was measured. The digits are the same in both releases.
- The shortest text of a long double, as made by std::to_chars, is now computed directly with a table of powers of ten instead of by trying each length and converting back. (*read*) `b040`
  - Note: Read from the code; no time was measured. The table of 0.5.0-s51-e02 also serves strtold. Related: 0.5.0-b041.
- discard(n) of the linear congruential engines now takes a number of steps that grows with the logarithm of n, and discard of the Mersenne Twister engines no longer computes the skipped outputs. (*read*) `b049`
  - Note: Read from the code; no time was measured. The test finds discard(n) equal to n calls with both releases.
- generate_canonical<double> with a 32-bit or 64-bit generator and the subtract_with_carry engines with a word size below 63 have shorter code paths with the same results. (*read*) `b050`
  - Note: Read from the code; no time was measured.
- Copy assignment of the unordered containers now reuses the nodes that the target already has instead of freeing them and allocating new ones. (**tested**) `b063`
  - Note: One test counts node allocations: 100 before, 0 now, as with libstdc++ and libc++.
- Inserting a range into an unordered container now reserves buckets for it first when its length is known, and for unique keys by at most 16384 or the present size extra, so a long range of equal keys no longer reserves for its full length. (**tested**) `b064`
  - Note: Visible through bucket_count(), which the standard leaves open. With many equal elements, the constructor now ends with fewer buckets, as with libstdc++ and libc++, and insert and insert_range with more than either library. 0.5.7 is as 0.5.0. Kind and effect of 0.5.0-s48-e06 (behaviour, wrong-code) replaced by speed: contents and size are the same; the limit saves memory.
- merge on unordered containers calls the hash function less often: not at all for a source of the same type with a stateless hasher, and once per element for a source with another hasher. (**tested**) `b067`
  - Note: The test counts the calls: 10 and 20 before, 0 and 10 now. libstdc++ rejects the second merge of the test; libc++ accepts it and makes 10 and 10 calls. 0.5.7 is as 0.5.0. docs/differences.md of this release describes the merge of containers with different hash functions.
- emplace of a new key into an unordered_map or unordered_set with a user allocator now calls the hash function once instead of twice. (**tested**) `b068`
  - Note: The test counts the calls.
- Comparing two unordered_multimap or unordered_multiset objects with == needs fewer element comparisons when many elements have equal keys or repeated values. (**tested**) `b069`
  - Note: The test counts the comparisons.
- erase(key) on the unordered containers with unique keys now finds and unlinks the element in one walk through its bucket. (*read*) `b070`
  - Note: Read from the code; no time was measured.
- std::erase_if on map, set and the unordered containers makes one copy of the predicate fewer. (**tested**) `b071`
  - Note: The test counts the copies: 2 before, 1 now. libc++ makes one, libstdc++ two. 0.5.7 is as 0.5.0.
- Inserting into map, set and the unordered containers no longer clears the memory of a new node first, unless the mapped type is a class with a non-trivial default constructor. (*read*) `b072`
  - Note: Read from the code; no time was measured. Values created by operator[] are still zero in the test.
- Comparing two iterators of a random-access zip view now compares only the iterators of the first range. (**tested**) `b075`
  - Note: The test counts 101 comparisons instead of 103 for a loop over three ranges of 100 elements; libstdc++ and libc++ make 103. 0.5.7 is as 0.5.0.
- begin() of views::slide over a random-access range no longer steps through the first window, and dereferencing its iterator no longer advances an iterator. (**tested**) `b076`
  - Note: The test counts iterator steps; the new counts are in line with libstdc++. The libc++ used has no views::slide.
- The iterators of views::adjacent advance, step back and are set up without loops over their stored iterators. (*read*) `b077`
  - Note: Read from the code; no time was measured.
- views::split with a single element as delimiter now searches for it with a plain loop. (*read*) `b078`
  - Note: Read from the code; no time was measured.
- ranges::distance on a join view whose inner ranges are random-access now adds up the sizes of the inner ranges instead of stepping through every element. (**tested**) `b079`
  - Note: The test counts iterator steps. libc++ does the same; libstdc++ steps through the elements. 0.5.7 is as 0.5.0.
- size() and end() of views::stride and views::chunk over a named container that knows its size but is not random-access, such as std::list, no longer walk through the container. (**tested**) `b080`
  - Note: The test counts iterator steps: 200 before, 0 now, as with libstdc++. The libc++ used has no views::chunk.
- The function named by &operator new now returns memory that is not cleared. (**tested**) `b098`
  - Note: The C++ standard leaves the content undefined; libstdc++ and libc++ programs do not clear it either. Area corrected from c-library: operator new is a C++ function.

</details>

<details><summary><b>c++/classes</b> (2)</summary>

- 'new T' and 'new (std::nothrow) T[n]' for a class with a constructor no longer fill the memory with zeros before the constructor runs where the language does not ask for it. (*read*) `d066`
  - Note: Shown in the generated assembly: the calls of memset are gone; no time was measured. Members that a constructor leaves uninitialized may now hold other values than zero; reading them was not defined before either. In a placement new of a class with a std::string member, the member without an initializer is still zero with both releases and with 0.5.7, and untouched with GCC and Clang.
- Classes with many members and class hierarchies take less compile-time work: member names, overriders and contained classes are found through indexes or skipped early. (*read*) `d067`
  - Note: Compile time only; read from the source, not measured.

</details>

<details><summary><b>c++/constant-evaluation</b> (6)</summary>

- 128-bit integer operations in constant expressions are now computed directly instead of by evaluating the run-time support functions, so they take fewer steps and longer computations stay within the step limit. (**tested**) `e011`
  - Note: The test was rejected by 0.4.28 at the step limit and compiles with 0.5.0. The new release differs from GCC and Clang here: both reject the test at their own default limits. 0.5.7 accepts it as 0.5.0 does.
- Constant evaluation copies less: its objects lie in reusable blocks of memory, and constants, tables and string literals are read in place and copied only when they are written to. (*read*, **upstream**; [#215](https://github.com/rysana-os/ftlc/issues/215) (probable)) `e013`
  - Note: Compile time was not measured. The two readers saw the storage and the reading in place in neighbouring slices. [#215](https://github.com/rysana-os/ftlc/issues/215) is linked here because its example no longer crashes from 0.5.0 on. By the maintainer's comment the write past the end of a block was still in 0.5.0, inside the evaluator's own buffer, and its cause was removed in 0.5.2.
- Initializers of non-constexpr globals, static locals and const integer locals that plainly read a variable whose value is not known at compile time are no longer tried in the constant evaluator. (*read*) `e014`
  - Note: Compile time was not measured. The function never_constant and its three callers were in different slices. The entry 0.5.0-s20-e25 also covers the reuse of call results. Related: 0.5.0-e009.
- In constant expressions, built-in memory and string functions such as strlen, memchr and memcmp now work on whole ranges instead of byte by byte. (*read*) `e015`
  - Note: Compile time was not measured.
- Repeated virtual calls in a constant expression find their final function through a small table instead of a new search at every call. (*read*) `e016`
  - Note: Compile time was not measured.
- Constant evaluation of a switch statement that runs more than once uses a lookup table for the case labels, and a string literal that initializes a local array is copied in one step. (*read*) `e017`
  - Note: Compile time was not measured.

</details>

<details><summary><b>c++/overload-and-lookup</b> (4)</summary>

- Overload resolution does less work: exact matches of scalar types, calls with a single candidate, and sets of 16 or more overloads that can be narrowed by the first two arguments take shorter paths. (**tested**; [#880](https://github.com/rysana-os/ftlc/issues/880)) `e054`
  - Note: Compile time was not measured. Before, narrowing began at 64 candidates and used the first argument only. On 0.5.0 the narrowing has a visible effect in [#880](https://github.com/rysana-os/ftlc/issues/880): up to 0.4.28 its example builds and exits 0; with 0.5.0 a call among 16 or more overloads with an argument derived from std::string selects the ellipsis overload (the program exits 1), and without that overload the compiler stops with 'internal compiler error: narrow_by_class'. From 0.5.1 on the example is as expected again, and the maintainer names 0.5.1.
- Declaring many overloads of one function name takes less work: from about 32 overloads on, an index of signatures replaces the walk through all earlier declarations. (*read*) `e055`
  - Note: Compile time was not measured. C++ only.
- Operators on operands without class type are resolved with less work in programs with many overloads of an operator for enumerations, and the comparison with the built-in operators is skipped for classes without conversion functions. (*read*) `e056`
  - Note: Compile time was not measured.
- Name lookup does less work with many using-directives and many declarations of one name: each namespace is searched once per lookup. (*read*) `e057`
  - Note: Compile time was not measured. The entry also names the index of overloads described in 0.5.0-e055.

</details>

<details><summary><b>c++/parse</b> (3)</summary>

- Parsing of common C++ code takes less work: declarations of a plain type and name, plain names in expressions, operands without an operator and member calls have shorter paths. (*read*) `d054`
  - Note: Compile time only; read from the source, not measured.
- In C++, a statement that starts with a name followed by . or -> is recognized as an expression without a type lookup. (*read*) `d055`
  - Note: Compile time only; read from the source, not measured.
- The passes over the tokens of a source file for attributes, exceptions, coroutines and contract words are skipped or shortened with positions noted by an earlier step. (*read*) `d056`
  - Note: Compile time only; read from the source, not measured.

</details>

<details><summary><b>c++/templates</b> (6)</summary>

- Common standard concepts (iterator, range, copyable, totally_ordered, invocable, predicate and similar) applied to scalars, pointers, arrays, vectors and simple lambdas are now answered directly from the type instead of by evaluating the library's definition. (**tested**; [#299](https://github.com/rysana-os/ftlc/issues/299)) `e037`
  - Note: Compile time was not measured. Beside speed, the result can change where the library's definition was read wrongly, as in [#299](https://github.com/rysana-os/ftlc/issues/299). The entry 0.5.0-s20-e27 also covers type aliases of the library (related: 0.5.0-b033) and shorter paths of overload resolution (0.5.0-e054). For [#299](https://github.com/rysana-os/ftlc/issues/299) two sources differ: the maintainer first wrote that it is partly fixed in 0.5.0 and later that it is fixed in 0.5.5, while its example already gives the expected result from 0.5.0 on; the issue also describes other names, which the example does not hold. Related: 0.5.0-b034.
- Template argument deduction rejects a class argument sooner when a literal template argument of the parameter differs from that of the argument's class. (*read*) `e038`
  - Note: Compile time was not measured.
- Partial specializations whose fixed arguments (a plain type, a class name, or an integer, character or bool literal) differ from the given ones are ruled out before argument deduction. (*read*) `e039`
  - Note: Compile time was not measured. Related: 0.5.0-e026, whose entry 0.5.0-s19-e21 holds the declaration of the field used here.
- Repeated uses of templates take less work: instances are found again more often when arguments are references or packs, template parameters are declared in one step, and overload resolution reuses its candidate lists. (*read*) `e040`
  - Note: Compile time was not measured.
- The number of elements of a function parameter pack is remembered after it is first counted. (*read*) `e041`
  - Note: Compile time was not measured.
- While a class template of the library is instantiated, the types named by its member typedefs and alias declarations are now handled in the deferred way already used for the program's own templates. (*read*) `e042`
  - Note: That this is meant to save compile time is the reader's inference; no test was made.

</details>

<details><summary><b>c-library</b> (10)</summary>

- `__builtin_clzg`, `__builtin_ctzg`, `__builtin_popcountg` and related bit functions on 128-bit operands, and `__builtin_clrsbg`, now count by 64-bit words in the runtime library instead of bit by bit. (*read*) `a057`
  - Note: Read from the code; no time was measured. The results in the tests are the same in both releases. The readers gave the areas optimizer and c-library; the counting is done in a runtime function (__ftl_bi_bitg).
- sin, cos and sincos of double have a shorter path for arguments below 2^16, with the full calculation kept for results whose rounding is uncertain. (*read*; [#424](https://github.com/rysana-os/ftlc/issues/424)† (probable)) `b086`
  - Note: Read from the code; no time was measured. The test finds the same results in both releases; their hash differs from that of glibc's results in both, and in 0.5.7.
- sinhf, coshf, tanhf, expm1f, log1pf, log10f, asinhf, acoshf and atanhf now have direct float calculations instead of calling the double functions. (*read*) `b087`
  - Note: Read from the code; no time was measured. In the default rounding mode the test finds the same results in both releases. Related, for other rounding modes: 0.5.0-b088.
- sin, cos and tan of _Float128 arguments smaller than about 2^-57 are now computed by a short formula instead of the full series. (*read*) `b089`
  - Note: Read from the code; no time was measured. The results in the test are the same in both releases, GCC and Clang.
- Addition, subtraction, multiplication and division of __float128 and the conversion from double have short paths for normal numbers. (*read*) `b090`
  - Note: Read from the code; no time was measured. The results in the test are the same in both releases, in all four rounding modes.
- remainder now computes its result through remquo. (*read*) `b092`
  - Note: The results in the test are the same in both releases. That the new way is faster is an assumption from the code. remquo itself changed too. Related: 0.5.0-b091.
- Formatting a double with printf (%e, %g and %f) or a stream now takes the short integer path for more values and precisions, including very small values printed with a fixed number of decimals; the printed text is the same. (*read*) `b093`
  - Note: Read from the code; no time was measured. One test formats 290,473 values with the same text from both releases, GCC and Clang.
- scanf now copies the characters of %s and %[ in blocks instead of one at a time. (*read*) `b094`
  - Note: Read from the code; no time was measured. The results in the test are the same in both releases, GCC and Clang.
- wcsncat now finds the end of the destination and copies longer source strings with wcslen, wcsnlen and wmemcpy; the result is the same. (*read*) `b095`
  - Note: Read from the code; no time was measured.
- On x86-64 with AVX2, searching for a longer substring that ends in repeats of its first character now compares the last byte that differs from the first one. (*read*) `b096`
  - Note: Read from the code; no time was measured.

</details>

<details><summary><b>c/front-end</b> (3)</summary>

- The compiler now releases the text of a string literal or #embed of 64 KiB or more that the generated program does not refer to before it generates code, which lowers the memory needed to compile. (*read*) `a097`
  - Note: Read from the source; no memory use was measured. The readers gave the areas optimizer and c/front-end.
- In C, a compound assignment such as 'i += n' on an _Atomic integer no longer makes an extra atomic exchange on a temporary. (*read*) `d044`
  - Note: The generated assembly of the test has one xchg instruction less; no time was measured, and the result of the program is the same.
- Repeating the same #pragma GCC target option directly after itself no longer makes an internal option list grow with every repetition. (*read*) `d047`
  - Note: Read from the source, not measured. Applies to C and C++.

</details>

<details><summary><b>codegen-a64</b> (28)</summary>

- On arm64, a multiplication or floating-point operation at the top of a loop that repeats one computed in the previous iteration is now carried over in a register instead of being computed again. (*read*) `a090`
  - Note: Read from the source; arm64 programs could not be run for this record. The step is off with the rounding-math setting. The readers gave the areas optimizer and codegen-a64; the step is in src/arch/a64/loopcarry.cpp.
- On arm64, strlen of an entry of a constant table of string literals, such as strlen(names[i]), is now read from a table of lengths made at compile time. (*read*; [#903](https://github.com/rysana-os/ftlc/issues/903)†) `a091`
  - Note: Read from the source; arm64 programs could not be run for this record. A program that defines its own strlen is left alone. The readers gave the areas optimizer and codegen-a64; the function is in src/arch/a64/string_lengths.h.
- On arm64, round() now uses the processor's single rounding instruction (FRINTA); round() of a constant is computed at compile time in this new form too. (*read*) `a092`
  - Note: Read from the source; arm64 programs could not be run for this record. The readers gave the areas optimizer (the constants) and codegen-a64. Related: 0.5.0-c006, whose entry 0.5.0-s49-e21 also covers the runtime's side of round().
- On arm64, atomic operations and fences, in std::atomic and in the builtin functions, now use the instruction form of the requested memory order instead of always the strongest one, and atomics, fences and volatile accesses no longer force values out of registers as a call does. (*read*; [#851](https://github.com/rysana-os/ftlc/issues/851)† (probable)) `b026`
  - Note: Read in the source only: arm64 code cannot be run for this record. In the library, std::atomic, atomic_ref, atomic_flag and the fences pass the order on. An acquire fence uses the load-only barrier (dmb ishld); a relaxed fence, a signal fence and a compiler-only barrier emit no instruction. A sequentially consistent store and an assignment to an _Atomic object use a store instead of an exchange. An order that is not a constant is treated as sequentially consistent. The readers gave the areas c++-library and codegen-a64. Related: 0.5.0-b027.
- On arm64, the runtime library's mutexes and its allocator lock now use acquire and release ordering instead of full ordering. (*read*) `c006`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s49-e21 also covers round(). Related: 0.5.0-a092.
- On arm64, arithmetic, bitwise, shift and comparison operators on GNU vector types of 16 to 64 bytes, __builtin_shufflevector on 16-byte vectors and __builtin_convertvector now use NEON instructions instead of one operation per element. (*read*, **upstream**) `c011`
  - Note: Read in the source only: arm64 code cannot be run for this record. Still done per element: remainder, integer division and multiplication of 64-bit integers.
- On arm64, 128-bit integer vector operations and more floating-point ones (negation, absolute value, minimum, maximum, fused multiply-add) are now generated as NEON instructions, and passes that combine neighbouring operations into vectors, which ran for x64 only, now run for arm64 too. (*read*, **upstream**) `c012`
  - Note: Read in the source only: arm64 code cannot be run for this record. Related, for the vectorizer: 0.5.0-a082 (loops), 0.5.0-a088 (straight-line code).
- On arm64, optimized vector code merges widening, lane broadcast, lane insertion and multiply, absolute-difference or bit-count steps into the instruction that uses them. (*read*) `c013`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, operations on 128-bit integer vectors whose operands are all constant are now computed at compile time, as on x86-64. (*read*) `c014`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64 Linux, the address of a thread-local variable is formed with one or two subtract instructions when the program's thread-local data is below 16 MiB, in place of a longer sequence. (*read*) `c018`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64 with optimization on, innermost loops without calls that index arrays now step a pointer through memory instead of computing each address from the index, where an estimate of the saved work favours it. (*read*; [#1037](https://github.com/rysana-os/ftlc/issues/1037)† (probable)) `c020`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, more neighbouring loads or stores become one load-pair or store-pair instruction, also when they are a few instructions apart, and a pointer step directly before an access is merged into it. (*read*; [#1096](https://github.com/rysana-os/ftlc/issues/1096)†) `c021`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s05-e03 reads the pairing as new; the source of 0.4.28 already pairs accesses that follow each other directly, as 0.5.0-s04-e02 says. Volatile accesses are not combined. Related: 0.5.0-c022.
- On arm64 with optimization on, loops that advance a pointer by a constant now address memory relative to the advanced pointer and place the step directly before the access that uses it, so that the two can become one instruction. (*read*) `c022`
  - Note: Read in the source only: arm64 code cannot be run for this record. Related, for the merging itself: 0.5.0-c021.
- On arm64, more address calculations are folded into loads and stores: accesses to a global variable share its page address, post-increment addressing also applies to pointers with several uses, and volatile accesses fold their address as ordinary ones do. (*read*) `c023`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64 with optimization on, an integer calculation inside a loop whose result is needed only after the loop is now done on the way out instead of in every iteration. (*read*) `c024`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64 with optimization on, some integer additions, negations and absolute-value selections are rewritten to reuse a value that is already computed or to need fewer instructions. (*read*) `c025`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64 with optimization on, an 8- or 16-bit integer that is widened, compared for a branch and otherwise used only in later blocks is now widened separately at each place of use. (*read*) `c026`
  - Note: Read in the source only: arm64 code cannot be run for this record. That the comparison then includes the widening is the reader's inference.
- On arm64, a loop that counts down and moves elements up within one array is now rewritten with a counter that counts up, as other counting-down loops are. (*read*) `c028`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, integer code uses more combined instructions: bit-field moves and inserts, extracts from a register pair, extended, shifted or rotated operands, widening multiplications, negated products, 16-bit byte swaps and shorter sequences for constants. (*read*) `c030`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s03-e08 lists new encodings that several other changes use as well.
- On arm64, conditional expressions use fewer instructions when one arm is 1, -1, or the other arm's increment, negation or complement, and when a sign test selects between a value and 0. (*read*) `c031`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, optimized code needs fewer compare instructions: a comparison is dropped when an earlier instruction, also in the preceding block, already set the condition flags, more constants fit into the compare, and && and || chains with floating-point comparisons use conditional compares. (*read*) `c032`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, short bit-test branches are chosen by the distance to the target instead of by function size, and register moves at the end of a loop are placed before the branch where possible. (*read*) `c033`
  - Note: Read in the source only: arm64 code cannot be run for this record. A function whose branches do not reach is generated again, in two steps, before long branches are used throughout.
- On arm64, a jump to a short block sequence that ends in a jump table now gets its own copy of that sequence, as in interpreter loops around a switch. (*read*) `c034`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s07-e09 also covers the absolute jump-table entries. Related: 0.5.0-c035.
- On arm64 Linux, switch jump tables in executables that are not position-independent now hold absolute addresses, which saves an addition per jump. (*read*) `c035`
  - Note: Read in the source only: arm64 code cannot be run for this record. 0.5.0-s06-e10 also covers the range check that is left out when the default is known not to be reached. Related: 0.5.0-a031, 0.5.0-c034.
- On arm64, floating-point constants are loaded with shorter code where an immediate form exists, and negated products, multiply-subtract forms and absolute differences become single instructions. (*read*) `c036`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, conversions from floating point to integers use shorter code: unsigned 64-bit results use one unsigned conversion instruction, and the range check is made of ordinary operations that the optimizer can simplify, move or share. (*read*) `c038`
  - Note: Read in the source only: arm64 code cannot be run for this record. From the code, two readers found the results for out-of-range values unchanged; two others left that open.
- On arm64, copies of 128 to 191 bytes are now emitted without a loop, and larger fixed-size copies no longer save and restore registers as a call does. (*read*) `c039`
  - Note: Read in the source only: arm64 code cannot be run for this record.
- On arm64, a struct of two to four floats is passed between the program's own functions with each float in a floating-point register of its own, and a returned struct of two floats likewise. (*read*) `c040`
  - Note: Read in the source only: arm64 code cannot be run for this record.

</details>

<details><summary><b>codegen-x64</b> (11)</summary>

- The intrinsics _mm_testz_ps, _mm_testc_ps, _mm_testnzc_ps and their pd and 256-bit forms now compile to the vtestps and vtestpd instructions when AVX is available, instead of a loop over the lanes. (*read*) `b081`
  - Note: Shown in the generated assembly only; no time was measured. GCC and Clang use the same instructions. The readers gave the areas headers-and-os-names and codegen-x64.
- On x64, more AVX and AVX2 instructions, among them shuffles, permutes, blends, inserts, absolute value and vptest, now read an operand directly from memory instead of loading it into a register first. (*read*) `c045`
  - Note: Shown in the generated assembly only; no time was measured.
- On x64, storing the upper half of a 256-bit vector can now be one vextracti128 instruction with a memory operand. (*read*) `c046`
  - Note: Read in the source; the reader's three test forms gave the same code with both releases, and 0.5.7 gives that code too.
- On x64, filling a 512-bit vector with one double no longer copies the value to another register first. (*read*) `c047`
  - Note: Shown in the generated assembly only; no time was measured.
- On x64, a vector or floating-point value that was just saved to the stack is now reused from its register in more cases, instead of being read back from memory. (*read*) `c048`
  - Note: Read in the source; two test forms showed no difference between the releases.
- On x64, shifting a vector of 8-bit elements by a single count now uses vector instructions instead of one shift per element. (*read*) `c049`
  - Note: Shown in the generated assembly only; no time was measured. The results are the same in both releases.
- On x64, multiplying vectors of 8-bit elements takes fewer shift instructions. (*read*) `c050`
  - Note: Shown in the generated assembly only; no time was measured. The entry's summary says one instruction fewer; its test counts three 16-bit shifts before and one now.
- On x64, __builtin_shufflevector on 16-byte and 32-byte vectors now uses a single interleave, shuffle, align, blend or permute instruction where one fits (with AVX2), and 32-byte vectors of 8-bit and 16-bit elements are shuffled with vector instructions. (*read*) `c051`
  - Note: Shown in the generated assembly only; no time was measured. The results are the same in both releases.
- On x64, loops in functions marked __attribute__((cold)) are no longer padded for alignment. (*read*) `c054`
  - Note: Shown in the generated assembly only; no time was measured.
- On x64, with -fprofile-use, functions that the training run never called are no longer padded to a 16-byte boundary, and functions that ran are placed ahead of the others. (*read*) `c055`
  - Note: The effect of 0.5.0-s09-e05 was unknown; speed is used, as in the other entry. The padding is shown by a test. The placement was read in the source: both releases already gave that order in the tests. The addresses differ from GCC's, which keeps the 16-byte boundary and another order; with 0.5.7 three of the test's four never-run functions are off the boundary, against four with 0.5.0.
- On x64, with -fprofile-use, the order of a function's blocks now follows the measured branch counts, and loops that start with a copied jump-table dispatch are no longer aligned. (*read*) `c056`
  - Note: Shown in the generated assembly only; no time was measured.

</details>

<details><summary><b>diagnostics</b> (1)</summary>

- The check for unused private fields does less work for classes with many fields. (*read*) `f028`
  - Note: Read from the source; no time was measured.

</details>

<details><summary><b>driver-and-options</b> (1)</summary>

- The driver scans the source text for includes, pragmas and plugin names fewer times and copies it less. (*read*) `f030`
  - Note: Read from the source; no time was measured. The x86 intrinsic macros of an indirectly included header are now added at the end of the text instead of at the front. 0.5.0-s11-e16 holds the part that finds `#pragma GCC target` at the recorded positions, and also a new key of the function code cache and a table laid out differently, without a visible effect.

</details>

<details><summary><b>optimizer</b> (71)</summary>

- Programs built with -fprofile-generate carry fewer counters: only as many blocks and branches are counted as are needed to work out the other counts. (*read*) `a020`
  - Note: In the reader's test one function has 3 counters instead of 7, as with GCC and Clang.
- With -fprofile-use, the recorded execution counts and branch shares are now carried through the optimizer's transformations (inlining, unrolling, vectorizing, jump threading, tail recursion, switches), so that later steps decide by measured counts instead of estimates. (*read*) `a021`
  - Note: Read from the source; seven readers each saw a part.
- With -fprofile-use, the recorded proportion of each two-way branch is now given to the optimizer, and a block the profile shows to be frequent is no longer treated as unlikely because of a hint in the source. (*read*) `a022`
  - Note: Read from the source.
- With -fprofile-use, the choice which values stay in registers, and where they are saved and reloaded, now follows the recorded execution counts instead of an estimate from the loop depth. (*read*) `a023`
  - Note: Read from the source.
- With -fprofile-use, functions called from the places where the training run spent 99 percent of its instructions are now inlined up to a larger size, in and outside loops. (*read*) `a024`
  - Note: Not applied when optimizing for size.
- With -fprofile-use, calls that the training run made rarely or never are now left as calls when the callee is not minimal in size, and measured counts take the place of the compiler's guesses about which calls are rare. (*read*) `a025`
  - Note: The tests of 0.5.0-s31-e06 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With -fprofile-use, hot calls between functions that call each other recursively can now be inlined up to four levels deep; without a profile the limit of one level stays. (*read*) `a026`
  - Note: Read from the source; the reader's test shows no difference. The tests of 0.5.0-s31-e07 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With -fprofile-use, hot calls of runtime library functions that are normally kept as one shared copy, such as strrchr, can now be inlined. (*read*) `a027`
- With -fprofile-use, a switch now tests a value first that the profile shows as taken in most runs and orders its other comparisons by the recorded counts; on x64 it can also use a jump table without a range check for a small range, or jump directly on the index of a constant table that holds its value. (*read*) `a028`
  - Note: A case with at least 60% of the runs is tested before a jump table (x64); in a switch compiled to comparisons, a value with more than half of the remaining runs comes first. The first test and the jump on a constant table's index (a switch on kind[x], without reading the table) are shown in the generated assembly; the removed range check for other small ranges was read, not shown. No time was measured. GCC and Clang had no usable profile in most of these tests. The tests of 0.5.0-s09-e04, 0.5.0-s37-e05, 0.5.0-s38-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- A switch with a case marked `[[likely]]`, or on `__builtin_expect(x, k)`, now tests for that value first on x64, before the jump table or the other comparisons; `__builtin_expect_with_probability` is now taken as a hint in a switch too. (*read*, **upstream**) `a029`
  - Note: Shown in the generated assembly; no time was measured. By the source, the early test is made for x64 only. With a probability of at least 0.9 the value is expected; with at most 0.1 its case is treated as rarely taken, on all targets. In the readers' tests GCC and Clang do not test a case marked [[likely]] first; on __builtin_expect Clang also compares with the expected value first and GCC does not. One reader read that a hint written before the case label now applies to that case; that reader's small test gives the same order of code with both releases, while other readers' tests show the change. The readers gave the areas optimizer and codegen-x64. The readers' tests that differ from GCC give the same with 0.5.7 as with 0.5.0.
- A dense switch whose default is found to be unreachable, for example `__builtin_unreachable()`, now jumps through its table without a range check first, on x64 and arm64. (*read*) `a031`
  - Note: Shown in the generated assembly on x64 by the test of 0.5.0-s32-e04, where GCC and Clang also emit no compare; the two test forms of 0.5.0-s10-e06 showed no difference between the releases. arm64 was read only. No time was measured. Related: 0.5.0-c035, whose entry 0.5.0-s06-e10 also covers the arm64 range check.
- With optimization on, a switch whose cases only choose constants (integer or floating-point, returned or assigned) is now compiled to a load from a constant table instead of a jump table or a chain of comparisons. (*read*; [#500](https://github.com/rysana-os/ftlc/issues/500)†) `a032`
  - Note: Limits read in the code: at most 1024 values and a table size that depends on the number of cases. The tests of 0.5.0-s35-e14, 0.5.0-s39-e01 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With optimization on, a switch whose results rise or fall by a constant step is now compiled to a multiplication and an addition, without a table or a jump. (*read*) `a033`
- With optimization on, a switch that chooses between two integer constants over a range of up to 63 values is now compiled to a bit test and a conditional move, without a conditional jump. (*read*) `a034`
  - Note: The tests of 0.5.0-s39-e03 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With optimization on, a switch that adds different constants to several integer variables (such as counters updated per character in a loop) is now compiled to additions of table values or comparison results instead of branches. (*read*) `a035`
  - Note: The tests of 0.5.0-s39-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With optimization on, a switch with constant results whose default part gives different constants below and above the cases is now compiled to a clamped index and a table load instead of branches. (*read*) `a036`
  - Note: The tests of 0.5.0-s39-e05 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- A chain of eight or more `if` tests of one value against constants on both sides of zero (such as -5 to 4) can now become a jump table. (*read*) `a037`
- A switch with two outcomes whose case values run from negative through zero to positive (such as -3 to 2) now compiles to a single range check. (*read*) `a038`
- At -O3, a loop around a switch on a state variable now jumps from one case directly to the next where the next state is a known constant, instead of going through the switch again. (*read*; [#901](https://github.com/rysana-os/ftlc/issues/901)†) `a039`
  - Note: Shown in the generated assembly, which grows because the end of the loop is copied into the cases. The tests of 0.5.0-s35-e15, 0.5.0-s37-e04, 0.5.0-s52-e06 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- In C, at -O2 and above, a parameter declared with a static array size (`int a[static 4]`) is now taken as pointing to at least that many readable elements, so null checks of it are removed and loads through it can be moved out of loops and conditions. (**tested**) `a040`
  - Note: Off with a sanitizer or -fno-delete-null-pointer-checks. A program that passes a null pointer, which C does not allow here, behaves differently (tested); GCC and Clang fold the comparison too. The tests of 0.5.0-s18-e08, 0.5.0-s25-e09, 0.5.0-s35-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- `restrict` is now used for optimization on more parameter forms: `int a[restrict]`, pointers with further qualifiers, C++ references, and parameters with a default argument or attribute. (*read*) `a041`
  - Note: Shown in the generated assembly: a value is no longer loaded again after a store through another parameter, as with GCC and Clang.
- A loop that only adds up its own counter, such as `for (i = 0; i < n; i++) s += i;`, is now replaced by a formula. (*read*, **upstream**; [#552](https://github.com/rysana-os/ftlc/issues/552)) `a042`
  - Note: In the reader's test Clang also removes the loop; GCC keeps it. The tests of 0.5.0-s30-e02 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- A loop that only shifts an integer right by a constant until it is zero or below a power of two, optionally counting its steps, is now replaced by a direct computation of the step count. (*read*) `a043`
  - Note: The tests of 0.5.0-s29-e01 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- Loops that count the set bits of an integer one at a time (`x &= x - 1` with a counter, or adding `x & 1` and shifting right by 1) are now replaced by a population-count instruction where the target CPU has one. (*read*) `a044`
  - Note: In the reader's test GCC and Clang do this for the first form only. The tests of 0.5.0-s29-e03 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- Calls of single-precision math functions with constant arguments, such as sinf(0.75f) or atan2f(1.0f, 3.0f), are now computed at compile time in many cases. (*read*) `a045`
  - Note: The call is kept with -frounding-math, when the program defines the function itself, when the result is not finite or is subnormal, and when rounding to float would be uncertain (so sinf(0.5f) is still computed at run time).
- The square root of a value that is found to be constant only during optimization, for example after inlining, is now computed at compile time. (*read*) `a046`
  - Note: Square roots of negative numbers, infinities and NaN are left to run time.
- Two tests of one value for equality or a range, whose bounds differ by a power of two, are now merged into one comparison, for example `c == 'a' || c == 'A'` or a test for ASCII letters. (*read*) `a047`
- Checks inside a counting loop that repeat the loop's own bound are now removed earlier and in more forms (the counter plus one, or minus a constant), so more such loops are vectorized. (*read*) `a048`
  - Note: The test of `if (i >= n)` in a loop up to n shows vector instructions with 0.5.0 only; GCC and Clang do not vectorize it. For the additional forms, that the one comparison fewer in the test comes from this change is not established. The tests of 0.5.0-s35-e18, 0.5.0-s36-e10 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- In functions with loops, a store of the value just read from the same place is now removed earlier, and an equality test that no longer decides anything is removed with it. (*read*) `a049`
  - Note: One reader's test shows one compare and one jump fewer; three programs of the other reader did not reach the step that removes the test. The tests of 0.5.0-s30-e04, 0.5.0-s35-e16 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- The second of two equal calls of a `pure` function is now removed also when an `if`/`else` that writes no memory lies between them. (*read*) `a050`
  - Note: One call instead of two in the generated assembly, as with GCC and Clang.
- A byte copying loop that is turned into a memmove call now makes the call from 4 bytes on; before, from 8. (*read*) `a051`
  - Note: The loop is turned into a call only when the program also uses the compiler's own memset and memmove. The tests of 0.5.0-s38-e06 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- A loop that calls a function marked cold can now be split into one loop per outcome of a condition that does not change inside it. (*read*) `a052`
  - Note: The tests of 0.5.0-s38-e07 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- Loops made by splitting a loop on an unchanging condition can now be vectorized and unrolled. (*read*, **upstream**; [#534](https://github.com/rysana-os/ftlc/issues/534)) `a053`
  - Note: Shown in the generated assembly: both releases split the loop, only the new one vectorizes the two loops. Another change of the release may contribute. The tests of 0.5.0-s38-e12 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- Functions with `__attribute__((cold))` no longer have their loops unrolled at -O3 and are vectorized as for size, which makes them smaller. (*read*) `a054`
  - Note: GCC and Clang do not vectorize the loop of the test. The tests of 0.5.0-s35-e11 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- A call in a one-block inner loop that the surrounding loop may skip now counts as made in every iteration of the inner loop, so a medium-sized function called there can be inlined. (*read*) `a055`
- With AVX2, loops that reduce 8- or 16-bit elements (sum, sum of products, minimum, maximum, and, or, xor, count of matches) are now computed in 8- or 16-bit lanes instead of being widened to 32-bit lanes first. (*read*) `a058`
  - Note: Shown in the generated assembly; the results were compared with scalar loops for many lengths. Not done when optimizing for size. The tests of 0.5.0-s41-e02, 0.5.0-s42-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, 64-bit sums of 16-bit elements or of 8- or 16-bit products are now accumulated in 32-bit lanes over a bounded number of steps with multiply-and-add instructions, instead of widening every element to 64 bits. (*read*) `a059`
  - Note: In one reader's test a plain 64-bit sum of unsigned short gave the same instruction count in both releases. The tests of 0.5.0-s41-e07, 0.5.0-s43-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, elements left over after a vectorized loop over 8- or 16-bit data, or a 64-bit minimum or maximum, are now processed by a second vector loop with a smaller step before the element-by-element loop. (*read*) `a060`
  - Note: The tests of 0.5.0-s41-e08, 0.5.0-s43-e07 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, more element-wise loops over 8- and 16-bit data stay in lanes of the element's own size: selection by a comparison (also of unsigned 16-bit values), rounded average `(a + b + 1) >> 1`, minimum and maximum, and shifts and multiplication of bytes. (*read*, **upstream**; [#529](https://github.com/rysana-os/ftlc/issues/529)) `a061`
  - Note: The multiplication of bytes was read, not shown. The tests of 0.5.0-s41-e03, 0.5.0-s41-e04, 0.5.0-s41-e05, 0.5.0-s42-e05 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, byte loops with 16-bit intermediate results, such as `d[i] = (a[i] * b[i]) >> 8` or blending two images, are now computed in 16-bit lanes instead of 32-bit lanes. (*read*, **upstream**; [#560](https://github.com/rysana-os/ftlc/issues/560), [#946](https://github.com/rysana-os/ftlc/issues/946)† (probable)) `a062`
  - Note: More expressions (left shift, or, xor) are now known to fit 16 bits. The tests of 0.5.0-s41-e06, 0.5.0-s42-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops that compute the minimum or maximum of 64-bit integers now use four vector accumulators instead of two and combine them with vector comparisons. (*read*) `a063`
  - Note: For unsigned elements there are fewer operations per vector. The tests of 0.5.0-s42-e06, 0.5.0-s43-e03 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops that sum 64-bit products of 32-bit integers now load whole 32-byte vectors and multiply the even and the odd elements, instead of widening each group of four elements on loading. (*read*, **upstream**; [#585](https://github.com/rysana-os/ftlc/issues/585) (probable)) `a064`
- With AVX2, a new vectorizer pass handles loops whose arrays have different element sizes (1, 2, 4 and 8 bytes), and further integer and floating-point loops, for example one that stores both a byte and a 32-bit result per iteration. (*read*, **upstream**; [#596](https://github.com/rysana-os/ftlc/issues/596), [#586](https://github.com/rysana-os/ftlc/issues/586), [#587](https://github.com/rysana-os/ftlc/issues/587), [#667](https://github.com/rysana-os/ftlc/issues/667) (probable), [#594](https://github.com/rysana-os/ftlc/issues/594) (probable), [#604](https://github.com/rysana-os/ftlc/issues/604) (probable), [#559](https://github.com/rysana-os/ftlc/issues/559) (probable), [#622](https://github.com/rysana-os/ftlc/issues/622) (probable), [#589](https://github.com/rysana-os/ftlc/issues/589)† (probable)) `a065`
  - Note: The pass is src/ir/vectorize_lanes.cpp, "mixed-width lanes" in the --facts file (related: 0.5.0-f022); the changes that follow name what else it covers. Not applied when optimizing for size. One loop of the test (a choice between a byte and a 16-bit array) stays scalar with FTLC, GCC and Clang. The tests of 0.5.0-s43-e06, 0.5.0-s52-e09 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops over arrays of records or interleaved channels (up to 32 bytes per iteration) are now vectorized in more cases, both when they read some of the fields and when they write complete records. (*read*, **upstream**; [#602](https://github.com/rysana-os/ftlc/issues/602), [#562](https://github.com/rysana-os/ftlc/issues/562)† (probable)) `a066`
  - Note: One loop of the tests (one byte computed from a five-byte record) stays scalar with FTLC and GCC; Clang vectorizes it.
- With AVX2, loops with 16-bit signed saturating addition and with rounded 16-bit fixed-point multiplication are now vectorized. (*read*) `a067`
- With AVX2, loops that divide 8-, 16- or 32-bit integers by a constant, take the remainder, or keep the upper half of a 32x32-bit product are now vectorized. (*read*, **upstream**; [#471](https://github.com/rysana-os/ftlc/issues/471), [#736](https://github.com/rysana-os/ftlc/issues/736)) `a068`
- With AVX2, loops with population count, count of leading zeros, byte swap or rotation by a variable count are now vectorized. (*read*, **upstream**; [#614](https://github.com/rysana-os/ftlc/issues/614), [#498](https://github.com/rysana-os/ftlc/issues/498), [#472](https://github.com/rysana-os/ftlc/issues/472), [#945](https://github.com/rysana-os/ftlc/issues/945)† (probable), [#1019](https://github.com/rysana-os/ftlc/issues/1019)† (probable), [#1027](https://github.com/rysana-os/ftlc/issues/1027)† (probable)) `a069`
  - Note: GCC leaves the population counts and the leading zeros of the test scalar. The code also has a form for trailing zeros; the test's loop for it stays scalar with 0.5.0 and is vectorized with 0.5.7. [#614](https://github.com/rysana-os/ftlc/issues/614) and [#945](https://github.com/rysana-os/ftlc/issues/945) disagree about the byte loop: the maintainer reports it fixed in 0.5.0, [#945](https://github.com/rysana-os/ftlc/issues/945) says that 0.5.3 is faster than 0.4.28 but still does not vectorize it; the reader's simpler byte loop uses 32-byte registers with 0.5.0.
- With AVX2, loops that look up bytes in a constant table by a 4-bit index, or 32-bit values in a table amid other arithmetic, are now vectorized. (*read*) `a070`
  - Note: The tests of 0.5.0-s44-e06 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops that convert between integers and floating point, mix float and double, or read a float's bits are now vectorized, including 64-bit integers to double. (*read*, **upstream**; [#621](https://github.com/rysana-os/ftlc/issues/621), [#618](https://github.com/rysana-os/ftlc/issues/618), [#499](https://github.com/rysana-os/ftlc/issues/499), [#236](https://github.com/rysana-os/ftlc/issues/236), [#235](https://github.com/rysana-os/ftlc/issues/235), [#452](https://github.com/rysana-os/ftlc/issues/452) (probable)) `a071`
  - Note: The tests of 0.5.0-s44-e07 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, more loops that sum products are vectorized, for example a sum of products of neighbouring 16-bit elements. (*read*, **upstream**; [#583](https://github.com/rysana-os/ftlc/issues/583) (probable)) `a072`
  - Note: Floating-point sums and loops with branches are not taken by this step. The tests of 0.5.0-s44-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, more loops with if/else inside are vectorized, when the branches only choose between computed values or both sides store to the same place. (**tested**, **upstream**; [#623](https://github.com/rysana-os/ftlc/issues/623) (probable), [#547](https://github.com/rysana-os/ftlc/issues/547) (probable), [#563](https://github.com/rysana-os/ftlc/issues/563) (probable), [#1032](https://github.com/rysana-os/ftlc/issues/1032), [#1793](https://github.com/rysana-os/ftlc/issues/1793)) `a073`
  - Note: A loop body of up to 16 blocks is rewritten as one block with selections. [#1032](https://github.com/rysana-os/ftlc/issues/1032) reports that a loop with std::fpclassify raises FE_INVALID for a quiet NaN once it is vectorized: the example prints invalid=0 with 0.4.28, GCC and Clang, and invalid=1 from 0.5.0 to 0.5.6; with 0.5.7 it prints invalid=0 again. A run for this record confirms the connection: for a loop of that shape, the --facts report of 0.4.28 says that it is not vectorized because of the control flow in its body (11 blocks), and the report of 0.5.0 says that it is vectorized. 0.5.7 still vectorizes the loop and leaves FE_INVALID clear. The example of [#1793](https://github.com/rysana-os/ftlc/issues/1793), a loop with std::fdim, prints invalid=0 up to 0.4.28 and invalid=1 from 0.5.0 on, 0.5.7 to 0.5.9 included.
- With AVX2, some of the newly vectorized loops also handle short arrays and the last elements with vector steps of 16, 8 or 4 bytes, or with one overlapping last vector, instead of element by element. (*read*) `a074`
  - Note: The tests of 0.5.0-s44-e10 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops that read an array backwards while writing forwards (`d[i] = a[n - 1 - i]`) are now vectorized for 8- and 16-bit elements and across element sizes. (*read*, **upstream**; [#674](https://github.com/rysana-os/ftlc/issues/674) (probable)) `a075`
- With AVX2, loops that test each byte for membership in a small set of characters, such as white space, are now vectorized. (*read*) `a076`
- With AVX2, loops that only move bytes between arrays in small groups (swapping, adding or dropping colour channels, interleaving or splitting planes, reversing the bytes of integers) are now compiled to 256-bit byte shuffles. (*read*, **upstream**; [#561](https://github.com/rysana-os/ftlc/issues/561) (probable)) `a077`
  - Note: Up to six address streams and groups of up to 64 bytes per iteration; "byte permutation" in the --facts file (related: 0.5.0-f021). Not done when optimizing for size. GCC does not use 256-bit registers for one function of the test (four channels to three), Clang does. The tests of 0.5.0-s33-e01, 0.5.0-s45-e01, 0.5.0-s52-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, loops that expand a bitmap to one byte per bit, and loops that pack the comparisons of 8, 16 or 32 bytes into the bits of one integer, are now compiled to vector code. (**tested**; [#1998](https://github.com/rysana-os/ftlc/issues/1998)) `a078`
  - Note: The forms with 16 and 32 comparisons were read, not shown. The expansion needs a constant bound or a 32-bit one; when the test's functions were inlined into a caller's loop, the loops were not vectorized. GCC does not use 256-bit registers for the expansion, Clang does. The tests of 0.5.0-s33-e04, 0.5.0-s45-e02, 0.5.0-s45-e04 that differ from GCC give the same output with 0.5.7 as with 0.5.0. Related: 0.5.0-f021. The example of [#1998](https://github.com/rysana-os/ftlc/issues/1998), a loop that packs comparisons of two arrays, exits 0 at -O3 up to 0.4.28 and 1 from 0.5.0 on; at -O0 it exits 0 on all releases.
- With AVX2, loops over small groups of float or double values with a different operation per member, such as complex products, are now vectorized several groups at once, or with fewer instructions than before. (*read*) `a079`
  - Note: The operations are not reassociated; the test's results are bit-identical to GCC and Clang. The tests of 0.5.0-s45-e03 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- With AVX2, the passes for byte groups and mixed element sizes now also run after a loop was unrolled completely. (*read*) `a080`
  - Note: Read from the source; the reader's test programs show no difference between 0.4.28 and 0.5.0. The last one contains shuffle instructions with 0.5.7.
- When pairs of doubles are combined into vector instructions, a value loaded twice can now be recognized as the same although a store to an object that cannot overlap it lies in between. (*read*) `a081`
  - Note: Read from the source; the test shows no difference. The tests of 0.5.0-s37-e08 that differ from GCC give the same output with 0.5.7 as with 0.5.0.
- On arm64, loops over integers are now vectorized with NEON (arithmetic, comparisons and selections, sums, minimum and maximum, counts, widening and narrowing, byte swap, bit count, constant rotation, high halves of products); before, only loops over float and double were. (*read*, **upstream**; [#800](https://github.com/rysana-os/ftlc/issues/800)†, [#929](https://github.com/rysana-os/ftlc/issues/929)†) `a082`
  - Note: Read from the source; arm64 programs could not be run for this record. Upstream's target page now says that integer and float loops use NEON. Related: 0.5.0-c012 (the generated instructions), 0.5.0-a088.
- On arm64, loops over arrays of 8-bit or 16-bit integers that count elements meeting a condition, or find the smallest or largest element, are now vectorized with NEON by a step of their own. (*read*, **upstream**) `a083`
  - Note: Read from the source; arm64 programs could not be run for this record. A loop with a known count below 32 is left as it is.
- On arm64, more float and double loops are vectorized: absolute value, negation, fused multiply-add, minimum and maximum, arrays visited backwards, and in-order sums that include a division, a square root or an integer conversion. (*read*) `a084`
  - Note: Read from the source; arm64 programs could not be run for this record. Sums keep their order, so results do not change.
- On arm64, loops that mix integers and floating point are now vectorized: int to float or double, float to int, 8- and 16-bit integers to float, and int arithmetic converted to double. (*read*) `a085`
  - Note: Read from the source; arm64 programs could not be run for this record. Double to int is still not taken.
- On arm64, vectorized floating-point loops can process four vectors per turn with neighbouring loads and stores placed next to each other, and use a one-vector loop for the remainder. (*read*) `a086`
  - Note: Read from the source; arm64 programs could not be run for this record. Not done when optimizing for size.
- On arm64, loops over arrays of structures with two or four equal fields (also from up to three arrays at once) are now vectorized. (*read*) `a087`
  - Note: Read from the source; arm64 programs could not be run for this record.
- On arm64, straight-line code is now vectorized: neighbouring stores of 32-bit integers, floats and doubles computed in the same way are combined into vector instructions, which was done only on x86-64 before. (*read*, **upstream**) `a088`
  - Note: Read from the source; arm64 programs could not be run for this record. Upstream's target page names straight-line code on 4 x 32 bits or 2 doubles. Related: 0.5.0-c012 (the generated instructions), 0.5.0-a082.
- On arm64, pairs of doubles in which one is a sum and the other a difference, as in complex multiplication, and pairs read in swapped order are now combined into vector instructions. (*read*) `a089`
  - Note: Read from the source; arm64 programs could not be run for this record.
- On arm64, the pass that keeps memory values in registers during loops now first gives each loop with a single entry a block of its own before it. (*read*) `a093`
  - Note: Read from the source; arm64 programs could not be run for this record. That the change is meant for speed is the reader's guess.
- The compiler's alias analysis, and its analyses of which functions keep or write through their pointer arguments, do less repeated work, which should shorten compile time. (*read*) `a094`
  - Note: Not measured; no change in the results of the analyses was found by reading.
- Passing constant arguments into functions, the inliner's bookkeeping, the search for functions that never return, the search for identical functions, the register passing of structures and the widening of loop counters do less work or run in parallel, which should shorten compile time. (*read*) `a095`
  - Note: Not measured; separate places in the source, joined here because their only effect is on compile time.
- The compiler's internal records for blocks and functions and the register allocator use less memory while compiling. (*read*) `a096`
  - Note: Read from the source; not measured. Related: 0.5.0-d046.

</details>

<details><summary><b>other</b> (3)</summary>

- On Linux, when compiling a small source file, the compiler asks the kernel not to use huge pages for the buffer of its library tokens; on all systems it prepares large buffers in blocks of 2 MB instead of 1 MB. (*read*) `d021`
  - Note: Read from the source; neither time nor memory was measured. The readers gave the areas several-files and other.
- The compiler's records for types, classes, functions, variables, statements and templates are smaller, so that compiling should need less memory. (*read*; [#881](https://github.com/rysana-os/ftlc/issues/881)†) `d046`
  - Note: Read from the source; memory use was not measured. Ten of the entries are the places that use the new records (accessor functions, ThinVec, ListRef and PlainPair in place of Vec and Pair); their readers recorded them as internal, together with small rearrangements that have no visible effect. The readers gave the areas c/front-end, c++/templates and other; other is used because the records serve both languages. Related: 0.5.0-a096 (records of the optimizer and the register allocator).
- When FTLC runs on a processor other than x86-64, it counts characters such as line ends in a source file eight bytes at a time. (*read*) `f033`
  - Note: Read from the source; no time was measured.

</details>

<details><summary><b>preprocessor</b> (9)</summary>

- #embed of a regular file with limit(N) now reads only N bytes instead of the whole file. (**tested**) `d032`
  - Note: The test embeds 4 bytes of a 900 MB file under a limit of 700 MB of address space: 0.4.28 stops with "out of memory", 0.5.0 and GCC build it. Clang stops under this limit too.
- Searching for included files makes fewer file system calls when there are many include folders: after 128 lookups in a folder its names are listed once, and names that are not there are no longer looked up one by one. (*read*) `d033`
  - Note: Read from the source; no time was measured.
- Reading source files and finding their #include directives takes fewer copies and passes: large files, and the headers found in one round, can be read and scanned by several threads, and an #include that names a macro is resolved from a recorded list of #define positions. (*read*) `d034`
  - Note: Three entries on one rework of include_expand.cpp, seen in neighbouring slices (both name the list of #define positions used by IncludePlan::next_define). Read from the source; no time was measured. By the source, the order in which files are added is unchanged.
- A source file in which a backslash-newline splits a token or a comment mark is no longer read to its end before it is read again with the lines joined. (*read*) `d035`
  - Note: Read from the source; no time was measured. The tests give the same results with both releases.
- Reading source text into tokens does less work: the short path now also covers string and character literals, `#`, `%`, long names and numbers with suffixes, common decimal floating-point literals are converted without strtod, and large inputs are read in parallel with reused buffers. (*read*) `d036`
  - Note: Read from the source; no time was measured. A test shows that an unterminated string gives the same message as before. The readers gave the areas preprocessor and other. Related: 0.5.0-d038, which uses positions noted while reading.
- FTLC builds that run on processors other than x86-64, such as the arm64 ones, now also use the short path for splitting source text into tokens: short identifiers and runs of spaces are read 8 characters at a time, with the cache of short names. (*read*) `d037`
  - Note: About the machine the compiler runs on, not the one it generates code for. Read from the source, not run; no time was measured. The readers gave the areas preprocessor and other.
- The last pass over the preprocessed tokens can now go from one token that needs work to the next, using positions noted by the preprocessor, instead of testing every token. (*read*) `d038`
  - Note: Read from the source; no time was measured. Related, for the noting of these positions: 0.5.0-d036, 0.5.0-d039.
- Macro expansion does less work: arguments are passed as views instead of copies, macros without ## and __VA_OPT__ take a shorter path, and runs of tokens that cannot be macros are copied together. (*read*) `d039`
  - Note: Read from the source; no time was measured. A test with fourteen macro uses gives the same output with both releases and GCC. Entry 0.5.0-s20-e28 also names the parallel preprocessing of several files, which is a change of its own. Related: 0.5.0-d015, 0.5.0-d038.
- With -E, sources with many #line directives or line markers are written out with less searching. (*read*) `d040`
  - Note: Read from the source; no time was measured.

</details>

<details><summary><b>several-files</b> (6)</summary>

- When several C files are compiled in one command, their preprocessing can now run on several threads. (*read*, **upstream**; [#218](https://github.com/rysana-os/ftlc/issues/218), [#1155](https://github.com/rysana-os/ftlc/issues/1155)†) `d015`
  - Note: No time was measured for this record. The maintainer's comment on [#218](https://github.com/rysana-os/ftlc/issues/218) says that many C files with a common header now compile in about the same time as the equivalent C++ files. By the source, a file that needs something order-dependent, such as __DATE__, #embed or a #warning, leaves the parallel attempt and is done in the usual order, and C++ files keep the usual order. [#1155](https://github.com/rysana-os/ftlc/issues/1155) reports that the time stays longer when the files have different -I options. Related: 0.5.0-d039, whose entry 0.5.0-s20-e28 names this change too.
- With several source files in one command, the tokens of a file are now used in place the first time the file is read, instead of being copied. (*read*) `d016`
  - Note: Read from the source; no memory use was measured.
- When several C++ files are compiled in one command, the bookkeeping of shared headers takes fewer steps. (*read*) `d017`
  - Note: Read from the source; no time was measured. [#890](https://github.com/rysana-os/ftlc/issues/890), linked to the changes on shared headers, reports a longer reading time in 0.5.0 for programs whose headers are read again more often.
- The tokens of the built-in standard library are stored in a new form that is decoded in one pass, without validity checks for each token of the library embedded in the compiler. (*read*) `d019`
  - Note: Read from the source; no time was measured. A library image named by the debugging variable FTLC_LIBIMAGE is still checked. The part of the image's check value that covers its layout is now computed when FTLC is built. 0.5.0-s16-e05 (internal, build-and-release) describes the writing of the new form. Related: 0.5.0-b031, 0.5.0-f040.
- For a large source file that also uses much of the standard library, the library's tokens are now decoded by several threads. (*read*) `d020`
  - Note: Read from the source; no time was measured.
- In programs that use exceptions, the search for the calls in a function skips operands that cannot hold a call. (*read*) `d022`
  - Note: Compile time only; read from the source, not measured.

</details>

## Changes whose effect could not be told (3)

**c++-library**

- The std::swappable check has an additional rule that accepts a pair when both of its members can be swapped. (*read*) `b029`
  - Note: Two tests give the same answers in both releases; no visible effect was found.

**c++/classes**

- The deferred noexcept-specifier of a member function is kept in a variable of its own while the rest of the declarator is parsed, so that a declarator nested in it cannot replace it. (*read*) `d068`
  - Note: Read from the source; three tests gave the same result with both releases, GCC and Clang.

**diagnostics**

- A function declaration in a block that cannot be read a second time as a function type now gives the error "cannot parse this function declaration". (*read*) `f027`
  - Note: Read from the source; no program that reaches this check was found, and no test was made.

## Internal (12)

<details><summary><b>build-and-release</b> (2)</summary>

- Internal: the version number becomes 0.5.0, a build of FTLC checks that the compiler's built-in, already tokenized copy of its library matches the sources, and some data in that copy is laid out differently. (*read*) `f040`
  - Note: The smaller name table may make the compiler's file a little smaller; that was not measured. Related: 0.5.0-d019 (the storage of the tokens in this copy).
- Comments, step names and one message of the release workflow are reworded, and a switch in the regex plugin is laid out on fewer lines. (*read*) `f043`

</details>

<details><summary><b>c++-library</b> (2)</summary>

- Internal changes without a visible effect: a spelling in variable names of the random distributions, and the layout of a list of macro uses. (*read*) `b100`
- Internal changes without a visible effect: rearranged lines in valarray and complex functions, and strtod's inner function marked as not to be inlined. (*read*) `b101`

</details>

<details><summary><b>c++/constant-evaluation</b> (1)</summary>

- Internal changes of the constant evaluator: string initializers of array members are copied in one step, objects are reached through a direct pointer, and a rounding mode for round() is evaluated. (*read*) `e019`
  - Note: The use of the rounding mode is in the run-time library, in another slice.

</details>

<details><summary><b>codegen-a64</b> (1)</summary>

- Internal changes in the arm64 code generator: machine code is held as 32-bit words, the encoder for logical immediates is rewritten, and analysis tables are read through functions. (*read*) `c041`
  - Note: Joined although they are separate edits, because none has a visible effect.

</details>

<details><summary><b>codegen-wasm</b> (1)</summary>

- The WebAssembly code generator has reformatted case lists and passes a new argument that does not change its result. (*read*) `c060`

</details>

<details><summary><b>codegen-x64</b> (1)</summary>

- Internal changes in the x64 code generator: byte tables of runtime functions are laid out differently with the same bytes, a container type changes, and there are cases for operations that only arm64 generates. (*read*) `c058`

</details>

<details><summary><b>headers-and-os-names</b> (1)</summary>

- The x86 intrinsic macros for mpsadbw and the GFNI affine operations now choose between the instruction and the library function with a condition that is constant in the front end; no visible difference was found. (*read*) `b082`
  - Note: It appears to go with the change of __builtin_constant_p. Related: 0.5.0-a011. In C++, an immediate passed through a function parameter is rejected by both releases, by 0.5.7 and by Clang; GCC accepts it with optimization. In C, both releases and 0.5.7 accept an immediate that is a run-time value, which GCC and Clang reject.

</details>

<details><summary><b>optimizer</b> (2)</summary>

- Internal: the helper code shared by the loop vectorizers moves from vectorize.cpp to a header of its own (loop_driver.h). (*read*) `a098`
- Internal changes of the optimizer without a visible effect: dominator tree and control-flow data are stored differently, lists of calls are kept between passes, module flags and helper functions are added, and dead code is found in one backward pass. (*read*) `a099`

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- Internal changes in the preprocessor and the token passes without a visible effect: fixed names are looked up through a helper (static_name), and some code is laid out differently. (*read*) `d041`
  - Note: The readers gave the areas preprocessor and other.

</details>

## Issues linked by their text alone (26)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#72](https://github.com/rysana-os/ftlc/issues/72) (`c007`), [#224](https://github.com/rysana-os/ftlc/issues/224) (`c001`), [#351](https://github.com/rysana-os/ftlc/issues/351) (`b083`), [#424](https://github.com/rysana-os/ftlc/issues/424) (`b086`), [#428](https://github.com/rysana-os/ftlc/issues/428) (`b085`), [#431](https://github.com/rysana-os/ftlc/issues/431) (`b085`), [#800](https://github.com/rysana-os/ftlc/issues/800) (`a082`), [#851](https://github.com/rysana-os/ftlc/issues/851) (`b026`), [#890](https://github.com/rysana-os/ftlc/issues/890) (`d003`), [#890](https://github.com/rysana-os/ftlc/issues/890) (`d004`), [#890](https://github.com/rysana-os/ftlc/issues/890) (`d005`), [#901](https://github.com/rysana-os/ftlc/issues/901) (`a039`), [#903](https://github.com/rysana-os/ftlc/issues/903) (`a091`), [#929](https://github.com/rysana-os/ftlc/issues/929) (`a082`), [#945](https://github.com/rysana-os/ftlc/issues/945) (`a069`), [#946](https://github.com/rysana-os/ftlc/issues/946) (`a062`), [#1037](https://github.com/rysana-os/ftlc/issues/1037) (`c020`), [#1155](https://github.com/rysana-os/ftlc/issues/1155) (`d015`), [#1568](https://github.com/rysana-os/ftlc/issues/1568) (`a015`).

Closed: [#388](https://github.com/rysana-os/ftlc/issues/388) (`d005`), [#500](https://github.com/rysana-os/ftlc/issues/500) (`a032`), [#562](https://github.com/rysana-os/ftlc/issues/562) (`a066`), [#589](https://github.com/rysana-os/ftlc/issues/589) (`a065`), [#616](https://github.com/rysana-os/ftlc/issues/616) (`a008`), [#881](https://github.com/rysana-os/ftlc/issues/881) (`d046`), [#1019](https://github.com/rysana-os/ftlc/issues/1019) (`a069`), [#1027](https://github.com/rysana-os/ftlc/issues/1027) (`a069`), [#1096](https://github.com/rysana-os/ftlc/issues/1096) (`c021`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.0 on (14):** [#115](https://github.com/rysana-os/ftlc/issues/115), [#181](https://github.com/rysana-os/ftlc/issues/181), [#215](https://github.com/rysana-os/ftlc/issues/215), [#254](https://github.com/rysana-os/ftlc/issues/254), [#258](https://github.com/rysana-os/ftlc/issues/258), [#285](https://github.com/rysana-os/ftlc/issues/285), [#299](https://github.com/rysana-os/ftlc/issues/299), [#305](https://github.com/rysana-os/ftlc/issues/305), [#313](https://github.com/rysana-os/ftlc/issues/313), [#390](https://github.com/rysana-os/ftlc/issues/390), [#613](https://github.com/rysana-os/ftlc/issues/613), [#796](https://github.com/rysana-os/ftlc/issues/796), [#834](https://github.com/rysana-os/ftlc/issues/834), [#871](https://github.com/rysana-os/ftlc/issues/871)

**Worked before and differ from 0.5.0 on (9), each read by hand:**

- [#880](https://github.com/rysana-os/ftlc/issues/880). As expected again from 0.5.1. Only 0.5.0 differs: the program exits 1 and the second command ends with an internal compiler error. Releases up to 0.4.28 and from 0.5.1 on build both and exit 0. This agrees with the report's title and with the maintainer's comment, which names 0.5.1 for the fix. Change: `e054`.
- [#1032](https://github.com/rysana-os/ftlc/issues/1032). As expected again from 0.5.7. The example prints 'invalid=0' up to 0.4.28, 'invalid=1' from 0.5.0 to 0.5.6, and 'invalid=0' again on 0.5.7, where upstream's notes name the issue. The report says the same for the releases it tried (0.4.28, 0.5.3, 0.5.4). Change: `a073`.
- [#1201](https://github.com/rysana-os/ftlc/issues/1201). As expected again from 0.5.7. The example builds up to 0.4.28, shows the reported error from 0.5.0 to 0.5.6, and builds again on 0.5.7. The report (for a64-macos) says 0.4.25 compiles it and 0.5.4 and 0.5.5 do not; the same shows on x64-linux. The issue is open and upstream's notes for 0.5.7 do not name it. Change: `d001`.
- [#1389](https://github.com/rysana-os/ftlc/issues/1389). Still differs on 0.5.9. The example builds up to 0.4.28 and shows the reported error from 0.5.0 to 0.5.7; gcc and clang build it. The report names 0.5.5 and 0.5.6 only; the measurement adds that earlier releases accepted this order of the two calls.
- [#1671](https://github.com/rysana-os/ftlc/issues/1671). Still differs on 0.5.9. The two-file example builds and exits with the expected 1 up to 0.4.28; from 0.5.0 to 0.5.9 it fails with the reported message. The report names 0.5.5 to 0.5.7 as failing, which agrees; gcc and clang build it. Change: `d001`.
- [#1699](https://github.com/rysana-os/ftlc/issues/1699). Still differs on 0.5.9. Reported for a64-linux, and x64-linux shows the same: the example compiles and exits with 0 up to 0.4.28, and from 0.5.0 to 0.5.9 it fails with the reported "use of undeclared identifier 'use'". The report names only 0.5.9; gcc and clang build it. Change: `e049`.
- [#1793](https://github.com/rysana-os/ftlc/issues/1793). Still differs on 0.5.9. The example prints invalid=0, as gcc and clang do, up to 0.4.28, and the reported invalid=1 from 0.5.0 to 0.5.9. The report names 0.5.8 and 0.5.5; the cells place the start at 0.5.0. Change: `a073`.
- [#1937](https://github.com/rysana-os/ftlc/issues/1937). Still differs on 0.5.9. The example compiles and exits with 0 up to 0.4.28; from 0.5.0 to 0.5.9 it fails with the reported "'V<int>::rf' is declared but never defined". The report names only 0.5.9 and also mentions two related forms, which were not run; gcc and clang build the example. Change: `d057`.
- [#1998](https://github.com/rysana-os/ftlc/issues/1998). Still differs on 0.5.9. The byte example exits with the expected 0 at -O3 up to 0.4.28 and with 1 from 0.5.0 to 0.5.9; at -O0 it exits with 0 on every release, as do the gcc and clang builds at both levels. The wrong value quoted in the report comes from its second, 16-bit example, which was not run; the byte example that was run shows the wrong result at -O3 that the report describes. Change: `a078`.

<details><summary>Issues connected with this release that no change above could be linked to (21)</summary>

- [#87](https://github.com/rysana-os/ftlc/issues/87): The maintainer names 0.5.0. The example gives the same result on 0.4.28 and 0.5.0; the change that fits is 0.4.27-c06.
- [#109](https://github.com/rysana-os/ftlc/issues/109): The maintainer names 0.5.0. The example is as expected from 0.4.26 on; the change that fits is 0.4.26-c90.
- [#203](https://github.com/rysana-os/ftlc/issues/203): An open report about memory, so the table's rule does not judge its example. The example compiled and ran up to 0.4.28; from 0.5.0 to 0.5.4 the compiler stops with 'internal compiler error: token stream capacity exceeded'; from 0.5.5 on it compiles again (0.5.5-b005). The message is in the source of both releases; which change of 0.5.0 makes the example reach it was not found.
- [#222](https://github.com/rysana-os/ftlc/issues/222): The maintainer names 0.5.0. The report is about arm64 Linux and has no example that could be run here; the change that fits is 0.4.27-c12.
- [#232](https://github.com/rysana-os/ftlc/issues/232): A report about run time, for which the maintainer names 0.5.0. Nothing was timed for this record, and no reader's entry could be connected with it.
- [#275](https://github.com/rysana-os/ftlc/issues/275): The maintainer names 0.5.0. The example is as expected from 0.4.26 on; the change that fits is 0.4.26-c24.
- [#276](https://github.com/rysana-os/ftlc/issues/276): The maintainer names 0.5.0. The example is as expected from 0.4.26 on; the change that fits is 0.4.26-c42.
- [#456](https://github.com/rysana-os/ftlc/issues/456): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails; the last comment names 0.5.7. Its result is the same on 0.4.28 and 0.5.0; it is as expected from 0.5.7 on (0.5.7-c043).
- [#477](https://github.com/rysana-os/ftlc/issues/477): A report about run time, for which the maintainer names 0.5.0. Nothing was timed for this record, and no reader's entry could be connected with it.
- [#490](https://github.com/rysana-os/ftlc/issues/490): An open report about run time; the maintainer writes that it might be fixed in 0.5.0. Nothing was timed for this record, and the optimizer's editor found no entry that names the report's loops.
- [#525](https://github.com/rysana-os/ftlc/issues/525): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails; the last comment names 0.5.7. Its result is the same on 0.4.28 and 0.5.0; it is as expected from 0.5.7 on (0.5.7-b002).
- [#568](https://github.com/rysana-os/ftlc/issues/568): An open report about run time. The maintainer first named 0.5.0, then reopened the issue and stated that the measured time is unchanged from 0.4.28; no reader's entry could be connected with it.
- [#570](https://github.com/rysana-os/ftlc/issues/570): A report about run time, for which the maintainer names 0.5.0. Nothing was timed for this record, and no reader's entry could be connected with it.
- [#574](https://github.com/rysana-os/ftlc/issues/574): An open report about run time. The maintainer first named 0.5.0, then reopened the issue: the instruction counts are level with GCC, but the time on one family of processors is not. No entry describes the masked loads and stores that the report names.
- [#693](https://github.com/rysana-os/ftlc/issues/693): The maintainer first named 0.5.0, then reopened the issue and stated that the example still fails. Its result is the same on every release, 0.5.7 included.
- [#706](https://github.com/rysana-os/ftlc/issues/706): The maintainer first named 0.5.0, reopened the issue and then named 0.5.5. The example's result is the same on 0.4.28 and 0.5.0; it is as expected from 0.5.5 on (0.5.5-c003).
- [#883](https://github.com/rysana-os/ftlc/issues/883): A report about a64-macos. Its result is marked as changing here only because the program prints addresses; no reader's entry could be connected with it.
- [#902](https://github.com/rysana-os/ftlc/issues/902): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time. The change for [[likely]] on case labels (a029) concerns switch statements on x64, not the loop of the report; the change that fits is 0.5.7-b096.
- [#986](https://github.com/rysana-os/ftlc/issues/986): An open report about run time on a64 and x64. Its result is marked as changing here only because the program prints a measured time; no reader's entry could be connected with it.
- [#1184](https://github.com/rysana-os/ftlc/issues/1184): Open. Up to 0.4.28 the example was rejected with an error message; from 0.5.0 on, 0.5.7 included, the compiler ends with signal 11 on it. GCC and Clang compile it. No reader's entry could be connected with it.
- [#1389](https://github.com/rysana-os/ftlc/issues/1389): Open. The example compiled up to 0.4.28 and is rejected from 0.5.0 on, 0.5.7 included; GCC and Clang compile it. The library's text for ranges::rbegin and ranges::rend is the same in 0.4.28 and 0.5.0, so the cause lies in the compiler; it was not found. A test written for this record shows the same on 0.4.28, 0.5.0, 0.5.6 and 0.5.7; a reduction without the library did not show it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.0), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.0), [difference to 0.4.28](https://github.com/rysana-os/ftlc/compare/0.4.28...0.5.0).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.0/`](../../readings/0.5.0/) (the readers' entries and tests).
