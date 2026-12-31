# FTLC 0.4.25

Released 2026-12-26, after 0.4.24. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 41 |
| of these, shown by a test on the released compilers | 36 |
| read from the source only | 5 |
| also stated by upstream (notes or a closing comment) | 1 |
| Issue examples that behave as expected from this release on | 0 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have only the general bullet, which is linked to nothing, and no issue names this release as the one with its fix: the maintainer's comments that mention 0.4.25 confirm reports that are still open in it. The changes therefore rest on the source difference, the CPU check also on docs/targets/x64-linux.md. The release also documents 23 existing limits and differences from GCC and Clang in docs/differences.md; the source difference shows no change of behaviour for them. docs/build.md now describes the other cross compilers, docs/install.md the install folder and the cache folder.

## Programs that compiled before and are now rejected or warned about (9)

**c++/classes**

- A function that overrides a virtual function of a second or later base class is checked as for the first base: a conflicting return type, a missing noexcept and an override of a final function are errors. (**tested**) `c17`

**c++/constant-evaluation**

- In constant evaluation, storage from new[] released with delete, or from new released with delete[], makes the expression not constant. (**tested**) `c12`
  - Note: Joined from both slices: one part marks the new and delete expressions (alloc_mark), the other records and compares the marks (ConstEval::alloc_call). GCC and Clang also reject the readers' tests.
- In constant evaluation, reading a temporary after the end of its full-expression makes the expression not constant. (**tested**) `c18`
  - Note: Joined from both slices: ConstEval::exec calls end_temps after an expression statement or a declaration, and ConstEval::at reports the later access. GCC and Clang also reject the readers' tests.

**c++/parse**

- Declaring an enumeration again with a different underlying type, or without the underlying type it was first given, is an error. (**tested**) `c11`

**c/front-end**

- Subtracting pointers to different types is now checked: in C it is an error when the pointed-to sizes differ and a warning when they are the same; in C++ the check covers a void* and a pointer to another type. (**tested**) `c20`
  - Note: Summary completed from Parser::binary: in C++ the new check applies only when exactly one of the two is a pointer to void, which counts as size 1. For pointers of the same size in C, GCC and Clang give an error where the new release warns.
- offsetof of a bit-field is an error. (**tested**) `c22`

**diagnostics**

- Integer constants with a suffix in a wrong order or repeated, such as 1uu or 1lul, get a warning. (**tested**) `c09`
  - Note: The warning is shown by a test with -Werror; without it the constants still compile. GCC and Clang reject them.
- -Wformat warns when a pointer to an integer is passed for an integer conversion such as %ld also where the argument is, for example, a C struct member. (**tested**) `c25`

**preprocessor**

- Floating constants with an invalid suffix in C++ (1.0ff) and number-like text such as 0xe+1 are errors. (**tested**) `c10`

## Behaviour that changes (5)

**c++-library**

- Regular expressions with groups nested more than 4096 deep are refused with an error. (**tested**) `c38`
  - Note: Two sides: an expression with a million levels ended the old release's program, as GCC's and Clang's, with a segmentation fault and now throws regex_error; one with 5000 levels, accepted before and by GCC and Clang, is now refused. Upstream's notes do not mention the limit.

**c-library**

- qsort and qsort_r pass only pointers into the array to the comparison function when they sort small runs. (**tested**) `c33`

**codegen-x64**

- In assembly code, fnstsw is accepted without an operand, and an operand other than %ax is an error. (**tested**) `c02`
  - Note: Effect changed from unknown to the main visible one. The second effect goes the other way: another register as the operand, such as %ecx, was accepted before and is now rejected. GCC and Clang agree with the new release on both.

**driver-and-options**

- A response file (@file) that includes itself, or is nested more than 16 deep, is reported as 'too many nested @-files (a loop?)'. (**tested**) `c05`
- The help texts for -fstrict-std, 'ftlc upgrade --force' and, in the 32-bit wasm compiler, the engine requirements are reworded. (**tested**) `c06`
  - Note: Upstream's docs/command-line.md and docs/differences.md of this release describe --force and -fstrict-std in the same way. The wasm text was only read.

## New (4)

**codegen-x64**

- Assembly code can now use the x87 floating-point instructions (fld, fstp, fldpi, fsqrt, faddp, fcomi, fcmov and others) and the %st registers. (**tested**) `c01`
  - Note: Upstream's docs/targets/x64-linux.md still says in this release that inline assembly takes no x87 constraints ('t', 'u'); the change concerns the instructions and register names in the assembly text.
- A program built for x64 Linux now checks at its start that the CPU has the instruction sets it was built for, up to the default's (AVX2), and otherwise prints a message and exits with code 1. (**tested**, **upstream**) `c03`
  - Note: Upstream states the check in docs/targets/x64-linux.md of this release: newer sets such as AVX-512 are not checked, and programs built with -march=x86-64 have no check. The reader's test takes AVX2 out of what CPUID reports; a run on an older CPU was not made. The reader also notes that a program that defines its own __ftl_cpu_gate function does not get the check.

**preprocessor**

- #pragma GCC poison takes effect: a later use of a poisoned name is an error, and poisoning an existing macro gives a warning. (**tested**) `c15`
- _Pragma("GCC error ..."), _Pragma("GCC warning ...") and _Pragma("message(...)") print their message, and the first ends the compile with an error. (**tested**) `c16`
  - Note: A second effect: the error form ends the compile, so a program with it is now rejected. With -Werror, GCC and the new release also reject the warning form, Clang does not.

## Fixes (17)

**c++-library**

- std::string::copy accepts nullptr as its first argument. (**tested**) `c21`
- std::chrono::parse into a sys_time fails for a time with second 60. (**tested**) `c31`
- std::list::reverse is noexcept, and reverse and sort on an empty list no longer create the list's internal node. (**tested**) `c32`
- In a regular expression, a back reference to a group that is still open is refused also when more than 32 groups are open. (**tested**) `c39`

**c++/constant-evaluation**

- Negating, inverting or masking the address of an object converted to an integer is left to run time, where the constant evaluator gave a value that did not match the address. (**tested**) `c19`

**c++/templates**

- A template that takes a static function as its argument is instantiated separately for functions of the same name in different source files. (**tested**) `c23`

**c-library**

- getentropy tries again when a signal interrupts the system call. (**tested**) `c28`
- On ARM64 Linux, the count of physical pages and the guard page of thread stacks follow the system's page size in place of a fixed 4096. (*read*) `c29`
  - Note: Read only: the ARM64 compiler was not run. Issue [#222](https://github.com/rysana-os/ftlc/issues/222), reported on 0.4.25, says that these places already follow the page size and lists others that still use 4096; the maintainer names 0.5.0 for those, so it is not linked here.
- initgroups sets all groups that /etc/group lists for the user, not only the one passed to it. (**tested**) `c30`
- sscanf no longer reads past the end of a format that stops after '%' or a length letter. (**tested**) `c34`
- printf functions return -1 when a precision is too large to be formatted; they returned the count without that number. (**tested**) `c36`
  - Note: GCC and Clang (which use the same C library here) format these numbers and return the full length; upstream's notes do not mention the case. errno is EOVERFLOW in both FTLC releases.
- Writing a line to a terminal opened with fopen reports a failure of the write. (**tested**) `c37`
- A TZ value that names a file which is not a time zone file no longer makes the program read all of it into memory. (**tested**) `c40`

**c/front-end**

- Long double and __float128 constants with a decimal exponent beyond about one million are read with their full exponent. (**tested**) `c08`

**diagnostics**

- Format warnings name the const of a pointed-to type ('const char *' where it was 'char *'). (**tested**) `c24`

**driver-and-options**

- 'ftlc --diff-opt' stops with an error when it cannot create the temporary files for the program's output, and removes its temporary folder when a temporary file cannot be created. (**tested**) `c07`

**linker-and-objects**

- Functions with an assembly name (int f(void) __asm__("name")) can be defined in, and called from, file-level assembly under that name. (**tested**; [#1955](https://github.com/rysana-os/ftlc/issues/1955)) `c13`
  - Note: The example of [#1955](https://github.com/rysana-os/ftlc/issues/1955), where the label is in another file, printed 10 10 up to 0.4.24 (GCC and Clang print 10 4) and is rejected with 'multiple definition' from 0.4.25 to 0.5.6; it builds again from 0.5.7 on (0.5.7-c031).

## Now accepted or no longer warned about (1)

**c/front-end**

- In C, a static_assert declaration is accepted as the first part of a for statement. (**tested**) `c14`

## Speed and memory (3)

**c-library**

- calloc of a block that comes from a fresh chunk of memory is no longer cleared a second time in some cases. (*read*) `c35`

**optimizer**

- The optimizer no longer turns up to five comparisons with one value into a jump table when they lead to more than three different places. (*read*) `c26`
- Recursion of the form 'return x * f(n - 1)', also with &, | and ^, becomes a loop, so deep recursion of this form no longer uses up the stack. (**tested**) `c27`
  - Note: With 50 million levels at -O2 the old release's program ends with a stack overflow, as GCC's does; the new release's and Clang's finish.

## Internal (2)

<details><summary><b>build-and-release</b> (1)</summary>

- The version number is 0.4.25. (*read*) `c41`

</details>

<details><summary><b>codegen-x64</b> (1)</summary>

- The table of CPU extensions used for -march=native is shared with the new CPU check; the detected set follows the same CPUID bits as before. (*read*) `c04`

</details>

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

No issue example behaves as expected from this release on.

<details><summary>Issues connected with this release that no change above could be linked to (20)</summary>

- [#88](https://github.com/rysana-os/ftlc/issues/88): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#99](https://github.com/rysana-os/ftlc/issues/99): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#114](https://github.com/rysana-os/ftlc/issues/114): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#120](https://github.com/rysana-os/ftlc/issues/120): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#130](https://github.com/rysana-os/ftlc/issues/130): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#131](https://github.com/rysana-os/ftlc/issues/131): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#129](https://github.com/rysana-os/ftlc/issues/129): The example's result is the same as on 0.4.24; the maintainer names 0.5.5 as the release with the fix.
- [#132](https://github.com/rysana-os/ftlc/issues/132): A report about memory use when many C files are linked, which the maintainer reproduced on this release; no entry concerns it.
- [#139](https://github.com/rysana-os/ftlc/issues/139): A report about memory use when many C files are linked, which the maintainer reproduced on this release; no entry concerns it.
- [#143](https://github.com/rysana-os/ftlc/issues/143): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#154](https://github.com/rysana-os/ftlc/issues/154): The example's result is the same as on 0.4.24; the maintainer names 0.5.5 as the release with the fix.
- [#158](https://github.com/rysana-os/ftlc/issues/158): The example's result is the same as on 0.4.24; the maintainer names 0.5.5 as the release with the fix.
- [#159](https://github.com/rysana-os/ftlc/issues/159): The example's result is the same as on 0.4.24; the maintainer names 0.5.5 as the release with the fix.
- [#162](https://github.com/rysana-os/ftlc/issues/162): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#165](https://github.com/rysana-os/ftlc/issues/165): No example was run. The maintainer reproduced it on this release and tracks it with the other multi-file issues; no entry concerns it.
- [#168](https://github.com/rysana-os/ftlc/issues/168): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#191](https://github.com/rysana-os/ftlc/issues/191): The maintainer confirmed the report on this release; the example's result is the same as on 0.4.24, and no entry concerns it.
- [#883](https://github.com/rysana-os/ftlc/issues/883): A report about a64-macos. Its result is marked as changing here only because the program prints addresses; no entry concerns it.
- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time. The entry on jump tables is not connected: on x64-linux the example takes about the same time from 0.4.24 to 0.4.28.
- [#1942](https://github.com/rysana-os/ftlc/issues/1942): The example prints an address as its second number, and only that number changes here. The first number is the same on both releases.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.25), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.25), [difference to 0.4.24](https://github.com/rysana-os/ftlc/compare/0.4.24...0.4.25).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.25/`](../../readings/0.4.25/) (the readers' entries and tests).
