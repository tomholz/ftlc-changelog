# FTLC 0.4.24

Released 2026-12-26, after 0.4.23. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 72 |
| of these, shown by a test on the released compilers | 57 |
| read from the source only | 15 |
| also stated by upstream (notes or a closing comment) | 46 |
| Issue examples that behave as expected from this release on | 33 |
| Issue examples that worked before and differ from this release on | 5 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have only the general bullet, which is linked to nothing; most changes rest on the source difference together with issues for which the maintainer's comments name 0.4.24. Five issue examples that 0.4.23 compiled are rejected from this release on: [#98](https://github.com/rysana-os/ftlc/issues/98) and [#747](https://github.com/rysana-os/ftlc/issues/747) (ambiguous operator==), [#187](https://github.com/rysana-os/ftlc/issues/187) (initializer_list), [#253](https://github.com/rysana-os/ftlc/issues/253) (several files) and the second example of [#300](https://github.com/rysana-os/ftlc/issues/300) (enumerations in templates). The example of [#1977](https://github.com/rysana-os/ftlc/issues/1977) still compiles, but its result differs from this release on. The example of [#324](https://github.com/rysana-os/ftlc/issues/324), which failed at run time before, is now rejected at compile time. Speed changes were not measured for this record. The release also documents two things that already existed: docs/differences.md now says that a core of the library (std::string, std::vector, std::function, uint32_t, size_t) needs no #include, behaviour that the example of [#34](https://github.com/rysana-os/ftlc/issues/34) shows unchanged from 0.4.22 to 0.4.24, and docs/targets.md now lists the arm64 Linux and macOS executables, which exist since 0.4.23.

## Programs that compiled before and are now rejected or warned about (8)

**c++/classes**

- An error in a default member initializer is now reported even when the initializer is never used. (**tested**) `c38`
  - Note: Templates, nested classes and initializers that name a member are not covered.

**c++/overload-and-lookup**

- A namespace with the name of a variable, function or type already declared in the same scope is now rejected. (**tested**) `c19`
- A comparison is now rejected as ambiguous when two operator== candidates tie and the only other choice is a worse one with exchanged operands. (**tested**; [#98](https://github.com/rysana-os/ftlc/issues/98), [#747](https://github.com/rysana-os/ftlc/issues/747)) `c28`
  - Note: Both examples compiled up to 0.4.23. For [#98](https://github.com/rysana-os/ftlc/issues/98), GCC and Clang accept the code in C++17 mode, which the example asks for, and reject it in C++20 and later; the maintainer states that FTLC compiles every mode as C++23 by design. For [#747](https://github.com/rysana-os/ftlc/issues/747), GCC and Clang accept the code in C++23 mode too, because of the matching operator!=; it compiles again from 0.5.7 on.
- The conversion of a pointer to a non-static member function to an ordinary function pointer without a cast is now rejected. (**tested**) `c35`
- Taking the address of an overloaded static member function for a function pointer type that none of the overloads has is now rejected. (**tested**) `c36`

**c++/templates**

- An integer or floating constant that initializes an enumeration without a cast is now rejected in the instantiation of a function template too. (**tested**; [#300](https://github.com/rysana-os/ftlc/issues/300)) `c13`
  - Note: The second example of [#300](https://github.com/rysana-os/ftlc/issues/300) compiled and ran with 0.4.23 and is rejected with 0.4.24. The cause is older: the type of the template's value parameter was looked up in the class that uses the template, which the first example shows on both releases as a wrong result. The maintainer names 0.5.2 for the fix, and both examples are as expected from there on.

**c-library**

- regcomp now refuses, with REG_BADRPT, a basic regular expression in which * or \{n\} directly follows another repetition, such as a**. (**tested**) `c71`
  - Note: GCC and Clang use the same C library here, so they count as one reference. The C library refuses the same patterns.

**diagnostics**

- Four new warnings are on by default in C++: -Wreorder-init-list (designators not in member order), -Wconstexpr-off-end (a constant evaluation that reaches the end of a function without a value), -Wincomplete-parameter (a function definition with a parameter of incomplete class type) and -Wrange-for-list-decay (a range-based for over a braced list of arrays whose pointers do not convert to the loop variable's class). (**tested**; [#45](https://github.com/rysana-os/ftlc/issues/45)) `c17`
  - Note: The four checks and the table of warnings were read as five entries; they are one addition. Kind: stricter for the program, new as options (the readers used both). GCC reports errors for all four constructs; Clang only warns about the designator order. The issue asks for errors, so its examples still compile with 0.4.24; the record of its third example shows the new warning.

## Behaviour that changes (1)

**codegen-x64**

- On x64, the stack probes of a function with a frame larger than one page now write to each page instead of reading it. (*read*) `c03`
  - Note: Shown in the generated assembly; the reason for the change is not visible in the source difference.

## New (7)

**diagnostics**

- -Winclude now also reports unused includes of <bit>, <charconv>, <expected>, <filesystem>, <format>, <ranges> and <span>. (**tested**, **upstream**; [#66](https://github.com/rysana-os/ftlc/issues/66)) `c05`
  - Note: The issue also asks for <ftl/sha256.h>, which the maintainer's comment names as not covered yet.

**driver-and-options**

- -fpic, -fPIC, -fpie and -fPIE now define __pic__ and __PIC__ (and __pie__ and __PIE__), and a warning says that the option itself has no effect. (**tested**, **upstream**; [#30](https://github.com/rysana-os/ftlc/issues/30)) `c07`
- -fprofile-use now gives a warning when the profile is missing or does not match the program, and says that it is not used; before, it was left out without a message. (**tested**) `c08`
  - Note: Two readers saw the two halves (the driver's message and the result of attach_profile). Only the missing profile was tested.

**headers-and-os-names**

- More operating system constants are defined: SYS_ and __NR_ numbers (getcpu, waitid, pidfd_send_signal, clone, futex), EDQUOT, POLLRDHUP, PR_SET_PTRACER, PR_SET_CHILD_SUBREAPER, WEXITED, WSTOPPED, WNOWAIT, the CLD_ codes, CLONE_VM, CLONE_VFORK, CLONE_PIDFD, RE_DUP_MAX, _SC_GETGR_R_SIZE_MAX, _SC_GETPW_R_SIZE_MAX and _SC_SYMLOOP_MAX. (**tested**, **upstream**; [#31](https://github.com/rysana-os/ftlc/issues/31), [#42](https://github.com/rysana-os/ftlc/issues/42), [#51](https://github.com/rysana-os/ftlc/issues/51)†, [#64](https://github.com/rysana-os/ftlc/issues/64), [#38](https://github.com/rysana-os/ftlc/issues/38) (probable), [#877](https://github.com/rysana-os/ftlc/issues/877)) `c32`
  - Note: Only parts of some issues: [#31](https://github.com/rysana-os/ftlc/issues/31) also asks for P_PID, [#42](https://github.com/rysana-os/ftlc/issues/42) for MMX intrinsics (the maintainer names 0.4.26), [#51](https://github.com/rysana-os/ftlc/issues/51) for functions such as dup3 (0.5.5); the examples of [#42](https://github.com/rysana-os/ftlc/issues/42) and [#51](https://github.com/rysana-os/ftlc/issues/51) are still rejected with 0.4.24. The example of [#877](https://github.com/rysana-os/ftlc/issues/877) compiles from 0.4.24 on, but clone then fails at run time until 0.5.5.
- <sysexits.h> now defines the EX_ exit codes, and <limits.h> defines _POSIX_PIPE_BUF. (**tested**, **upstream**; [#42](https://github.com/rysana-os/ftlc/issues/42), [#51](https://github.com/rysana-os/ftlc/issues/51)†, [#38](https://github.com/rysana-os/ftlc/issues/38)) `c33`
  - Note: The examples of the three issues are still rejected with 0.4.24, for other reasons.
- <elf.h> now declares the type Elf64_Rel for C++ programs. (**tested**) `c61`
  - Note: In a C source the name is unknown with both releases.
- <netinet/in.h> now provides the constants in6addr_any and in6addr_loopback. (**tested**, **upstream**; [#7](https://github.com/rysana-os/ftlc/issues/7)) `c65`
  - Note: The issue was reported for a64-macos; the example changes at 0.4.24 on x64-linux as well.

## Fixes (43)

**c++-library**

- The std::string or std::vector that std::visit returns is now destroyed. (**tested**, **upstream**; [#12](https://github.com/rysana-os/ftlc/issues/12)) `c41`
  - Note: Effect changed from unknown to wrong-code: the reader's tests show no difference, the issue's do (destructors of the elements did not run, and the memory was not freed).
- Library templates such as optional, list, set, unique_lock and back_inserter no longer fail with 'call to addressof is ambiguous' when the element type's namespace has its own addressof template. (**tested**; [#32](https://github.com/rysana-os/ftlc/issues/32)) `c60`
  - Note: The issue has several items; its first example, about reverse_iterator, is unchanged at this release (the maintainer names 0.5.6).
- std::span now accepts a range or span of pointers when only a qualification conversion is needed, for example std::vector<int*> to std::span<const int* const>. (**tested**, **upstream**; [#29](https://github.com/rysana-os/ftlc/issues/29)) `c64`

**c++/classes**

- A class that has a constructor template can now be named by its own name through a derived class (D::M). (**tested**, **upstream**; [#18](https://github.com/rysana-os/ftlc/issues/18) (probable)) `c37`
  - Note: The example of [#18](https://github.com/rysana-os/ftlc/issues/18) needs spdlog, which was not available, so the record of runs shows nothing for it; the maintainer names 0.4.24. The link rests on the source and would need a run to settle.

**c++/overload-and-lookup**

- A qualified type name is now looked up in the scope that its qualifier names: lib::S::T no longer finds a namespace S that is visible at the use, and a program's own strong_ordering, weak_ordering or partial_ordering named with its namespace or class is no longer taken for the one from <compare>. (**tested**, **upstream**; [#46](https://github.com/rysana-os/ftlc/issues/46), [#26](https://github.com/rysana-os/ftlc/issues/26)) `c14`
  - Note: The reader's entry names the ordering types only; the summary is completed from the source difference and issue [#26](https://github.com/rysana-os/ftlc/issues/26). A second visible effect: the first example of [#26](https://github.com/rysana-os/ftlc/issues/26) compiled before and used the wrong type without a message (it printed 4, now 1).
- The trailing return type of a function defined outside its namespace (auto ns::f() -> T) is now looked up in that namespace. (**tested**, **upstream**; [#50](https://github.com/rysana-os/ftlc/issues/50)) `c18`
- A conditional expression with a std::string_view and an object of a class that converts from string_view, but not to it, is now accepted. (**tested**, **upstream**; [#6](https://github.com/rysana-os/ftlc/issues/6)) `c21`
- A program's own nested namespace named std (my::std) can now be used in qualified names. (**tested**, **upstream**; [#24](https://github.com/rysana-os/ftlc/issues/24)) `c31`
  - Note: The example of [#24](https://github.com/rysana-os/ftlc/issues/24) needs Boost, which was not available, so the record of runs shows nothing for it.
- A braced list of arrays, such as string literals, no longer selects an initializer_list constructor whose element class cannot be made from them. (**tested**, **upstream**; [#44](https://github.com/rysana-os/ftlc/issues/44), [#38](https://github.com/rysana-os/ftlc/issues/38), [#187](https://github.com/rysana-os/ftlc/issues/187)) `c39`
  - Note: Two directions at this release: the reader's test and the ArrayRef case are accepted from here on, while L{"abc", 1} of [#187](https://github.com/rysana-os/ftlc/issues/187), whose element class has a deleted constructor template for pointers, began to be rejected; the maintainer names 0.4.26 for that, and the example compiles again there. [#44](https://github.com/rysana-os/ftlc/issues/44) has no example that could be run, and the example of [#38](https://github.com/rysana-os/ftlc/issues/38) is about another case and is unchanged.
- The address of a static noexcept member function that is overloaded with a non-static one now converts to a function pointer type without noexcept. (**tested**, **upstream**; [#61](https://github.com/rysana-os/ftlc/issues/61)) `c42`
- A braced list is no longer counted as fitting an aggregate merely because one of its members is a class; the other members are compared too. (**tested**, **upstream**; [#9](https://github.com/rysana-os/ftlc/issues/9)) `c44`
  - Note: The reader notes a near form, f({K{1}, 5}), that both releases report as ambiguous while GCC and Clang choose an overload.
- Between overloads that differ in const (char * and const char *), an argument converted by a conversion function now selects the one that adds no const. (**tested**, **upstream**; [#17](https://github.com/rysana-os/ftlc/issues/17)) `c45`
- An unqualified call now finds a function of an enclosing namespace when the inner namespace has only a friend function of that name, declared inside a class. (**tested**, **upstream**; [#52](https://github.com/rysana-os/ftlc/issues/52)) `c46`

**c++/parse**

- A template argument of the form struct X<T> is now accepted when >> follows it directly. (**tested**, **upstream**; [#36](https://github.com/rysana-os/ftlc/issues/36)) `c15`
- A static member function template named through an object with explicit template arguments (s.f<int>) can now be used as a value, without a call. (**tested**, **upstream**; [#28](https://github.com/rysana-os/ftlc/issues/28)) `c22`
- A statement that starts with decltype(x):: and a member template with arguments, such as decltype(s)::f<int>(3), is now read as an expression. (**tested**, **upstream**; [#49](https://github.com/rysana-os/ftlc/issues/49)) `c23`
- Declarations of a reference to a pointer or to an array whose type is a member of a class or template (n::U<int>::V *&r) are now accepted in functions, also in a range-based for. (**tested**, **upstream**; [#15](https://github.com/rysana-os/ftlc/issues/15)) `c24`
- In C++, an alignment (alignas or __attribute__((aligned))) after the name of a member that is declared together with its struct or union is now accepted and applies to that member. (**tested**, **upstream**; [#14](https://github.com/rysana-os/ftlc/issues/14), [#1977](https://github.com/rysana-os/ftlc/issues/1977)) `c27`
  - Note: The reader's test uses the attribute, the issue alignas; both change at 0.4.24. The example of [#1977](https://github.com/rysana-os/ftlc/issues/1977), a typedef of an unnamed struct with a smaller alignment after the name, exits 0 up to 0.4.23, as with GCC and Clang, and exits 1 from 0.4.24 on.
- Default arguments of a lambda can now use types and enumerators declared in the enclosing function. (**tested**, **upstream**; [#5](https://github.com/rysana-os/ftlc/issues/5)) `c43`
- An unnamed template parameter whose type ends in the same >> as the parameter list (template <bool B, typename std::enable_if_t<B, int>>) is now accepted. (**tested**, **upstream**; [#55](https://github.com/rysana-os/ftlc/issues/55)) `c48`

**c++/templates**

- An explicit specialization of overloaded, constrained function templates no longer stops the compiler with an internal error. (**tested**, **upstream**; [#13](https://github.com/rysana-os/ftlc/issues/13)) `c20`
  - Note: Effect changed from unknown to crash and the summary written from the issue: the reader found no program with a visible difference, the issue's example is one.
- A variable template can now be declared extern first and defined later in the same file. (**tested**; [#324](https://github.com/rysana-os/ftlc/issues/324)) `c29`
  - Note: Two readers saw the two halves. With the definition in another source file, the example of [#324](https://github.com/rysana-os/ftlc/issues/324) compiled before and stopped at run time (exit code 139); from 0.4.24 on it is rejected with a message, and it is as expected from 0.5.3, the release the maintainer names. Clang accepts the readers' tests; GCC compiles one of them but does not emit the variables.
- In a member function template, a template parameter with the name of a class member now means the template parameter. (**tested**, **upstream**; [#57](https://github.com/rysana-os/ftlc/issues/57)) `c40`
- Partial specializations are now ordered correctly when one of them leaves out template arguments that have defaults. (**tested**; [#72](https://github.com/rysana-os/ftlc/issues/72)) `c47`
  - Note: The issue is a report of many cases; only its main example is this change.

**c-library**

- sysconf now answers 1024 for _SC_GETGR_R_SIZE_MAX and _SC_GETPW_R_SIZE_MAX, and -1 without an error for _SC_SYMLOOP_MAX; before, all three were unknown to it. (**tested**, **upstream**; [#31](https://github.com/rysana-os/ftlc/issues/31) (probable), [#42](https://github.com/rysana-os/ftlc/issues/42) (probable), [#51](https://github.com/rysana-os/ftlc/issues/51)† (probable)) `c66`
  - Note: The names themselves are defined by another change of this release (the header constants).
- regcomp now checks repeat counts itself: a count above 32767 is refused with REG_ESIZE, and \{,n\} in a basic expression means 0 to n. (**tested**, **upstream**; [#63](https://github.com/rysana-os/ftlc/issues/63)) `c67`
  - Note: GCC and Clang use the same C library here, so they count as one reference.
- regcomp now refuses, with REG_ERANGE, bracket ranges that begin or end with a character class or continue another range ([a-c-e]), and with REG_ICASE it compares the ends of a range without regard to case. (**tested**, **upstream**; [#65](https://github.com/rysana-os/ftlc/issues/65)) `c68`
  - Note: GCC and Clang use the same C library here, so they count as one reference.
- The GNU anchors \` and \' in POSIX regular expressions now match the start and the end of the whole text. (**tested**, **upstream**; [#65](https://github.com/rysana-os/ftlc/issues/65)) `c69`
  - Note: GCC and Clang use the same C library here, so they count as one reference.
- In basic regular expressions, \+ and \? at the start of an expression are now ordinary characters, \? after another repetition is applied to it, and * after \<, \>, \b or \B is an ordinary character. (**tested**) `c70`
  - Note: GCC and Clang use the same C library here, so they count as one reference.

**c/front-end**

- In C, an enumeration tag and a typedef name with the same spelling can now name different types in one scope. (**tested**, **upstream**; [#35](https://github.com/rysana-os/ftlc/issues/35)) `c16`
  - Note: The maintainer's comment says that both orders are accepted; the reader ran one order and read the other in the source.
- A vector_size attribute after the declared name is now accepted when another __attribute__ follows it. (**tested**, **upstream**; [#40](https://github.com/rysana-os/ftlc/issues/40)) `c26`
- A call through a function pointer member of a union now reaches the right function when the address was stored through another member (void * or an integer). (**tested**, **upstream**; [#62](https://github.com/rysana-os/ftlc/issues/62)) `c30`

**codegen-x64**

- __builtin_frame_address(0) now returns the function's frame pointer, with the return address stored just above it; before, it returned the stack pointer. (**tested**) `c01`
  - Note: Two readers saw the two halves. The test covers x64-linux; the arm64 code was read only, and WebAssembly still returns the stack pointer.

**diagnostics**

- When a command compiles source files and links object files made by FTLC, warnings about the object files' own sources are no longer given again at the link. (**tested**, **upstream**; [#73](https://github.com/rysana-os/ftlc/issues/73)) `c10`
  - Note: Two readers saw the two halves. Effect: with -Werror the difference decides whether the command succeeds, as in the issue. The readers' kinds differed (behaviour and fix); fix is used because of the issue.
- A -Wperf note about a call that was not inlined now points at the call also when the calling function is declared earlier, far above it or in a header. (*read*, **upstream**; [#67](https://github.com/rysana-os/ftlc/issues/67)) `c51`
  - Note: The reader's test did not produce such a note, and the issue's example was not run for the record.
- -Wpadding now says that a default member initializer refers to other members, and withholds its fix-it, only when the initializer names a member. (**tested**, **upstream**; [#74](https://github.com/rysana-os/ftlc/issues/74)) `c52`

**driver-and-options**

- The JSON written by --facts no longer gives an "at" position when the recorded line does not exist in the named source file, as happened for calls inside FTLC's own library. (*read*, **upstream**; [#68](https://github.com/rysana-os/ftlc/issues/68)) `c04`
  - Note: Kind changed from behaviour to fix: the issue shows that the old position was wrong. The reader's test shows no difference, and the recorded start of the issue's output does not differ between the two releases either; whether the reported line is gone would need a comparison of the whole file.
- ftlc run and ftlc --diff-opt now take object files after the source file as part of the program instead of as arguments of the program. (**tested**, **upstream**; [#75](https://github.com/rysana-os/ftlc/issues/75)) `c11`
  - Note: The reader tested ftlc run; the issue's example shows the change for --diff-opt. Kind changed from new to fix, since --diff-opt and run already took source files there.

**linker-and-objects**

- On Linux, functions and variables from unnamed namespaces, and names that are used more than once or have a number suffix, are now local symbols in an executable's symbol table; before, every symbol was global. (**tested**) `c59`

**optimizer**

- At -O3, a read through *p->a of an array member of a union now sees what was stored through another member; the alias analysis follows such a dereference back to the union. (**tested**, **upstream**; [#11](https://github.com/rysana-os/ftlc/issues/11)) `c55`
  - Note: Effect changed from unknown to wrong-code because of the issue; the reader's test gave the right result with both releases. The entry also names bit-fields, for which no program was found.

**preprocessor**

- __has_builtin now gives 0 for the floating-point classification builtins with a type suffix (__builtin_isnanf and the like) and for __builtin_finite, which FTLC does not have. (**tested**, **upstream**; [#39](https://github.com/rysana-os/ftlc/issues/39)) `c34`
  - Note: Kind and effect changed from behaviour / wrong-code: the issue shows that code which asks first was rejected before. GCC has these builtins and gives 1 for the names tested; Clang gives the same answers as 0.4.24.

**several-files**

- In a build of several source files, directives outside a header's include guard, or in the #else of the guard, now take effect at every include of that header. (**tested**, **upstream**; [#2](https://github.com/rysana-os/ftlc/issues/2), [#253](https://github.com/rysana-os/ftlc/issues/253) (probable)) `c12`
  - Note: The two issues go in opposite directions: the example of [#2](https://github.com/rysana-os/ftlc/issues/2) began to compile at this release, that of [#253](https://github.com/rysana-os/ftlc/issues/253) began to be rejected ('use of undeclared identifier') and stays so up to 0.5.6 (Clang accepts it; it compiles again with 0.5.7). That [#253](https://github.com/rysana-os/ftlc/issues/253) comes from this change was not shown by a run.
- In a program built from C and C++ sources together, a scoped enumeration in the type of a function called through a pointer is no longer treated as its integer type, so such programs compile. (**tested**, **upstream**; [#60](https://github.com/rysana-os/ftlc/issues/60), [#77](https://github.com/rysana-os/ftlc/issues/77) (probable)) `c50`
  - Note: Effect changed from unknown to compile-accepts because of [#60](https://github.com/rysana-os/ftlc/issues/60): the reader found no affected program. [#60](https://github.com/rysana-os/ftlc/issues/60) also asks for Darwin interfaces, which stay open. [#77](https://github.com/rysana-os/ftlc/issues/77) was reported for a64-linux and describes further errors that no entry could be connected with.

## Speed and memory (10)

**c++-library**

- Iterating over a std::filesystem::path no longer splits the whole path into a list first; an iterator holds only its position and the current element. (*read*, **upstream**; [#69](https://github.com/rysana-os/ftlc/issues/69)) `c62`
  - Note: Not measured for this record. An iterator now refers to the path object, so it must not outlive it.
- std::filesystem::is_empty on a directory now stops at the first entry; before, it read the whole directory. (*read*, **upstream**; [#70](https://github.com/rysana-os/ftlc/issues/70)) `c63`
  - Note: The issue's script could not be run for the record.

**c++/classes**

- Access to an extern thread_local variable that the program defines with a constant initializer no longer tests an initialization flag. (*read*) `c25`
  - Note: Shown in the generated assembly; no time was measured.

**codegen-x64**

- On x64, a load or store at a scaled index plus a constant now uses one scaled address instead of a separate shift instruction. (*read*) `c02`
  - Note: Shown in the generated assembly; no time was measured.

**optimizer**

- Small always_inline functions in a group of mutually recursive functions are now inlined at more call sites, within fixed size limits. (*read*) `c53`
  - Note: Read from the source; no program with different code was found.
- Structures made of several SIMD vectors are now copied through vector registers instead of as plain memory. (*read*, **upstream**; [#56](https://github.com/rysana-os/ftlc/issues/56)) `c54`
  - Note: Shown in the generated assembly; not measured for this record. The maintainer's comment gives about 530 ms before and 70 ms after for the issue's example.
- A condition that compares __builtin_expect(...) with 0 using == is now used as a branch hint, with the direction reversed. (*read*) `c56`
  - Note: Read from the source; no program with different code was found.
- A condition with && or || inside __builtin_expect or __builtin_expect_with_probability now branches directly on its parts, without first computing 0 or 1. (*read*) `c57`
  - Note: Shown in the generated assembly; no time was measured.
- Chains of comparisons that become a switch with two targets and a default can now be lowered to tests and branches in the same step as those with one target. (*read*) `c58`
  - Note: Read from the source; no program with different code was found.

**preprocessor**

- Headers with a lone # line before the include guard are now recognized as guarded, so a repeated include need not be read again. (**tested**, **upstream**; [#2](https://github.com/rysana-os/ftlc/issues/2)) `c49`
  - Note: Not measured for this record; the maintainer's comment gives about 3.5 times for the issue's benchmark.

## Internal (3)

<details><summary><b>build-and-release</b> (1)</summary>

- The version number changes from 0.4.23 to 0.4.24. (*read*) `c72`

</details>

<details><summary><b>driver-and-options</b> (1)</summary>

- No visible change: the members of the driver's Options structure are in another order. (*read*) `c06`

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- No visible change: the tables of header constants are built when FTLC itself is compiled instead of at their first use. (*read*) `c09`

</details>

## Issues linked by their text alone (1)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: none.

Closed: [#51](https://github.com/rysana-os/ftlc/issues/51) (`c32`), [#51](https://github.com/rysana-os/ftlc/issues/51) (`c33`), [#51](https://github.com/rysana-os/ftlc/issues/51) (`c66`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.4.24 on (33):** [#2](https://github.com/rysana-os/ftlc/issues/2), [#5](https://github.com/rysana-os/ftlc/issues/5), [#6](https://github.com/rysana-os/ftlc/issues/6), [#7](https://github.com/rysana-os/ftlc/issues/7), [#9](https://github.com/rysana-os/ftlc/issues/9), [#11](https://github.com/rysana-os/ftlc/issues/11), [#12](https://github.com/rysana-os/ftlc/issues/12), [#13](https://github.com/rysana-os/ftlc/issues/13), [#14](https://github.com/rysana-os/ftlc/issues/14), [#15](https://github.com/rysana-os/ftlc/issues/15), [#17](https://github.com/rysana-os/ftlc/issues/17), [#26](https://github.com/rysana-os/ftlc/issues/26), [#28](https://github.com/rysana-os/ftlc/issues/28), [#29](https://github.com/rysana-os/ftlc/issues/29), [#30](https://github.com/rysana-os/ftlc/issues/30), [#31](https://github.com/rysana-os/ftlc/issues/31), [#35](https://github.com/rysana-os/ftlc/issues/35), [#36](https://github.com/rysana-os/ftlc/issues/36), [#39](https://github.com/rysana-os/ftlc/issues/39), [#40](https://github.com/rysana-os/ftlc/issues/40), [#46](https://github.com/rysana-os/ftlc/issues/46), [#49](https://github.com/rysana-os/ftlc/issues/49), [#50](https://github.com/rysana-os/ftlc/issues/50), [#52](https://github.com/rysana-os/ftlc/issues/52), [#55](https://github.com/rysana-os/ftlc/issues/55), [#57](https://github.com/rysana-os/ftlc/issues/57), [#60](https://github.com/rysana-os/ftlc/issues/60), [#61](https://github.com/rysana-os/ftlc/issues/61), [#62](https://github.com/rysana-os/ftlc/issues/62), [#63](https://github.com/rysana-os/ftlc/issues/63), [#64](https://github.com/rysana-os/ftlc/issues/64), [#65](https://github.com/rysana-os/ftlc/issues/65), [#72](https://github.com/rysana-os/ftlc/issues/72)

**Worked before and differ from 0.4.24 on (5), each read by hand:**

- [#98](https://github.com/rysana-os/ftlc/issues/98). Still differs on 0.5.9. 0.4.22 and 0.4.23 compile the example with -std=gnu++17; from 0.4.24 on the comparison is reported as ambiguous. The issue was opened on 0.4.24 and closed as by design (C++23 rules in every mode, where gcc and clang reject it too). The reference here is gcc and clang in gnu++17 mode, as the reporter asked. Change: `c28`.
- [#187](https://github.com/rysana-os/ftlc/issues/187). As expected again from 0.4.26. The example compiles and exits 0 on 0.4.22 and 0.4.23, fails to compile with the reported message on 0.4.24 and 0.4.25, and is as expected again from 0.4.26, the release the maintainer's comment names for the fix. The report was made on 0.4.24. Change: `c39`.
- [#253](https://github.com/rysana-os/ftlc/issues/253). As expected again from 0.5.7. The three-file example builds on 0.4.22 and 0.4.23, fails with the reported message from 0.4.24 to 0.5.6, and builds again on 0.5.7. Reported for a64-macos on 0.4.25; the same shows on x64-linux. The issue is open. Change: `c12`.
- [#747](https://github.com/rysana-os/ftlc/issues/747). As expected again from 0.5.7. The example compiles on 0.4.22 and 0.4.23, is reported as ambiguous from 0.4.24 to 0.5.6, and compiles again on 0.5.7, where upstream's notes name the issue. Reported on 0.4.28 for a64-macos; the same shows on x64-linux. gcc and clang accept it. Change: `c28`.
- [#1977](https://github.com/rysana-os/ftlc/issues/1977). Still differs on 0.5.9. The example exits with 0 on 0.4.22 and 0.4.23 and with the reported 1 from 0.4.24 to 0.5.9. The exit code covers two sizes at once, the unnamed and the named struct, and does not tell which one is off; the report says for 0.5.9 that it is the unnamed one. Change: `c27`.

<details><summary>Issues connected with this release that no change above could be linked to (1)</summary>

- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.24), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.24), [difference to 0.4.23](https://github.com/rysana-os/ftlc/compare/0.4.23...0.4.24).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.24/`](../../readings/0.4.24/) (the readers' entries and tests).
