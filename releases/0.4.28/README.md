# FTLC 0.4.28

Released 2026-12-27, after 0.4.27. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 20 |
| of these, shown by a test on the released compilers | 13 |
| read from the source only | 7 |
| also stated by upstream (notes or a closing comment) | 0 |
| Issue examples that behave as expected from this release on | 0 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have only the general bullet, which is linked to nothing. No issue could be connected with a change; all changes rest on the source difference.

## Programs that compiled before and are now rejected or warned about (4)

**c++/classes**

- Forming a pointer to member from a bit-field (&S::a) is now rejected with its own error message. (**tested**) `c14`
  - Note: GCC and Clang also reject the reader's test.

**c++/constant-evaluation**

- In constant evaluation, reading a variable whose declaration a switch jumped over is now rejected as reading an uninitialized value. (**tested**) `c13`
  - Note: A related program, where the variable is assigned before it is read, is accepted by both releases and by Clang and rejected by GCC.

**c++/overload-and-lookup**

- In C++, converting a pointer between an unrelated type and std::string or std::vector without a cast is now an error. (**tested**) `c08`
  - Note: GCC and Clang also reject the reader's test.

**codegen-x64**

- Inline assembly with an address that combines %rip and an index register is now rejected. (**tested**) `c01`
  - Note: GCC and Clang also reject such an address. For an address that also names a symbol both releases report an error and only the message differs.

## Behaviour that changes (3)

**c/front-end**

- [[unsequenced]] and [[reproducible]] no longer let the compiler merge calls as the GNU attributes const and pure do. (**tested**) `c05`
  - Note: The reader's test makes the merging visible with a function that has a side effect; the new output is that of GCC and Clang. [[reproducible]] was not tested.

**optimizer**

- A call of a function marked pure or const that may throw is no longer dropped or merged, so its exception is seen. (**tested**) `c16`
  - Note: In the reader's test GCC's program prints the same as the new release; the program built with Clang ends abnormally (exit code 134).

**several-files**

- When several source files are compiled together, const, pure, noreturn and nonnull attributes on a function's declaration count only if the file that defines the function also sees them. (**tested**) `c12`
  - Note: In the reader's test, where one file declares a function const although it counts its calls, the new release prints '1 2'; GCC and Clang print '1 1' like the old release. Upstream's notes do not mention the change.

## Fixes (8)

**c++/classes**

- The packed attribute on a single member of a C++ class, as [[gnu::packed]] or as a leading __attribute__((packed)), now takes effect. (**tested**) `c04`
  - Note: Tested in C++; the code of the [[...]] form is shared with C, where it was not tested.
- Casting a pointer to a class derived from std::string or std::vector to a pointer to that library base now gives the right address when the base is not at the start of the object. (**tested**) `c09`
  - Note: One of three changes that give a std::string or std::vector base class its offset within the derived object; the others are on static_cast to a reference and on pointer comparison.
- static_cast from a std::string or std::vector object to a reference to a class derived from it is now accepted when the library base is not at the start of the object. (**tested**) `c10`
  - Note: One of three changes that give a std::string or std::vector base class its offset within the derived object; the others are on pointer casts and on pointer comparison. When the library base is at the start of the object, both releases reject the reference form, which GCC and Clang accept.

**c++/overload-and-lookup**

- Comparing a pointer to a derived class with a pointer to its std::string or std::vector base is now accepted when the base is not at the start of the object. (**tested**) `c11`
  - Note: One of three changes that give a std::string or std::vector base class its offset within the derived object; the others are on pointer casts and on static_cast to a reference.

**c++/parse**

- Attributes in [[...]] from a namespace FTLC does not implement (such as [[acme::aligned(64)]]), or not valid in the given language or namespace, are now ignored instead of acting like the known attribute of the same name. (**tested**) `c03`
  - Note: Tested in C++; the code is shared with C.

**c/front-end**

- __attribute__((__target__("..."))), the spelling with underscores, is now treated like target("..."). (*read*) `c07`
  - Note: Read from the source; one test ran the same with both releases, the other was inconclusive.

**codegen-x64**

- With AVX enabled but not AVX2, 256-bit all-ones, zero and repeated-value vectors are now built with AVX instructions only. (*read*) `c02`
  - Note: Read from the source; the reader's test was inconclusive. That the old code would stop with an illegal instruction on a processor with AVX but without AVX2 follows from the instruction set and was not observed.

**optimizer**

- [[likely]] and [[unlikely]] are now recognised also when they stand in a list with other attributes. (*read*) `c06`
  - Note: A hint affects only the layout of the generated code; not measured.

## Speed and memory (4)

**build-and-release**

- Loading FTLC's built-in library declarations at the start of a compilation takes fewer steps. (*read*) `c19`
  - Note: Not measured.

**optimizer**

- Optimization of functions with very many branches into one block does less work: blocks with more than 512 predecessors are no longer considered for jump threading. (*read*) `c15`
  - Note: Not measured. The generated code for such blocks can differ.
- Loops are examined with less repeated work when memory values are moved into registers. (*read*) `c17`
  - Note: Not measured.
- Recursive functions returning int that end in the pattern 'if (f(...)) return 1; return 0;' or 'return f(...) != 0;' are now turned into loops, so deep recursion of this form no longer exhausts the stack. (**tested**) `c18`
  - Note: Tested with -O2 and the 'if' form only, at a depth of 20 million calls, where the old release's program ends with a segmentation fault.

## Internal (1)

<details><summary><b>build-and-release</b> (1)</summary>

- The version number is 0.4.28. (*read*) `c20`

</details>

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

No issue example behaves as expected from this release on.

<details><summary>Issues connected with this release that no change above could be linked to (3)</summary>

- [#568](https://github.com/rysana-os/ftlc/issues/568): An open report about run time. A maintainer's comment names 0.4.28 only as the release to which 0.5.1 is compared; the example's result is the same on both releases, and no entry could be connected.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.
- [#986](https://github.com/rysana-os/ftlc/issues/986): An open report about run time on a64 and x64. Its result is marked as changing here only because the program prints a measured time, which varies from run to run; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.28), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.28), [difference to 0.4.27](https://github.com/rysana-os/ftlc/compare/0.4.27...0.4.28).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.28/`](../../readings/0.4.28/) (the readers' entries and tests).
