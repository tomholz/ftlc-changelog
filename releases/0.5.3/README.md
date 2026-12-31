# FTLC 0.5.3

Released 2026-12-28, after 0.5.2. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 54 |
| of these, shown by a test on the released compilers | 48 |
| read from the source only | 6 |
| also stated by upstream (notes or a closing comment) | 52 |
| Issue examples that behave as expected from this release on | 53 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Upstream's notes for this release have one specific bullet, on Linux library names, and one general bullet; the general one is linked to nothing. Most changes rest on the source difference together with issues that the maintainer closed as fixed in 0.5.3. Compile-time changes were not measured for this record.

## Behaviour that changes (1)

**c++-library**

- On macOS, std::chrono::steady_clock::now() now reads the runtime clock number 4 (CLOCK_MONOTONIC_RAW in the numbering of Linux) instead of number 1 (CLOCK_MONOTONIC). (*read*; [#882](https://github.com/rysana-os/ftlc/issues/882)†) `c49`
  - Note: Limited to macOS, not run here. According to the issue's comments, the runtime's timed waits still read the former clock in 0.5.3 and follow in 0.5.5.

## New (6)

**c-library**

- More POSIX and Linux functions are available: renameat, renameat2, fchmodat, mkdirat, mknodat, mknod, preadv, pwritev, splice, vmsplice, sendfile, getresuid, getresgid, sched_getparam, sched_setparam and close_range, and the types struct open_how and __kernel_long_t and its relatives. (**tested**, **upstream**; [#449](https://github.com/rysana-os/ftlc/issues/449), [#455](https://github.com/rysana-os/ftlc/issues/455), [#482](https://github.com/rysana-os/ftlc/issues/482), [#598](https://github.com/rysana-os/ftlc/issues/598), [#600](https://github.com/rysana-os/ftlc/issues/600), [#700](https://github.com/rysana-os/ftlc/issues/700), [#876](https://github.com/rysana-os/ftlc/issues/876)) `c47`
  - Note: Upstream speaks of Linux library names; the reader notes that some of the functions are also there for other targets. The example of [#700](https://github.com/rysana-os/ftlc/issues/700) could not be measured; there the maintainer's comment names 0.5.3.
- posix_spawn_file_actions_addclosefrom_np is now available. (**tested**, **upstream**; [#605](https://github.com/rysana-os/ftlc/issues/605)) `c48`
  - Note: Upstream's bullet 1 does not name this function; it is linked for its words 'and others'.
- nl_langinfo now returns day and month names, AM/PM and the date and time formats, and <langinfo.h> has the item names (ABDAY_1, DAY_1, ABMON_1, MON_1, AM_STR, D_T_FMT and so on). (**tested**, **upstream**; [#700](https://github.com/rysana-os/ftlc/issues/700)) `c54`
  - Note: The example of [#700](https://github.com/rysana-os/ftlc/issues/700) could not be measured; there the maintainer's comment names 0.5.3. Upstream's bullet 1 does not name nl_langinfo; it is linked for its words 'and others'.

**headers-and-os-names**

- Many more constants of the system headers are available: RESOLVE_*, SPLICE_F_*, CLOSE_RANGE_*, S_IREAD/S_IWRITE/S_IEXEC, EREMOTE, EAI_SYSTEM, SI_*, BUS_*, PR_TASK_PERF_EVENTS_*, PIPE_BUF, and the system call numbers for openat2, sched_getaffinity and (x64) arch_prctl. (**tested**, **upstream**; [#450](https://github.com/rysana-os/ftlc/issues/450), [#455](https://github.com/rysana-os/ftlc/issues/455), [#687](https://github.com/rysana-os/ftlc/issues/687), [#700](https://github.com/rysana-os/ftlc/issues/700), [#709](https://github.com/rysana-os/ftlc/issues/709), [#876](https://github.com/rysana-os/ftlc/issues/876)) `c22`
  - Note: PR_TASK_PERF_EVENTS_DISABLE and PR_TASK_PERF_EVENTS_ENABLE are not in the reader's summary; they were added to it from the source difference. The example of [#700](https://github.com/rysana-os/ftlc/issues/700) could not be measured; there the maintainer's comment names 0.5.3.
- <cpuid.h> now defines more feature bits: bit_PCLMULQDQ, bit_GFNI, bit_VAES, bit_VPCLMULQDQ, bit_AVX512VBMI, bit_AVX512VBMI2, bit_AVX512VNNI, bit_AVX512BITALG, bit_AVX512VPOPCNTDQ and bit_LAHF_LM. (**tested**, **upstream**; [#329](https://github.com/rysana-os/ftlc/issues/329)) `c23`
  - Note: The reader notes that GCC's <cpuid.h> does not define bit_PCLMULQDQ and Clang's does.
- The AVX-512 intrinsics _mm512_mask_permutexvar_ps/pd and _mm512_maskz_permutexvar_ps/pd are now available. (**tested**, **upstream**; [#356](https://github.com/rysana-os/ftlc/issues/356)) `c53`
  - Note: The reader's test shows that the names compile, not their results; the machine has no AVX-512.

## Fixes (44)

**build-and-release**

- FTLC's own source can now be built with GCC 14 on aarch64: the spin loops use the 'yield' instruction there, and lambdas in the wasm backend call members through an explicit pointer; the version number is 0.5.3. (*read*, **upstream**; [#223](https://github.com/rysana-os/ftlc/issues/223)) `c01`
  - Note: Kind and effect changed from internal / none-visible: the issue shows that the change matters to people who build FTLC from source with GCC 14 on aarch64. The compiler's output is not affected. No build was made for this record; the maintainer's comment says it was checked by cross-compiling, not on an arm64 host.

**c++-library**

- std::vector<int> v{std::from_range, r} now constructs the vector from the range. (**tested**, **upstream**; [#318](https://github.com/rysana-os/ftlc/issues/318)) `c32`
- std::sqrt now has an overload for long double, so its address can be taken as 'long double (*)(long double)'. (**tested**, **upstream**; [#319](https://github.com/rysana-os/ftlc/issues/319)) `c50`
  - Note: The reader's test takes the function's address; the issue shows a call after 'using std::sqrt;' with <complex> included.
- Library containers and std::stable_sort no longer call a function named 'free' from the namespace of the element type when they release memory. (**tested**, **upstream**; [#230](https://github.com/rysana-os/ftlc/issues/230)) `c51`
  - Note: Where the program's own free is a deleted function, 0.5.2 rejected the program, as in the measured example; where it can be called, it was called, as in the reader's test.
- std::vector::insert now accepts forward iterators that have 'last - first' but no operator[]. (**tested**, **upstream**; [#381](https://github.com/rysana-os/ftlc/issues/381)) `c52`

**c++/classes**

- Static data members and static local variables of a scoped enumeration type or std::byte can now be initialized with braces from an integer, as in 'static std::byte b{7};'. (**tested**, **upstream**; [#873](https://github.com/rysana-os/ftlc/issues/873)) `c10`
- A friend declaration of a class template specialization now looks up its template arguments in the scope of the class that contains it, so 'friend struct Peek<Tag>;' with a nested Tag gives access even if another Tag exists outside. (**tested**, **upstream**; [#380](https://github.com/rysana-os/ftlc/issues/380)) `c17`
- A class defined inside a function can now use a namespace alias declared in that function. (**tested**, **upstream**; [#401](https://github.com/rysana-os/ftlc/issues/401)) `c25`

**c++/constant-evaluation**

- The value of a constexpr variable template declared with 'auto' is now remembered for each set of arguments instead of being evaluated at every use. (**tested**, **upstream**; [#863](https://github.com/rysana-os/ftlc/issues/863)) `c20`
  - Note: Kind and effect changed from speed: with the issue's example 0.5.2 stops with the internal error 'token stream capacity exceeded' and 0.5.3 compiles it. The change also shortens compile time according to the issue's comments; that was not measured for this record.

**c++/overload-and-lookup**

- A member function template brought into a class with a using-declaration is now found in a qualified call with template arguments, as in 'B::f<int>(1)'. (**tested**, **upstream**; [#309](https://github.com/rysana-os/ftlc/issues/309)) `c11`
- Overload resolution now ranks conversions to a class above conversions to its library base class, so for a class derived from one that derives from std::string or std::vector the overload for the nearer base is chosen. (**tested**, **upstream**; [#685](https://github.com/rysana-os/ftlc/issues/685)) `c16`
- Between constructors taking std::initializer_list of different element types, conversions of the elements to a class type now count in the ranking, so S{1, 2} calls the initializer_list<int> constructor also when one for a class constructible from int is declared first. (**tested**, **upstream**; [#365](https://github.com/rysana-os/ftlc/issues/365)) `c26`
- Comparing a class that has a defaulted operator== with a library class such as std::string or std::string_view now also considers other operator== functions. (**tested**, **upstream**; [#317](https://github.com/rysana-os/ftlc/issues/317)) `c27`
  - Note: The reader's test compiled with 0.5.2 and gave another result; the issue's example was rejected as ambiguous. The effect stays wrong-code; compile-accepts holds as well.
- Inside a class, a member function or member template with the same name as a concept is now found ahead of the concept, as in 'ready<char>(3)'. (**tested**, **upstream**; [#312](https://github.com/rysana-os/ftlc/issues/312)) `c44`

**c++/parse**

- The word 'friend' is now accepted after the type or another specifier in a class member declaration, as in 'int friend f(const A&);'. (**tested**, **upstream**; [#874](https://github.com/rysana-os/ftlc/issues/874)) `c04`
- A 'struct S' in a new-expression now refers to the existing class also when a placement argument or a cv-qualifier stands between 'new' and 'struct', as in 'new (p) struct S' or 'new const struct S'. (**tested**, **upstream**; [#378](https://github.com/rysana-os/ftlc/issues/378)) `c05`
  - Note: The reader's test shows the cv-qualified form, the issue the placement form; the summary covers both.
- A variable whose initializer begins with a functional cast of a call or of a parenthesized expression, as in 'T p(float(f(a)), 1)', is now read as a variable rather than as a function declaration. (**tested**, **upstream**; [#688](https://github.com/rysana-os/ftlc/issues/688)) `c07`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from the issue's example, which was rejected before.
- A local pointer-to-member declaration whose class name has template arguments at any position, such as 'int (ns::A<int>::B<char>::*p)', is now recognized as a declaration. (**tested**, **upstream**; [#862](https://github.com/rysana-os/ftlc/issues/862)) `c13`
- A variable of the enclosing function can now be named in decltype inside a lambda that does not capture it in more cases, such as a structured binding or 'decltype(x)::value'. (**tested**, **upstream**; [#306](https://github.com/rysana-os/ftlc/issues/306)) `c29`
  - Note: The reader's test shows a structured binding, the issue 'decltype(x)::value' with a parameter; the summary covers both.
- The return type 'auto&' of a lambda no longer takes over 'const' from the declaration that the lambda initializes, so with 'const auto h = [](int& x) -> auto& { return x; };' the call h(v) can be assigned to. (**tested**, **upstream**; [#303](https://github.com/rysana-os/ftlc/issues/303)) `c30`
- A generic lambda with a default capture that is nested in another lambda now captures 'this' in more cases, also when the enclosing lambda holds it under another name. (**tested**, **upstream**; [#691](https://github.com/rysana-os/ftlc/issues/691)) `c31`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from the issue's example, which was rejected before.

**c++/templates**

- The size in __attribute__((vector_size(...))) may now depend on template parameters in the declaration of a function template. (**tested**, **upstream**; [#146](https://github.com/rysana-os/ftlc/issues/146)) `c03`
  - Note: The reader notes that a form with the attribute between the return type and the name is still rejected in 0.5.3 and accepted by GCC and Clang.
- An explicit instantiation that matches several overloaded function templates now instantiates the more specialized one instead of the first that fits. (**tested**, **upstream**; [#375](https://github.com/rysana-os/ftlc/issues/375)) `c08`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from the issue's example, which was rejected before.
- An expression such as 'V::size()' or 'typename T::type()' that depends on a template parameter is now accepted inside a constant expression in a function template's declaration, for example as an array bound. (**tested**, **upstream**; [#707](https://github.com/rysana-os/ftlc/issues/707)) `c12`
  - Note: The reader describes value-initialization of a dependent type; the issue's example has a dependent static call in an array bound, which takes the same form.
- Definitions outside a class template that repeat the class name, such as 'A<T>::A::f()', are now accepted. (**tested**, **upstream**; [#314](https://github.com/rysana-os/ftlc/issues/314)) `c19`
- Dereferencing and indexing an expression that depends on a template parameter gives a dependent value while a template's declaration is read. (**tested**, **upstream**; [#311](https://github.com/rysana-os/ftlc/issues/311)) `c28`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from the issue's example, which was rejected before. The reader notes that 'K<*T::p>' as a return type is still rejected in 0.5.3 and accepted by GCC and Clang.
- Vector intrinsics whose immediate argument is a constant expression that depends on a template parameter, such as the rounding mode of _mm_cvtps_ph, are now accepted. (**tested**, **upstream**; [#708](https://github.com/rysana-os/ftlc/issues/708)) `c34`
  - Note: The reader found no affected program; kind, effect, area and summary are set from the issue's example. It concerns x64.
- A lambda with its own template parameter list, '[]<class T>(T t) {...}', is now accepted as a template argument in more places. (**tested**, **upstream**; [#711](https://github.com/rysana-os/ftlc/issues/711)) `c35`
- In a templated conversion operator, an explicit object parameter ('this const S& self') is now noticed also when the target type is long, such as std::vector<std::vector<T>>. (*read*; [#347](https://github.com/rysana-os/ftlc/issues/347)†) `c36`
  - Note: The reader's three test programs are rejected by both releases and accepted by GCC and Clang, while the maintainer's comment on [#347](https://github.com/rysana-os/ftlc/issues/347) states the case as fixed in 0.5.3. Both are recorded; whether the example in the issue's comment changes at 0.5.3 needs a run. The measured example of [#347](https://github.com/rysana-os/ftlc/issues/347) is its title case, which changed at 0.5.2. The maintainer then kept the issue open for one more case and closed it after a retest with 0.5.7.
- The parameters of an explicit specialization of a member function are now looked up in the class, so a nested type can be named without qualification. (**tested**, **upstream**; [#308](https://github.com/rysana-os/ftlc/issues/308)) `c38`
- Specializing a std template, as 'std::hash<K>' or inside 'namespace std', now works when the program has a global template or other name that is the same, such as its own 'hash'. (**tested**, **upstream**; [#404](https://github.com/rysana-os/ftlc/issues/404)) `c39`
  - Note: One of the issue's two programs compiled with 0.5.2 and attached the specialization to the program's own template, so wrong-code holds for it as well; the other was rejected.
- std::enable_if no longer requires the class given as its second argument to be complete or completable. (**tested**, **upstream**; [#612](https://github.com/rysana-os/ftlc/issues/612)) `c42`
  - Note: The reader notes a test with an incomplete class that is still rejected in 0.5.3, with another message, and accepted by GCC and Clang.
- The 'auto' parameters of a generic lambda keep their types when a class template is instantiated while the lambda's parameters are read. (**tested**, **upstream**; [#692](https://github.com/rysana-os/ftlc/issues/692)) `c43`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from the issue's example, which was rejected before.
- A partial specialization of the form 'template <class T, T* P> struct X<P>' now matches a pointer argument such as X<&i>. (**tested**, **upstream**; [#683](https://github.com/rysana-os/ftlc/issues/683)) `c45`
  - Note: In the issue's example the primary template is only declared, so 0.5.2 rejected the program; in the reader's test the primary template was used instead. The effect stays wrong-code; compile-accepts holds as well.
- In a pack expansion or fold expression, a qualified name such as A<T>::value or ::b is no longer confused with a function parameter pack of the same name. (**tested**, **upstream**; [#358](https://github.com/rysana-os/ftlc/issues/358)) `c46`

**linker-and-objects**

- Symbols that file-scope assembly defines or refers to are now taken into account when members of a static library are selected, so a library member whose function is written in file-scope asm, or is only called from it, is linked in. (**tested**, **upstream**; [#208](https://github.com/rysana-os/ftlc/issues/208)) `c02`
  - Note: The issue uses an assembly file as the archive member, the reader's tests use file-scope asm in C; both change at 0.5.3.

**preprocessor**

- With NDEBUG defined, the word 'assert' that reaches the program through another macro and is not a call, for example as a member name, keeps its name. (**tested**, **upstream**; [#382](https://github.com/rysana-os/ftlc/issues/382)) `c24`

**several-files**

- Classes, templates and inline functions that two files take from the same header are no longer treated as different definitions when they differ only in __FILE__, each naming its own file, or in the internal name that std::bind is replaced by. (**tested**, **upstream**; [#179](https://github.com/rysana-os/ftlc/issues/179), [#371](https://github.com/rysana-os/ftlc/issues/371)) `c09`
  - Note: Effect changed from diagnostic: the example of [#179](https://github.com/rysana-os/ftlc/issues/179) was rejected with 'redefinition' before and builds with 0.5.3. The reader's test shows the -Wodr warning for __FILE__; the reader's tests of classes and of std::bind show no difference. The example of [#371](https://github.com/rysana-os/ftlc/issues/371) could not be measured because the second copy of its header was not extracted; there the maintainer's comment names 0.5.3.
- In programs of several files, a virtual member function of a class template that is defined outside the class in a header is now also generated for instances first constructed in a later file. (**tested**, **upstream**; [#144](https://github.com/rysana-os/ftlc/issues/144)) `c14`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. The issue shows one visible result: names of the later file's anonymous namespace were not found. Effect set from it.
- In a program with C and C++ files, a C file can now declare a type or variable with the name of a namespace from a C++ file. (**tested**, **upstream**; [#325](https://github.com/rysana-os/ftlc/issues/325)) `c21`
- A function with C linkage defined in a C++ file now replaces the C library function of the same name in every file order also when its parameter types differ in detail from the library's, for example 'char *const *' for 'char **'. (**tested**, **upstream**; [#523](https://github.com/rysana-os/ftlc/issues/523)) `c33`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. Effect set from it: with the caller's file first, the library's function was called before and the program's own is called now.
- In programs of several files, an explicit specialization of a member function template that is defined in a source file is now always generated, even if that file does not use it. (**tested**, **upstream**; [#323](https://github.com/rysana-os/ftlc/issues/323)) `c37`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. The issue shows one visible result: names of the defining file's anonymous namespace were not found. Effect set from it.
- A member class template that is defined outside its class in a header is recognized as the same definition when a second file includes the header. (**tested**, **upstream**; [#180](https://github.com/rysana-os/ftlc/issues/180)) `c40`
  - Note: The reader's own tests show no difference between the two releases; the linked issue's example does change at 0.5.3. Both are recorded. In the issue's example two classes each have a member template of the same name. Effect set from it.
- A variable template declared 'extern' in one file or header can now be defined in a later file of the program. (**tested**, **upstream**; [#324](https://github.com/rysana-os/ftlc/issues/324)) `c41`
  - Note: The reader notes that GCC rejects the explicit instantiation in the reader's test and Clang accepts it.

## Speed and memory (3)

**c++/classes**

- Access checks in a friend function no longer search for duplicates among the classes that befriend a function of that name, so programs with many such classes compile faster. (*read*, **upstream**; [#867](https://github.com/rysana-os/ftlc/issues/867)) `c18`
  - Note: Not measured for this record; the issue's comments give shorter compile times for 0.5.3 and attribute the growth that remains to the lookup of the operator, tracked in [#493](https://github.com/rysana-os/ftlc/issues/493).

**c++/parse**

- Finishing an unscoped enum no longer goes through all names recorded before it, so classes with many enums compile faster. (*read*, **upstream**; [#869](https://github.com/rysana-os/ftlc/issues/869)) `c06`
  - Note: Not measured for this record; the issue's comments give shorter compile times for 0.5.3.
- Files with many 'operator co_await' declarations are prepared faster: the tokens are removed in one pass instead of one by one. (*read*, **upstream**; [#864](https://github.com/rysana-os/ftlc/issues/864)) `c15`
  - Note: Not measured for this record; the issue's comments give shorter compile times for 0.5.3. The maintainer's comment speaks of co_await expressions, the issue and the entry of 'operator co_await' declarations.

## Issues linked by their text alone (2)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: none.

Closed: [#347](https://github.com/rysana-os/ftlc/issues/347) (`c36`), [#882](https://github.com/rysana-os/ftlc/issues/882) (`c49`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.3 on (53):** [#144](https://github.com/rysana-os/ftlc/issues/144), [#146](https://github.com/rysana-os/ftlc/issues/146), [#179](https://github.com/rysana-os/ftlc/issues/179), [#180](https://github.com/rysana-os/ftlc/issues/180), [#208](https://github.com/rysana-os/ftlc/issues/208), [#230](https://github.com/rysana-os/ftlc/issues/230), [#303](https://github.com/rysana-os/ftlc/issues/303), [#306](https://github.com/rysana-os/ftlc/issues/306), [#308](https://github.com/rysana-os/ftlc/issues/308), [#309](https://github.com/rysana-os/ftlc/issues/309), [#311](https://github.com/rysana-os/ftlc/issues/311), [#312](https://github.com/rysana-os/ftlc/issues/312), [#314](https://github.com/rysana-os/ftlc/issues/314), [#317](https://github.com/rysana-os/ftlc/issues/317), [#318](https://github.com/rysana-os/ftlc/issues/318), [#319](https://github.com/rysana-os/ftlc/issues/319), [#323](https://github.com/rysana-os/ftlc/issues/323), [#324](https://github.com/rysana-os/ftlc/issues/324), [#325](https://github.com/rysana-os/ftlc/issues/325), [#329](https://github.com/rysana-os/ftlc/issues/329), [#356](https://github.com/rysana-os/ftlc/issues/356), [#358](https://github.com/rysana-os/ftlc/issues/358), [#365](https://github.com/rysana-os/ftlc/issues/365), [#375](https://github.com/rysana-os/ftlc/issues/375), [#378](https://github.com/rysana-os/ftlc/issues/378), [#380](https://github.com/rysana-os/ftlc/issues/380), [#381](https://github.com/rysana-os/ftlc/issues/381), [#382](https://github.com/rysana-os/ftlc/issues/382), [#401](https://github.com/rysana-os/ftlc/issues/401), [#404](https://github.com/rysana-os/ftlc/issues/404), [#449](https://github.com/rysana-os/ftlc/issues/449), [#450](https://github.com/rysana-os/ftlc/issues/450), [#455](https://github.com/rysana-os/ftlc/issues/455), [#482](https://github.com/rysana-os/ftlc/issues/482), [#598](https://github.com/rysana-os/ftlc/issues/598), [#600](https://github.com/rysana-os/ftlc/issues/600), [#605](https://github.com/rysana-os/ftlc/issues/605), [#612](https://github.com/rysana-os/ftlc/issues/612), [#683](https://github.com/rysana-os/ftlc/issues/683), [#685](https://github.com/rysana-os/ftlc/issues/685), [#687](https://github.com/rysana-os/ftlc/issues/687), [#688](https://github.com/rysana-os/ftlc/issues/688), [#691](https://github.com/rysana-os/ftlc/issues/691), [#692](https://github.com/rysana-os/ftlc/issues/692), [#707](https://github.com/rysana-os/ftlc/issues/707), [#708](https://github.com/rysana-os/ftlc/issues/708), [#709](https://github.com/rysana-os/ftlc/issues/709), [#711](https://github.com/rysana-os/ftlc/issues/711), [#862](https://github.com/rysana-os/ftlc/issues/862), [#863](https://github.com/rysana-os/ftlc/issues/863), [#873](https://github.com/rysana-os/ftlc/issues/873), [#874](https://github.com/rysana-os/ftlc/issues/874), [#876](https://github.com/rysana-os/ftlc/issues/876)

<details><summary>Issues connected with this release that no change above could be linked to (2)</summary>

- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#929](https://github.com/rysana-os/ftlc/issues/929): An open report about run time on a64 that starts at 0.5.0. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.3), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.3), [difference to 0.5.2](https://github.com/rysana-os/ftlc/compare/0.5.2...0.5.3).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.3/`](../../readings/0.5.3/) (the readers' entries and tests).
