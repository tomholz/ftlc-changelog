# FTLC 0.4.26

Released 2026-12-27, after 0.4.25. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 104 |
| of these, shown by a test on the released compilers | 80 |
| read from the source only | 24 |
| also stated by upstream (notes or a closing comment) | 45 |
| Issue examples that behave as expected from this release on | 55 |
| Issue examples that worked before and differ from this release on | 2 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have only the general bullet, which is linked to nothing. The changes rest on the source difference, on issues that the maintainer closed as fixed in 0.4.26, and on two changed statements in docs/differences.md (scanf, and name resolution by getaddrinfo). Four issues that were filed later describe behaviour that starts at this release: [#705](https://github.com/rysana-os/ftlc/issues/705) (--embed-directory with several objects), [#724](https://github.com/rysana-os/ftlc/issues/724) (scanf with '0x'), [#1450](https://github.com/rysana-os/ftlc/issues/1450) (typeof_unqual of an atomic type, shown by _Generic) and [#2002](https://github.com/rysana-os/ftlc/issues/2002) (an atomic structure with a lowered alignment). For [#252](https://github.com/rysana-os/ftlc/issues/252), [#275](https://github.com/rysana-os/ftlc/issues/275) and [#276](https://github.com/rysana-os/ftlc/issues/276) the examples are accepted from this release; the maintainer names 0.5.0 for the last two. Speed and memory changes were not measured, and changes for macOS and Windows were not run.

## Programs that compiled before and are now rejected or warned about (2)

**diagnostics**

- -Wfunction-pointer-cast now also warns when a function pointer held in a variable or parameter, not only a function named in the cast, is cast to a type through which a call would not reach the function. (**tested**) `c43`
  - Note: Joined: one entry records the casts, the other checks them at the end of the program.
- The warning on uninitialized variables now also finds a variable used in a call whose class result is passed by reference to another function (`use(mk(x))`). (**tested**) `c81`

## Behaviour that changes (2)

**diagnostics**

- When a member function has only `&` overloads that fit and the `&&` one is deleted, a call on an rvalue now reports the call of the deleted function instead of a missing ref-qualifier match. (**tested**) `c67`

**driver-and-options**

- -nostdlib++ is reported as not supported, with the reason, instead of as an unrecognized option. (**tested**) `c13`

## New (12)

**c-library**

- The functions scandir, alphasort and versionsort of <dirent.h> are now available. (**tested**; [#102](https://github.com/rysana-os/ftlc/issues/102)) `c101`
  - Note: [#102](https://github.com/rysana-os/ftlc/issues/102) has two more parts: RTLD_NEXT, which is a change of its own at this release, and the xattr functions, whose example is still rejected (the maintainer names 0.5.5).

**codegen-x64**

- Inline assembly accepts the privileged x64 instructions cli, sti, swapgs, wrmsr, rdmsr, rdpmc, invd, wbinvd, clts, iretq, lgdt, lidt, sgdt, sidt, invlpg, ltr, lldt, str, sldt, lmsw and smsw. (**tested**; [#85](https://github.com/rysana-os/ftlc/issues/85)) `c01`
  - Note: The maintainer's comment on [#85](https://github.com/rysana-os/ftlc/issues/85) calls this a partial fix: moves to and from control registers are still missing in 0.4.26.

**driver-and-options**

- The option --embed-dir=<dir> (also --embed-directory) adds a search folder for #embed. (**tested**; [#705](https://github.com/rysana-os/ftlc/issues/705), [#522](https://github.com/rysana-os/ftlc/issues/522)) `c11`
  - Note: Both issues report how the option behaves, not its absence. [#705](https://github.com/rysana-os/ftlc/issues/705): from this release the example prints '65 65' and '66 66', the reported result (GCC prints '65 66' twice). [#522](https://github.com/rysana-os/ftlc/issues/522) (a cached result after a new file appears): the recorded run prints 'missing', '66', '65' at this release, which is the result the report expects, so the reported behaviour is not shown by that run.

**headers-and-os-names**

- RTLD_NEXT is available from <dlfcn.h>. (**tested**; [#102](https://github.com/rysana-os/ftlc/issues/102)) `c39`
  - Note: [#102](https://github.com/rysana-os/ftlc/issues/102) has two more parts: scandir, which is a change of its own at this release, and the xattr functions, whose example is still rejected (the maintainer names 0.5.5).
- The headers <linux/perf_event.h>, <asm/unistd.h> and <sys/personality.h> are now available, with struct perf_event_attr, the PERF_ constants, the function personality, system call numbers and the kernel integer types such as __u8 and __u32. (**tested**; [#101](https://github.com/rysana-os/ftlc/issues/101)) `c45`
  - Note: Joined: the header names and constants are in one slice, the structure and the function in another. The maintainer's comments on [#101](https://github.com/rysana-os/ftlc/issues/101) name <linux/types.h> for 0.5.5; the example that uses it already changes at 0.4.26. The input and hidraw examples of [#101](https://github.com/rysana-os/ftlc/issues/101) are still rejected at this release.
- More names of system headers are available: TIOCSCTTY, the LC_*_MASK constants, MADV_DONTFORK, MADV_DOFORK, PROT_GROWSDOWN, PROT_GROWSUP, PF_NETLINK, PF_PACKET, SOL_IP, SOL_TCP, SOL_UDP and SOL_IPV6. (**tested**, **upstream**; [#110](https://github.com/rysana-os/ftlc/issues/110), [#172](https://github.com/rysana-os/ftlc/issues/172), [#136](https://github.com/rysana-os/ftlc/issues/136)) `c46`
  - Note: The second part of [#136](https://github.com/rysana-os/ftlc/issues/136), the size of sun_path on macOS, is not in the difference: the array has 108 bytes in the source of both releases, while the maintainer names 0.4.26 for the issue. The macOS result was not run.
- <sys/ioctl.h> provides the macros _IO, _IOR, _IOW, _IOWR, _IOC and the _IOC_* helpers. (**tested**; [#101](https://github.com/rysana-os/ftlc/issues/101)) `c47`
  - Note: The maintainer's comment confirms this part for 0.4.26 and names 0.5.5 for the whole issue; its input and hidraw examples are still rejected at this release.
- <link.h> now provides a complete struct dl_phdr_info and the function dl_iterate_phdr. (**tested**, **upstream**; [#174](https://github.com/rysana-os/ftlc/issues/174)) `c88`
- Many masked AVX-512VL, BW and DQ intrinsics for 128-bit and 256-bit vectors are now available, such as _mm256_mask_add_pd, _mm_maskz_div_ps, _mm256_maskz_loadu_ps and _mm256_maskz_cvttps_epi32, together with the masked aligned loads and stores of _mm512 doubles. (**tested**) `c89`
- The AVX-512VL approximations _mm_rcp14_ps, _mm256_rcp14_ps, _mm_rsqrt14_ps, _mm256_rsqrt14_ps, their pd forms and their _mask_ and _maskz_ forms are now available. (**tested**; [#109](https://github.com/rysana-os/ftlc/issues/109)) `c90`
  - Note: The maintainer names 0.5.0 in the closing comment and 0.4.26 for these names in an earlier one; the example changes at 0.4.26.
- The AVX-512 intrinsics _mm512_set4_ps, _mm512_set4_pd, _mm512_setr4_ps, _mm512_setr4_pd, _mm512_setr4_epi32, _mm512_setr4_epi64, _mm512_setzero and _mm512_undefined are now available. (**tested**) `c91`
- More MMX and SSE intrinsics on __m64 are now available: conversions such as _mm_cvtps_pi32, _mm_cvtpi32_ps, _mm_cvtps_pi16 and _mm_cvtpi16_ps, shifts by a vector count such as _mm_sll_pi16, and _m_to_int. (**tested**, **upstream**; [#166](https://github.com/rysana-os/ftlc/issues/166), [#42](https://github.com/rysana-os/ftlc/issues/42)) `c92`
  - Note: The maintainer names 0.4.24 for most of [#42](https://github.com/rysana-os/ftlc/issues/42) and 0.4.26 for these intrinsics; the example is accepted from 0.4.26.

## Fixes (64)

<details><summary><b>c++-library</b> (1)</summary>

- std::unique_ptr<T, D> can now be constructed or assigned from a std::unique_ptr<T> with the default deleter when D can be made from it. (**tested**, **upstream**; [#140](https://github.com/rysana-os/ftlc/issues/140)) `c95`
  - Note: Kind and effect changed from internal / none-visible: the issue's example is rejected by 0.4.25 and accepted by 0.4.26. The reader's test used custom deleters only and showed no difference.

</details>

<details><summary><b>c++/classes</b> (8)</summary>

- A designated initializer of the form .member{...} is direct initialization and may use an explicit constructor. (**tested**, **upstream**; [#201](https://github.com/rysana-os/ftlc/issues/201)) `c14`
- In a class, enumerators used inside their own enumerator list have the type of their initializer, and the enumeration type only after the closing brace. (**tested**, **upstream**; [#105](https://github.com/rysana-os/ftlc/issues/105)) `c23`
  - Note: In the issue's example the difference decides whether a static assertion holds, so the program is rejected by 0.4.25 and accepted by 0.4.26; the reader's test shows it in the output of a built program.
- A static data member of an aggregate class can now be initialized with braces that initialize its base class, in the class or in an out-of-class definition, and an out-of-class definition may use a parenthesized list of values. (**tested**, **upstream**; [#107](https://github.com/rysana-os/ftlc/issues/107), [#192](https://github.com/rysana-os/ftlc/issues/192)) `c28`
  - Note: Joined: one slice has the initialization inside the class, the other the out-of-class definition.
- An aggregate can be initialized with a parenthesized brace list for its first member, as in O o({1, 2, 3}). (**tested**, **upstream**; [#185](https://github.com/rysana-os/ftlc/issues/185)) `c50`
- A class or enumeration defined in a member declaration after a specifier such as `static` or `mutable` (`static struct In { ... } x;`) is now a member of the enclosing class instead of a name in the surrounding scope. (**tested**, **upstream**; [#86](https://github.com/rysana-os/ftlc/issues/86)) `c55`
  - Note: The old release's message differs: 'no type named' in the issue's example, a redefinition in the reader's test. The enumeration half was not shown separately.
- The compiler-generated move constructor of a class now moves the members also when it was first used for a const object; before, it copied them, or was rejected for members that can only be moved. (**tested**, **upstream**; [#141](https://github.com/rysana-os/ftlc/issues/141)) `c57`
  - Note: Kind and effect changed from unknown: the first example of the issue gives a different result with 0.4.26, and the second, rejected before, is accepted. The reader's two programs showed no difference.
- A constructor can delegate to another constructor of its class when a base class has the same name in another namespace (`struct A : n::A { A() : A(3, 4) {} ... };`). (**tested**, **upstream**; [#176](https://github.com/rysana-os/ftlc/issues/176)) `c58`
- A call through a pointer to member function, or through a cast pointer to a static member function, now reaches its target when the program also casts function pointers of a corresponding signature; before, the call did nothing and returned 0. (**tested**, **upstream**; [#123](https://github.com/rysana-os/ftlc/issues/123), [#124](https://github.com/rysana-os/ftlc/issues/124), [#157](https://github.com/rysana-os/ftlc/issues/157), [#217](https://github.com/rysana-os/ftlc/issues/217) (probable)) `c62`
  - Note: In the example of [#124](https://github.com/rysana-os/ftlc/issues/124) the old release rejected the program instead ('too few arguments to function call'). For static member functions the reader's test showed no difference, while the example of [#157](https://github.com/rysana-os/ftlc/issues/157) changes at this release. [#217](https://github.com/rysana-os/ftlc/issues/217) is open and has a second example (a renamed member read in the C file) that is not part of the recorded run.

</details>

<details><summary><b>c++/overload-and-lookup</b> (11)</summary>

- std::string += object uses a user-defined operator+= that takes the object through a conversion, when the object itself cannot be used as a string. (**tested**, **upstream**; [#164](https://github.com/rysana-os/ftlc/issues/164)) `c31`
- <=> between two built-in numbers held as classes by the compiler, such as __int128 or __bf16, no longer considers user-defined operator<=> functions. (**tested**, **upstream**; [#108](https://github.com/rysana-os/ftlc/issues/108)) `c33`
  - Note: In the issue's example the comparison was rejected as ambiguous; in the reader's test a user-defined template was called instead. The size of the ordering type (4 in FTLC, 1 with GCC and Clang) is independent of this change.
- __builtin_fmin and __builtin_fmax are now accepted inside a namespace or class that has its own fmin and fmax when <cmath> is included. (**tested**, **upstream**; [#171](https://github.com/rysana-os/ftlc/issues/171)) `c36`
  - Note: Kind and effect changed from unknown, and the summary from the reader's '::fmin and ::fmax': the source shows that the condition concerns the __builtin_ names. The reader's programs used ::fmin and showed no difference.
- An unqualified call with the name of a <cmath> function now also finds a function in the namespace of a library class argument, so abs of a std::chrono::duration is accepted with <cmath> included. (**tested**, **upstream**; [#112](https://github.com/rysana-os/ftlc/issues/112)) `c37`
  - Note: Effect changed from unknown: the issue's example is rejected by 0.4.25 and accepted by 0.4.26. The reader's std::chrono, std::complex and std::valarray programs behaved the same with both releases; the one that is kept declares an abs of its own.
- When function templates are ordered by specialization, only the parameters for which the call has arguments now count, so overloads that differ in parameters with default arguments are no longer ambiguous. (**tested**, **upstream**; [#106](https://github.com/rysana-os/ftlc/issues/106)) `c53`
  - Note: Joined: the two slices have the declarations and the bodies of one change.
- List initialization chooses between an `initializer_list` constructor and the other constructors more exactly: braced elements that no constructor of the element class takes rule the list constructor out, string literals count as const lvalue arrays, and `{}` is accepted for an element class whose constructor takes an `initializer_list` and otherwise defaulted parameters. (**tested**, **upstream**; [#113](https://github.com/rysana-os/ftlc/issues/113), [#187](https://github.com/rysana-os/ftlc/issues/187), [#196](https://github.com/rysana-os/ftlc/issues/196)) `c56`
  - Note: The maintainer's comment on [#113](https://github.com/rysana-os/ftlc/issues/113) calls it partly fixed: the std::map / std::pair form is still rejected in 0.4.26.
- A user-defined binary operator with one `__int128` operand and one enumeration operand is now called; before, built-in 128-bit arithmetic was used. (**tested**, **upstream**; [#153](https://github.com/rysana-os/ftlc/issues/153)) `c59`
- Assigning an rvalue to a class that has a template operator=(T&&) and no implicit move assignment, for example because it declares a destructor or a copy constructor, now calls the template. (**tested**, **upstream**; [#189](https://github.com/rysana-os/ftlc/issues/189)) `c60`
  - Note: The reader's test has a user-declared copy constructor, the issue a user-declared destructor.
- A converting constructor template whose first parameter does not depend on the template parameters no longer makes a class a candidate for arguments that do not convert to that parameter. (**tested**, **upstream**; [#160](https://github.com/rysana-os/ftlc/issues/160)) `c65`
  - Note: The issue's example was rejected as ambiguous, the reader's test with a failed conversion.
- A braced list with a single std::vector, {v}, is now an exact match for a parameter of that vector type. (**tested**, **upstream**; [#177](https://github.com/rysana-os/ftlc/issues/177)) `c66`
  - Note: The issue's example was rejected by 0.4.25; in the reader's test another overload was called.
- A member reached through '->' of a library class such as std::optional now counts as an lvalue when a '&' or '&&' member function is chosen, so *v->front().id is accepted. (**tested**, **upstream**; [#186](https://github.com/rysana-os/ftlc/issues/186)) `c68`
  - Note: Kind and effect changed from unknown: the issue's example is rejected by 0.4.25 and accepted by 0.4.26. The reader's three programs used comma expressions written in the source and showed no difference.

</details>

<details><summary><b>c++/parse</b> (7)</summary>

- Out-of-class definitions may repeat a class name in the qualified name (A::A::B::f), which names the same class. (**tested**, **upstream**; [#194](https://github.com/rysana-os/ftlc/issues/194)) `c20`
  - Note: The old release's message differs with the form: a missing default constructor in the issue's example, a missing ';' in the reader's test.
- An enumeration inherited from a base class can now be named through the derived class after 'enum' at namespace scope, as in the return type 'enum A::Type A::f()'. (**tested**, **upstream**; [#104](https://github.com/rysana-os/ftlc/issues/104)) `c21`
  - Note: Kind changed from looser: GCC and Clang accept the issue's example. The reader's test shows another effect of the same code, an out-of-class definition 'enum class Der::Kind : int {...}' of an enumeration declared in the base; GCC accepts it and Clang rejects it.
- At namespace scope, a function or variable whose name in parentheses is also the name of a type, as in int (foo)(int x), can be declared. (**tested**; [#275](https://github.com/rysana-os/ftlc/issues/275)) `c24`
  - Note: The maintainer names 0.5.0 for [#275](https://github.com/rysana-os/ftlc/issues/275); the issue's example already changes at 0.4.26. A comment on the issue says that the same form inside a class or function was still rejected by 0.4.26. The reader notes that two pairs of parentheses, int ((bar)(int)), are also still rejected.
- 'using S::enumerator;' for an enumerator of a class is accepted at namespace and block scope. (**tested**, **upstream**; [#195](https://github.com/rysana-os/ftlc/issues/195)) `c25`
- A specialization of another class's member function template can be declared a friend, as in friend int X::peek<Y>(const Y&). (**tested**, **upstream**; [#111](https://github.com/rysana-os/ftlc/issues/111)) `c51`
- `&S::g<int>()`, the address of what a static member function template returns, is now accepted. (**tested**, **upstream**; [#126](https://github.com/rysana-os/ftlc/issues/126)) `c61`
  - Note: The old release's message depends on the form and differs between the issue and the reader's test.
- A `std::` name followed by template arguments is no longer read as a concept because the program has a concept of the same name in its own namespace. (**tested**, **upstream**; [#170](https://github.com/rysana-os/ftlc/issues/170)) `c77`

</details>

<details><summary><b>c++/templates</b> (15)</summary>

- A dependent decltype(...) nested up to four template argument lists deep before '::' is no longer evaluated while the template is read, so such SFINAE conditions in partial specializations are accepted. (**tested**, **upstream**; [#178](https://github.com/rysana-os/ftlc/issues/178)) `c17`
  - Note: Effect changed from unknown: the issue's example is rejected by 0.4.25 and accepted by 0.4.26. The reader's own three programs showed no difference.
- In a template, a function call used as a template argument is treated as dependent when one of its arguments is a dependent value. (*read*) `c38`
- A member template inherited by an outer class can be named without qualification in a nested class. (**tested**, **upstream**; [#95](https://github.com/rysana-os/ftlc/issues/95)) `c44`
- A variable template used inside a class no longer finds names of that class or its bases when it is instantiated. (**tested**, **upstream**; [#167](https://github.com/rysana-os/ftlc/issues/167)) `c52`
  - Note: The reader reports that a form with a member of the class itself, instead of its base, still found the member in both releases; the issue's example, with a constant of the class itself, does change at 0.4.26. The issue says that a member template with the same name is a separate case.
- The built-in type traits such as __is_constructible now expand a pattern around a parameter pack, as in __is_constructible(T, A&...). (**tested**; [#200](https://github.com/rysana-os/ftlc/issues/200)) `c54`
  - Note: The example of [#200](https://github.com/rysana-os/ftlc/issues/200) uses std::is_constructible_v in a requires-clause and is rejected by both releases; it is accepted from 0.5.5, the release the maintainer names for the whole issue.
- A conversion function template with a defaulted template parameter before the deduced one (`template <class X = int, class T> operator T*()`) is now used for implicit conversions. (**tested**, **upstream**; [#97](https://github.com/rysana-os/ftlc/issues/97)) `c69`
- A concept in a namespace is now used in 'template <C T>' when a type or class template of the same name exists in an outer namespace or in the standard library. (**tested**, **upstream**; [#147](https://github.com/rysana-os/ftlc/issues/147), [#121](https://github.com/rysana-os/ftlc/issues/121)) `c70`
- An explicit specialization of a member function template now matches the template with the same const and ref-qualifier when several are overloaded. (**tested**) `c71`
- An explicit specialization of a member function template with a trailing parameter pack that its parameters do not determine is now accepted; the pack is taken as empty. (**tested**, **upstream**; [#175](https://github.com/rysana-os/ftlc/issues/175)) `c72`
- Conversion function templates of an explicit specialization of a class template can now be defined outside the class (`template <class U> A<int>::operator U*() const { ... }`). (**tested**) `c73`
- A constrained function template may now be declared more than once before its definition without making calls ambiguous. (**tested**) `c74`
- Enumeration values that come from a pack expansion with a pattern (`f<(E)(1 - (int)es)...>()`) keep their enumeration type as template arguments, so `decltype` of an `auto` parameter gives the enumeration. (**tested**, **upstream**; [#149](https://github.com/rysana-os/ftlc/issues/149)) `c75`
  - Note: In the issue's example the call was rejected by 0.4.25; the reader's test shows the type in the output of a built program.
- A string literal or braced list as template argument (`f<"abc">()`) is now accepted when other overloads of the function template take a type at that position. (**tested**, **upstream**; [#148](https://github.com/rysana-os/ftlc/issues/148)) `c76`
- A new-expression with a dependent type is no longer analysed while a template is read, and an invalid one in a function template's signature removes the template from the choice instead of being an error. (**tested**, **upstream**; [#128](https://github.com/rysana-os/ftlc/issues/128)) `c78`
  - Note: Joined: the old message of the reader's test ('int' to '<template parameter>') comes from analysing the initialization of a dependent type, which entry 0.4.26-s01-e31 removes; that entry's own three programs showed no difference.
- Constructors and static member functions of class templates that are defined outside the class can give their function parameter pack another name than in the class. (**tested**, **upstream**; [#127](https://github.com/rysana-os/ftlc/issues/127)) `c79`
  - Note: The old release's message depends on the use: a pack expansion without a pack in the issue's example, sizeof... of a non-pack in the reader's test.

</details>

<details><summary><b>c-library</b> (2)</summary>

- scanf and its relatives now report a matching failure for a field that only begins a number, such as '1e', '2e+' or '0x' without digits; before, they stored a value and counted a conversion. (**tested**, **upstream**; [#724](https://github.com/rysana-os/ftlc/issues/724)) `c85`
  - Note: Joined: docs/differences.md describes both cases in one line added at this release and states the behaviour as intended, following the C standard where glibc differs. The GCC and Clang runs of this record, with the glibc installed here, give the same result as 0.4.26, so the kind stays fix. [#724](https://github.com/rysana-os/ftlc/issues/724) reports the new result and expects '1 0 / 1 0', which it gives for GCC 12.2 with glibc and which FTLC printed up to 0.4.25; its reporter closed it.
- newlocale now accepts names that start with "C." such as "C.UTF-8", and sets errno to ENOENT when it rejects a name. (**tested**; [#266](https://github.com/rysana-os/ftlc/issues/266)) `c86`

</details>

<details><summary><b>c/front-end</b> (13)</summary>

- In C, side effects in typeof(expression) are evaluated also when the expression's type is a pointer to a variable-length array. (**tested**) `c16`
- In C, _Atomic on a structure of any size now gives an atomic type of its own, and reading, assigning or passing such an object when it is not lock-free is now atomic (through a lock, or the 16-byte atomic operations). (**tested**; [#2002](https://github.com/rysana-os/ftlc/issues/2002)) `c18`
  - Note: Two slices saw the two halves: the type, and the copies. The test of the type uses _Generic, whose matching of atomic types also changes at this release (0.4.26-s02-e13). The test of the copies depends on timing in the old release. The example of [#2002](https://github.com/rysana-os/ftlc/issues/2002), an _Atomic 16-byte structure with a lowered alignment, compiles and exits 0 up to 0.4.25; from 0.4.26 on the compiler stops with an internal error (signal 11).
- In C, a variable declared '_Atomic auto' has an atomic type. (**tested**) `c19`
  - Note: The test uses _Generic, whose matching of atomic types also changes at this release (0.4.26-s02-e13).
- In C, enumeration constants inside the enumerator list have the type C23 gives them (int where the value fits, otherwise the type of the value) instead of the type of the finished enumeration. (**tested**) `c22`
- In C, sizeof on a parameter that points to a variable-length array uses the bound at function entry, also when the bound's variable changes later. (**tested**) `c27`
- An array declared without a bound and then defined with zero elements, or with elements of size zero, has a complete type. (**tested**, **upstream**; [#100](https://github.com/rysana-os/ftlc/issues/100)) `c29`
- In C, a conditional expression between pointers to a variable-length array and to an array of known size has the known-size type. (**tested**) `c32`
- In C, side effects in the array bound of a cast to a pointer to a variable-length array are evaluated. (**tested**) `c34`
- In C, an array or structure member taken from a conditional expression, (c ? x : y).a, belongs to a copy, so writing to it does not change x or y. (**tested**) `c35`
- In C, a later initializer without inner braces for a nested structure keeps the members that were set earlier and are not set again. (**tested**) `c40`
- In C, if, while, do and switch statements are blocks of their own, so a tag or enumerator declared in the condition does not reach the code after the statement. (**tested**) `c41`
- In C, arithmetic on a bit-field of type _BitInt(N) keeps the type _BitInt(N) instead of int. (**tested**) `c49`
- `_Generic` now distinguishes pointers to `_Atomic` types from pointers to the plain type, and pointers to different enumeration types. (**tested**; [#1450](https://github.com/rysana-os/ftlc/issues/1450)) `c63`
  - Note: [#1450](https://github.com/rysana-os/ftlc/issues/1450) began to differ here: its example prints 1 up to 0.4.25 and 0 from 0.4.26, GCC and Clang print 1. The report is about typeof_unqual, which keeps the atomic type; that code is the same in both releases, and before this change _Generic did not show it.

</details>

<details><summary><b>codegen-x64</b> (1)</summary>

- Inline assembly with operands that do not match the instruction, in an inline function or template that is never used, is no longer an error. (**tested**) `c08`

</details>

<details><summary><b>diagnostics</b> (1)</summary>

- `__PRETTY_FUNCTION__` now names the member for a template argument that points to a subobject, for example `(& s.S::a)`; before, it gave `(& s)` or `0`. (**tested**; [#122](https://github.com/rysana-os/ftlc/issues/122)) `c80`
  - Note: The maintainer's comment calls this a partial fix: the third line of the example, a class value that holds such a pointer, still prints 0 in 0.4.26, and 0.5.5 is named for the whole issue. The type is written differently from GCC in both releases, and Clang uses another form.

</details>

<details><summary><b>optimizer</b> (1)</summary>

- Programs built with -fprofile-generate for macOS and Windows now write their profile at exit. (*read*; [#155](https://github.com/rysana-os/ftlc/issues/155)) `c100`
  - Note: Effect changed from unknown: a built program behaves differently. Not run for this record, which has x64-linux only. The maintainer's comment calls [#155](https://github.com/rysana-os/ftlc/issues/155) partly fixed: training on Windows needs more work.

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- A #pragma GCC target between push_options and pop_options no longer defines the feature macros (such as __AVX512F__) for the whole file. (**tested**) `c10`

</details>

<details><summary><b>several-files</b> (3)</summary>

- A function that replaces an earlier gnu_inline or weak definition may now use the same goto labels as that definition; this also holds for weak member functions defined in another file. (**tested**) `c26`
  - Note: Joined: both entries add the same call, forget_labels, where a definition is replaced. Area changed to several-files for the joined change; the gnu_inline case concerns a single C file.
- With several source files, the search for global allocation functions such as operator new and operator delete also finds those that are defined only in another file. (*read*) `c30`
- When C and C++ files are compiled together, a C function and its extern "C" declaration in C++ are now joined also when their parameter types differ, for example a structure declared in a namespace, as long as they are passed in the same way. (**tested**; [#252](https://github.com/rysana-os/ftlc/issues/252), [#276](https://github.com/rysana-os/ftlc/issues/276)) `c42`
  - Note: Joined: one entry records the pairs in declare_func_impl, the other uses them in Parser::run. Effect changed from unknown: the issues' examples are rejected by 0.4.25 and accepted by 0.4.26; the readers' five programs, without a namespace, showed no difference. The maintainer names 0.5.0 for [#276](https://github.com/rysana-os/ftlc/issues/276); its example changes at 0.4.26.

</details>

## Now accepted or no longer warned about (2)

**driver-and-options**

- The options -m[no-]avx256-split-unaligned-load and -m[no-]avx256-split-unaligned-store are accepted and ignored. (**tested**) `c12`

**several-files**

- With several C++ source files, an `extern "C"` function may be declared in one file as returning a pointer or reference to one class and in another file to another class. (**tested**) `c64`

## Speed and memory (20)

**c++-library**

- Naming std::vector<T>::iterator no longer sets up the reverse iterator types and their operators, which reduces overload work in files with many vector types. (*read*, **upstream**; [#93](https://github.com/rysana-os/ftlc/issues/93)) `c15`
  - Note: Kind and effect changed from internal / none-visible: the issue shows the effect on compile time, which the readers could not see from the difference. Not measured for this record. Entry 0.4.26-s03-e23 also contains an unrelated internal change: the bitwise part of fmod is no longer inlined.

**c-library**

- fread of a block at least as large as the stream buffer now reads straight into the caller's memory, with far fewer read system calls. (**tested**, **upstream**; [#134](https://github.com/rysana-os/ftlc/issues/134)) `c87`
  - Note: The issue was measured on macOS; the times of its example on x64-linux were not judged.

**codegen-x64**

- The ptest-based intrinsics (_mm_testz_si128, _mm_testc_si128, _mm_testnzc_si128 and their _mm256 forms) now compile to one ptest instruction when the target has SSE4.1 or AVX, and a branch on the result can use its flags directly. (*read*) `c02`
  - Note: Three slices saw parts of one change: the intrinsic and its lowering, the operation in the intermediate code, and the instruction output. The generated assembly shows ptest; the direct use of the flags by a branch was read from the code only.
- When both halves of a 64x64-bit product are computed close together, the low half is taken from the same mul instruction instead of a second imul. (*read*) `c03`
- The SSE4.2 string-compare intrinsics (_mm_cmpistri, _mm_cmpestrm and the related ones) are now generated as single instructions with register operands instead of through inline assembly and memory; with AVX the VEX-coded forms are used. (*read*) `c04`
  - Note: Two slices saw the two halves of this change: the intrinsics and their lowering, and the register handling and instruction output.
- Storing the low 128 bits of a 256-bit vector no longer needs an extra register copy. (*read*) `c05`
- Under register pressure, 64-bit constants that do not fit 32 bits can be recreated at their uses outside loops instead of being kept in a stack slot. (*read*) `c06`
- Inline assembly with vector operands moves these operands with VEX-coded instructions (vmovups, vmovd, vmovq) in functions compiled for AVX. (*read*) `c07`
  - Note: The constant asm_blob_dual, listed under the internal change of 0.4.26-s04-e03, seems to belong to this change.
- Adding or subtracting the result of an unsigned >= or <= comparison uses the carry flag (cmp and sbb/adc) instead of setcc. (*read*) `c09`

**optimizer**

- Vector shifts by a constant count held in a vector now use the immediate form of the instruction in more cases, among them 512-bit vectors and counts that become constant only after a loop is unrolled. (*read*) `c82`
  - Note: Joined: the body of the pass is in one slice, its call in the other. Shown in the generated assembly only.
- A branch that chooses between two or more values is no longer turned into conditional moves when one of the values is a constant that does not fit in 32 bits. (*read*) `c83`
- Larger functions with one remaining call site, in a loop, are now inlined when constant arguments, or constants stored in a local object passed by address, make enough of the function fall away. (*read*) `c84`
- The loop vectorizer now relies on restrict parameters, so loops over them no longer get run-time overlap checks; it also recognises the underlying object of an address with a scaled index added. (*read*) `c93`
- Shifting a sign-extended int left by 32 or more in a 64-bit type no longer emits the sign extension. (*read*) `c94`
- In loops that test a byte or 16-bit value they have just loaded, the second load of the same value, and arithmetic repeated on it, are now removed. (*read*) `c96`
- Jump threading now also handles a decision block at the end of a loop: an incoming path on which the loop is known to continue can go straight back to the loop start. (*read*) `c97`
- A load through a pointer that was chosen between several addresses before a loop can now be moved out of the loop when each of those addresses was already accessed. (*read*) `c98`
- When an int loop index is widened to 64 bits, int values computed from it are now taken from the widened value in more cases, so the same sum is not computed twice. (*read*) `c99`

**other**

- A compiler thread that waits for work now spins once and then sleeps until work arrives, instead of possibly spinning again and again; this lowers processor use while waiting. (*read*) `c102`

**several-files**

- With several source files, a header with a static constant whose value contains '*', such as 4 * 4, is now shared between files, which lowers memory use and compile time. (*read*, **upstream**; [#145](https://github.com/rysana-os/ftlc/issues/145)) `c48`
  - Note: Kind and effect changed from unknown: the issue's measurements show higher memory use and CPU time for such headers. Not measured for this record.

## Internal (2)

<details><summary><b>other</b> (2)</summary>

- Internal: the version number becomes 0.4.26, and a constant that marks an inline assembly text as having two forms is added. (*read*) `c103`
- The documentation now says that getaddrinfo has no DNS on Linux only, and uses the system's resolver on macOS and Windows. (*read*, **upstream**; [#137](https://github.com/rysana-os/ftlc/issues/137)) `c104`
  - Note: Rests on the changed line in docs/differences.md alone; no entry shows a change in the behaviour of getaddrinfo. The second question of the issue, on reusing unchanged C files, is not part of this change.

</details>

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.4.26 on (55):** [#42](https://github.com/rysana-os/ftlc/issues/42), [#85](https://github.com/rysana-os/ftlc/issues/85), [#86](https://github.com/rysana-os/ftlc/issues/86), [#95](https://github.com/rysana-os/ftlc/issues/95), [#97](https://github.com/rysana-os/ftlc/issues/97), [#100](https://github.com/rysana-os/ftlc/issues/100), [#104](https://github.com/rysana-os/ftlc/issues/104), [#105](https://github.com/rysana-os/ftlc/issues/105), [#106](https://github.com/rysana-os/ftlc/issues/106), [#107](https://github.com/rysana-os/ftlc/issues/107), [#108](https://github.com/rysana-os/ftlc/issues/108), [#109](https://github.com/rysana-os/ftlc/issues/109), [#110](https://github.com/rysana-os/ftlc/issues/110), [#111](https://github.com/rysana-os/ftlc/issues/111), [#112](https://github.com/rysana-os/ftlc/issues/112), [#113](https://github.com/rysana-os/ftlc/issues/113), [#121](https://github.com/rysana-os/ftlc/issues/121), [#123](https://github.com/rysana-os/ftlc/issues/123), [#124](https://github.com/rysana-os/ftlc/issues/124), [#126](https://github.com/rysana-os/ftlc/issues/126), [#127](https://github.com/rysana-os/ftlc/issues/127), [#128](https://github.com/rysana-os/ftlc/issues/128), [#140](https://github.com/rysana-os/ftlc/issues/140), [#141](https://github.com/rysana-os/ftlc/issues/141), [#147](https://github.com/rysana-os/ftlc/issues/147), [#148](https://github.com/rysana-os/ftlc/issues/148), [#149](https://github.com/rysana-os/ftlc/issues/149), [#153](https://github.com/rysana-os/ftlc/issues/153), [#157](https://github.com/rysana-os/ftlc/issues/157), [#160](https://github.com/rysana-os/ftlc/issues/160), [#164](https://github.com/rysana-os/ftlc/issues/164), [#166](https://github.com/rysana-os/ftlc/issues/166), [#167](https://github.com/rysana-os/ftlc/issues/167), [#170](https://github.com/rysana-os/ftlc/issues/170), [#171](https://github.com/rysana-os/ftlc/issues/171), [#172](https://github.com/rysana-os/ftlc/issues/172), [#174](https://github.com/rysana-os/ftlc/issues/174), [#175](https://github.com/rysana-os/ftlc/issues/175), [#176](https://github.com/rysana-os/ftlc/issues/176), [#177](https://github.com/rysana-os/ftlc/issues/177), [#178](https://github.com/rysana-os/ftlc/issues/178), [#185](https://github.com/rysana-os/ftlc/issues/185), [#186](https://github.com/rysana-os/ftlc/issues/186), [#187](https://github.com/rysana-os/ftlc/issues/187), [#189](https://github.com/rysana-os/ftlc/issues/189), [#192](https://github.com/rysana-os/ftlc/issues/192), [#194](https://github.com/rysana-os/ftlc/issues/194), [#195](https://github.com/rysana-os/ftlc/issues/195), [#196](https://github.com/rysana-os/ftlc/issues/196), [#201](https://github.com/rysana-os/ftlc/issues/201), [#217](https://github.com/rysana-os/ftlc/issues/217), [#252](https://github.com/rysana-os/ftlc/issues/252), [#266](https://github.com/rysana-os/ftlc/issues/266), [#275](https://github.com/rysana-os/ftlc/issues/275), [#276](https://github.com/rysana-os/ftlc/issues/276)

**Worked before and differ from 0.4.26 on (2), each read by hand:**

- [#1450](https://github.com/rysana-os/ftlc/issues/1450). Still differs on 0.5.9. The example prints 1 up to 0.4.25 and 0 from 0.4.26 to 0.5.7; gcc and clang print 1. The report names 0.5.5 and 0.5.6 only; the measurement adds the release where the output changed. Change: `c63`.
- [#2002](https://github.com/rysana-os/ftlc/issues/2002). Still differs on 0.5.9. The example compiles and exits with 0 on 0.4.22 to 0.4.25; from 0.4.26 to 0.5.9 the compiler stops with the reported internal compiler error (signal 11). gcc builds the example and it exits with 0. clang fails here only at the link step, because the command has no -latomic, which the report says clang needs; the references therefore disagree and the report's expected exit code decides. Change: `c18`.

<details><summary>Issues connected with this release that no change above could be linked to (2)</summary>

- [#882](https://github.com/rysana-os/ftlc/issues/882): A report about the clock on macOS in later releases. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#928](https://github.com/rysana-os/ftlc/issues/928): A report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.4.26), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.4.26), [difference to 0.4.25](https://github.com/rysana-os/ftlc/compare/0.4.25...0.4.26).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.4.26/`](../../readings/0.4.26/) (the readers' entries and tests).
