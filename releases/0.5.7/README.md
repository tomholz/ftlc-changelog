# FTLC 0.5.7

Released 2026-12-30, after 0.5.6. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 420 |
| of these, shown by a test on the released compilers | 310 |
| read from the source only | 110 |
| also stated by upstream (notes or a closing comment) | 305 |
| Issue examples that behave as expected from this release on | 217 |
| Issue examples that worked before and differ from this release on | 9 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

This release was read in ten slices; three editors joined the entries, each for a group of areas. Upstream's notes for it are the most detailed so far and name 261 issues; the bullets are linked to the changes they describe. Many changes are about speed: none was timed for this record, and figures are upstream's. Changes for AArch64, macOS, Windows and WebAssembly were read in the source only, because only the x64-linux compilers could be run. For several source files in one command, the readers could read the mechanism in the source but mostly not show it by a test; those changes rest on the issues' examples and on upstream's statement. 94 issues are linked by their text alone (marked †), most of them open reports about speed or about other platforms: the text names the construct and the function that the change touches, and no run made for this record shows whether the change settles the report. Nine issue examples that worked up to 0.5.6 differ from 0.5.7 on, all reported after the release and all still differing on 0.5.9; each is connected with a change: [#1670](https://github.com/rysana-os/ftlc/issues/1670), [#1672](https://github.com/rysana-os/ftlc/issues/1672), [#1673](https://github.com/rysana-os/ftlc/issues/1673), [#1674](https://github.com/rysana-os/ftlc/issues/1674) and [#1676](https://github.com/rysana-os/ftlc/issues/1676) (c044), [#1675](https://github.com/rysana-os/ftlc/issues/1675) (c098), [#1765](https://github.com/rysana-os/ftlc/issues/1765) (c121), [#1766](https://github.com/rysana-os/ftlc/issues/1766) (b107) and [#1929](https://github.com/rysana-os/ftlc/issues/1929) (c014, probable). Seven of the nine build several source files in one command. Three hunks of the source difference could not be explained by their reader.

## Programs that compiled before and are now rejected or warned about (45)

**c++-library**

- std::get<T> on a std::variant that contains T more than once is now a compile error. (**tested**, **upstream**; [#1003](https://github.com/rysana-os/ftlc/issues/1003)) `a002`
  - Note: By reading the issue, holds_alternative and get_if with such a type are part of the same report; the reader's test covers get.
- std::visit without an explicit result type is now a compile error when the visitor returns different types for different alternatives. (**tested**, **upstream**; [#998](https://github.com/rysana-os/ftlc/issues/998)) `a003`
- std::gcd and std::lcm with a bool or a non-integer argument are now rejected with a static assertion. (**tested**, **upstream**; [#1046](https://github.com/rysana-os/ftlc/issues/1046)) `a018`
- std::hash is no longer enabled for std::basic_string and std::basic_string_view with a character traits class of the program's own. (**tested**, **upstream**; [#1146](https://github.com/rysana-os/ftlc/issues/1146)) `a028`
  - Note: One reader gave fix and wrong-code, the other stricter and compile-rejects; the second pair is used, because an unordered container with such a key and the default hash is, by reading, now rejected. The two entries cover char and the wider character types.
- std::optional<std::nullopt_t> and std::optional<std::in_place_t> are now rejected with a static assertion. (**tested**, **upstream**; [#1003](https://github.com/rysana-os/ftlc/issues/1003)) `a034`
- std::optional::value_or now rejects an argument that converts to the element type only explicitly. (**tested**, **upstream**; [#998](https://github.com/rysana-os/ftlc/issues/998)) `a035`
- std::optional::transform with a function that returns an lvalue reference is now rejected before C++26. (**tested**, **upstream**; [#1048](https://github.com/rysana-os/ftlc/issues/1048)) `a036`
- std::cmp_equal, std::cmp_less and the other integer comparison functions, and std::in_range, now reject bool, character types and types that are not integers. (**tested**, **upstream**; [#1121](https://github.com/rysana-os/ftlc/issues/1121)) `a037`
- std::ratio with a zero denominator or with the smallest intmax_t value is now rejected, and ratio_add, ratio_multiply and the related templates accept only std::ratio types. (**tested**, **upstream**; [#997](https://github.com/rysana-os/ftlc/issues/997), [#1140](https://github.com/rysana-os/ftlc/issues/1140)) `a038`
  - Note: The new release rejects a type that is not a ratio through a constraint, so a requires expression is false for it; libstdc++ and libc++ both stop with a static assertion in that test (e31-ratio-sfinae.cpp).
- std::chrono::duration with a duration as its representation, or with a period that is not a positive std::ratio, is now rejected. (**tested**, **upstream**; [#1139](https://github.com/rysana-os/ftlc/issues/1139), [#997](https://github.com/rysana-os/ftlc/issues/997)) `a039`
- std::optional::and_then with a function that does not return an optional is now rejected. (**tested**, **upstream**; [#1048](https://github.com/rysana-os/ftlc/issues/1048)) `a050`
- std::unique_ptr<T[], D> with a deleter of the program's own no longer has operator*, and reset no longer accepts a pointer to a derived type. (**tested**, **upstream**; [#993](https://github.com/rysana-os/ftlc/issues/993), [#1093](https://github.com/rysana-os/ftlc/issues/1093)) `a094`
- std::shared_ptr<T> can no longer be constructed or assigned from a std::unique_ptr<T[], D> with a deleter of the program's own. (**tested**, **upstream**; [#1093](https://github.com/rysana-os/ftlc/issues/1093)) `a097`
- std::seed_seq and std::random_device can no longer be copied. (**tested**, **upstream**; [#1080](https://github.com/rysana-os/ftlc/issues/1080)) `a101`
- The random engine templates linear_congruential_engine, subtract_with_carry_engine, discard_block_engine, shuffle_order_engine and independent_bits_engine now reject template arguments outside the allowed range. (**tested**, **upstream**; [#1002](https://github.com/rysana-os/ftlc/issues/1002), [#1141](https://github.com/rysana-os/ftlc/issues/1141)) `a103`
- std::ranges::prev(i, n, bound) now requires the bound to have the iterator's own type; a sentinel of another type is no longer accepted. (**tested**, **upstream**; [#1129](https://github.com/rysana-os/ftlc/issues/1129)) `a107`
- The std::ranges algorithms that compare two elements now require the predicate's result to be boolean-testable, not only convertible to bool. (**tested**, **upstream**; [#1130](https://github.com/rysana-os/ftlc/issues/1130)) `a113`
- A sized std::ranges::subrange whose iterators cannot give the size is no longer constructible from a range that is not sized. (**tested**, **upstream**; [#1056](https://github.com/rysana-os/ftlc/issues/1056)) `a115`
- std::ranges::clamp, shuffle and sample now check the comparison or the random generator in their constraints, so asking whether such a call is valid gives false for an unsuitable argument. (**tested**, **upstream**; [#1097](https://github.com/rysana-os/ftlc/issues/1097), [#1127](https://github.com/rysana-os/ftlc/issues/1127)) `a116`
  - Note: In the old release the question gave true for clamp and an error inside the library for shuffle and sample in the reader's test.
- std::u16string_view, u32string_view and wstring_view can no longer be constructed from nullptr. (**tested**, **upstream**; [#1145](https://github.com/rysana-os/ftlc/issues/1145), [#1816](https://github.com/rysana-os/ftlc/issues/1816)) `a132`
  - Note: The third example of [#1816](https://github.com/rysana-os/ftlc/issues/1816), `c ? s : nullptr` with a std::wstring_view, compiles up to 0.5.6; from 0.5.7 on it is rejected with "call to deleted function". Its other two examples are rejected by every release.
- std::atomic_ref now offers fetch_and, fetch_or and fetch_xor only for integer types other than bool. (**tested**, **upstream**; [#994](https://github.com/rysana-os/ftlc/issues/994)) `a134`
- std::to_integer and the shift operators of std::byte now accept only integer types; floating-point and unscoped enumeration arguments are refused. (**tested**, **upstream**; [#998](https://github.com/rysana-os/ftlc/issues/998)) `a135`
- Using std::variant<> with no alternatives is now an error. (**tested**, **upstream**; [#1122](https://github.com/rysana-os/ftlc/issues/1122)) `a146`
- std::any::emplace with an initializer list is no longer available for types that cannot be copied. (**tested**, **upstream**; [#1118](https://github.com/rysana-os/ftlc/issues/1118)) `a148`
- std::ranges::for_each, for_each_n and swap_ranges now state the requirements on the callable and on the sentinel in their constraints, so asking whether a call is valid gives false for a function that cannot be copied or a sentinel that is not semiregular. (**tested**, **upstream**; [#1097](https://github.com/rysana-os/ftlc/issues/1097)) `a149`
  - Note: Kind and effect corrected from "behaviour" and "unknown" after the issue's examples. The reader's own test, with other arguments, shows no difference.
- std::expected and std::unexpected are now rejected with a static assertion when the error type is not an unqualified object type, or when the value type is a reference, in_place_t, unexpect_t or an unexpected. (**tested**, **upstream**; [#1001](https://github.com/rysana-os/ftlc/issues/1001)) `a150`
- std::expected::value_or and error_or are now rejected when the fallback argument converts to the result type only explicitly. (**tested**, **upstream**; [#1001](https://github.com/rysana-os/ftlc/issues/1001)) `a152`
  - Note: The reader's test covers value_or; the issue's second example shows error_or.
- std::expected::and_then is now rejected when the function returns an expected with another error type, and or_else when it returns one with another value type. (**tested**, **upstream**; [#1000](https://github.com/rysana-os/ftlc/issues/1000)) `a153`
  - Note: The reader's test covers and_then.
- std::expected::transform and transform_error are now rejected when the function returns a reference; before, the reference was dropped and a copy was stored. (**tested**, **upstream**; [#1000](https://github.com/rysana-os/ftlc/issues/1000)) `a154`
  - Note: The reader's test covers transform.

**c++/classes**

- When a single C++ file is compiled to an object or to assembly, the inline bodies of virtual member functions of ordinary classes are compiled even if nothing uses the class, so errors in them are reported. (**tested**) `c038`
  - Note: GCC and Clang report the error too. The reader takes it that the functions are now also present in the object file; this was not checked.
- Moving from an object of a class that has no move constructor and whose copy constructor is implicitly deleted (for example a unique_ptr member and a user-written destructor) is now an error; before, it was moved member by member. (**tested**, **upstream**; [#1167](https://github.com/rysana-os/ftlc/issues/1167)) `c068`
  - Note: Upstream lists this among the invalid programs that are now errors. According to the issue the program freed the pointer twice.

**c++/overload-and-lookup**

- decltype of the name of an overloaded function is now an error; sizeof of one, which was rejected before, has a message of its own. (**tested**, **upstream**; [#414](https://github.com/rysana-os/ftlc/issues/414)) `c006`
  - Note: Two readers saw this change in two slices. Upstream lists it among the invalid programs that are now errors. GCC and Clang, also with libc++, reject the reader's test too. The issue's first example has been as expected since 0.5.5 and does not change here; the maintainer's comment for 0.5.5 names sizeof as left over.
- Variables with C linkage and the same name in different namespaces are checked against each other for conflicting types. (**tested**, **upstream**; [#959](https://github.com/rysana-os/ftlc/issues/959)) `c019`
  - Note: Clang rejects the reader's test; GCC gives a warning. The issue's verdict is unclear in the table; its example is accepted by 0.5.6 and rejected by 0.5.7.
- Two extern "C" declarations of the same function name with different parameter types are now an error. (**tested**, **upstream**; [#1151](https://github.com/rysana-os/ftlc/issues/1151), [#1514](https://github.com/rysana-os/ftlc/issues/1514)) `c099`
  - Note: The first example of [#1514](https://github.com/rysana-os/ftlc/issues/1514), a declaration with another language linkage, does not change, so the issue still differs in the table.

**c++/parse**

- A range-based for loop over a braced list whose elements have different types is rejected also when the loop variable has a declared type, as in 'for (long x : {1, 2L})'. (**tested**, **upstream**; [#489](https://github.com/rysana-os/ftlc/issues/489)) `c037`
  - Note: GCC and Clang reject it too. Lists of one type with another declared type of the loop variable still work.
- The expression in [[assume(...)]] is now read like that of __builtin_assume: an undeclared name in it is an error, and inside a lambda it can use the captured variables. (**tested**, **upstream**) `c040`
  - Note: GCC and Clang reject the reader's first test too. The expression is still not evaluated at run time (second test). The part on lambdas is upstream's statement ('[[assume(e)]] inside a lambda keeps its captures'); the reader did not test it. That it comes from the same rewriting to __builtin_assume is an inference.
- A concept and another entity (a variable, class or function) with the same name in one scope are now an error, whichever is declared first. (**tested**, **upstream**; [#904](https://github.com/rysana-os/ftlc/issues/904)) `c048`
  - Note: Two halves of one change, for the two orders of the declarations. For a concept declared second, the check is made only for the first file of a command.
- A missing ';' after a default member initializer is now reported when the initializer is evaluated, that is when the class is used. (**tested**, **upstream**; [#979](https://github.com/rysana-os/ftlc/issues/979)) `c074`
  - Note: Effect changed from unknown: the issue's example is accepted by 0.5.6 and rejected by 0.5.7. In the reader's test both releases report the error from another place. Upstream lists this among the invalid programs that are now errors and says that it is reported when the class is used.
- Tokens left over after a default argument, such as 'int a = 1 2', are now an error when the default argument is used. (**tested**) `c094`
  - Note: If no call uses the default argument, the new release still accepts it; GCC and Clang reject both forms.
- A concept whose expression is a conditional (?:) without parentheses is now an error. (**tested**, **upstream**; [#488](https://github.com/rysana-os/ftlc/issues/488)) `c115`
  - Note: Upstream lists this among the invalid programs that are now errors. The issue's example is rejected by both releases, before by its static assertion, so the table gives no verdict.

**c++/templates**

- Unexpected text after the condition of a static_assert in a template is reported. (**tested**) `c011`

**c/front-end**

- `.intel_syntax` in file-scope assembly is also reported as unsupported in a section that FTLC skips. (**tested**) `c013`
  - Note: GCC and Clang accept the reader's test program.
- A bit-field as a memory operand ("m") of inline assembly is rejected. (**tested**) `c028`
- In C, a second declaration of a function with another return type is now an error. (**tested**, **upstream**; [#1110](https://github.com/rysana-os/ftlc/issues/1110), [#1675](https://github.com/rysana-os/ftlc/issues/1675)) `c098`
  - Note: Upstream names the issue in the bullet on several source files, whose text does not mention this case; the issue's example and the reader's test have one file. The example of [#1675](https://github.com/rysana-os/ftlc/issues/1675), two C files of which one renames the returned structure by a macro, builds and exits 0 up to 0.5.6, as with GCC and Clang; from 0.5.7 on it is rejected with "conflicting types for 'next'".

**linker-and-objects**

- For Windows targets, a function with import_module("*") and no parameters is rejected with a message that it needs the address to call as its first parameter. (*read*; [#496](https://github.com/rysana-os/ftlc/issues/496)†) `b111`
  - Note: Effect changed from diagnostic to compile-rejects: according to the issue the program compiled before and crashed when run. Read in the source; the Windows compiler cannot be run here.

## Behaviour that changes (20)

**c++-library**

- std::format_to_n with a negative count now writes nothing; before, it wrote the whole text, which it still does with -fstrict-std. (**tested**, **upstream**; [#755](https://github.com/rysana-os/ftlc/issues/755)) `a006`
  - Note: Upstream's notes state the new behaviour as intended. libc++ gives the same result as the new release; libstdc++ writes the whole text, as the old release did. The entries cover narrow output, wide output and the compiler's direct path for a char buffer, which is not taken in strict mode. The -fstrict-std case was read from the code.
- In std::chrono::parse, a width given with %S now limits how many digits of the fraction are read. (**tested**, **upstream**; [#753](https://github.com/rysana-os/ftlc/issues/753)) `a052`
  - Note: The new release differs from GCC 16's library, which reads the fraction as the old release did. The table of the C++ standard that the issue cites gives the width as the maximum number of characters; upstream names the issue only in its general bullet. libc++ could not be compared: it has no std::chrono::parse.
- When a negative chrono duration is formatted, the minus sign is now put before the first % of the specification, also when that is %q, %n, %t or %%; with -fstrict-std the earlier placement stays. (**tested**, **upstream**; [#756](https://github.com/rysana-os/ftlc/issues/756)) `a066`
  - Note: Upstream's notes state the new behaviour as intended. libc++ gives the same result as the new release; libstdc++ gives the old one. The -fstrict-std case was read from the code.
- When a locale has the same character as thousands separator and decimal point, reading a floating-point number now takes it as a separator. (**tested**, **upstream**; [#845](https://github.com/rysana-os/ftlc/issues/845)) `a084`
  - Note: The entry's test run with Clang and libc++ gives the old release's result; the new release agrees with libstdc++.
- In C++26 mode, or with -fstrict-std, layout_stride::mapping::is_always_exhaustive is now true for rank zero and for a static extent of zero. (**tested**, **upstream**; [#809](https://github.com/rysana-os/ftlc/issues/809)) `a090`
  - Note: The bullet's text names is_exhaustive; for is_always_exhaustive it only cites the issue. libstdc++ and libc++ return true for these mappings in C++23 mode as well, where the new release returns false. The -fstrict-std case was read from the code.
- Before C++26, layout_stride::mapping::is_exhaustive now checks the strides themselves, so a mapping with an extent of zero or one whose strides are not those of a contiguous layout gives false. (**tested**, **upstream**; [#850](https://github.com/rysana-os/ftlc/issues/850)) `a091`
  - Note: Upstream's notes state the new behaviour as intended. libstdc++ and libc++ both return true for the test's mapping, as the old release did. The test's mapping has an extent of zero; extents of one are in the issue's example. By reading, -fstrict-std and C++26 give true for empty mappings.
- std::osyncstream::emit() now sets badbit when emitting fails; with -fstrict-std it still sets failbit. (**tested**, **upstream**; [#828](https://github.com/rysana-os/ftlc/issues/828)) `a127`
  - Note: Upstream's notes state the new behaviour as intended. libstdc++ sets failbit, as the old release did. libc++ could not be compared: it has no std::osyncstream. The strict mode was read from the code.
- In std::spanbuf, on a stream open for reading and writing, seekp from the end now counts from the end of the span, and a seek to offset 0 in a direction that the buffer is not open for succeeds. (**tested**, **upstream**; [#826](https://github.com/rysana-os/ftlc/issues/826)) `a128`
  - Note: The bullet's text does not name spanbuf; it cites the issue. For the seek to offset 0 the new release agrees with libstdc++; for the position from the end it differs from it, and the issue does not cover that part. libc++ could not be compared: it has no <spanstream>.
- After swap of a valueless std::variant with one that holds a value, the other variant is now valueless; before, it kept a moved-from value. (**tested**, **upstream**; [#860](https://github.com/rysana-os/ftlc/issues/860)) `a147`
  - Note: Upstream's notes state the new behaviour as intended. In the entry's test, with a type whose move constructor is not trivial, libc++ gives the same result as the new release and libstdc++ the old one. In the issue's example, with trivially copyable types, GCC with libstdc++ also gives the new result.

**c++/constant-evaluation**

- In C++, a const static local variable of a class, array or floating type is recorded as const, so its initial value can be used where the compiler folds constants (seen with __builtin_constant_p). (**tested**) `c033`
  - Note: GCC prints 0 1 0 for the three __builtin_constant_p calls of the test and Clang 1 1 1, like the new release. That the changed output comes from this hunk is inferred from the code. In a second test both releases accept 'int* bad = arr;' for a const array, which GCC and Clang reject.

**c-library**

- Reading a wide character from input that ends inside a multibyte character sets the error indicator and errno to EILSEQ; before, it was treated as the end of the file. (**tested**, **upstream**; [#1034](https://github.com/rysana-os/ftlc/issues/1034)) `b007`
  - Note: In the reader's test, which reads from a pipe, the new release differs from GCC and Clang, which share glibc here: they return WEOF without errno and without the error indicator, as 0.5.6 did. The issue reports the other result for GCC and Clang with glibc 2.41 and a file, error indicator and EILSEQ set, and cites the C standard. Both are recorded; only a run of the issue's program here could settle it. The kind stays behaviour. The issue table shows no change, because its examples are only compiled there.

**codegen-wasm**

- On wasm32-wasi, pointer parameters and results of functions with import_name, import_module or export_name are 32-bit integers at the boundary to the host; before, they were 64-bit. (*read*, **upstream**; [#542](https://github.com/rysana-os/ftlc/issues/542)) `b104`
  - Note: Upstream marks the change as breaking: JavaScript passes and receives such pointers as Number and no longer as BigInt; long long values and wasm64-wasi stay as they were. Not tested: only the x64-linux compilers can be run here, and the issue's example shows no difference there.

**codegen-x64**

- The out-of-line versions of __builtin_ia32_sfence and __builtin_ia32_lfence use instruction codes of their own instead of a full memory barrier. (*read*) `b095`
  - Note: The reader's test shows no difference: _mm_lfence and _mm_sfence already gave these instructions in 0.5.6. The meaning of the codes is inferred from the names.

**diagnostics**

- The warning that a static assertion could not be checked is also given when its condition could not be parsed into an expression. (*read*) `b126`
  - Note: No condition was found that reaches this path.

**driver-and-options**

- The options -mno-sse and -mno-sse2 are rejected on x86-64 with a message that code without SSE2 is not supported. (**tested**, **upstream**; [#84](https://github.com/rysana-os/ftlc/issues/84)) `b113`
  - Note: The new release differs from GCC and Clang, which accept the option for the reader's test program. Kind changed from stricter to behaviour, because upstream states the rejection as intended, among the programs that are now errors.
- The option -framework is rejected with a message that Objective-C and Apple's frameworks are not supported. (**tested**, **upstream**; [#346](https://github.com/rysana-os/ftlc/issues/346)†) `b115`
  - Note: GCC rejects the option too; Clang accepts it and fails at the link on this machine.
- An unknown environment variable whose name starts with FTLC_ no longer turns off the build cache. (**tested**; [#967](https://github.com/rysana-os/ftlc/issues/967)†) `b116`

**linker-and-objects**

- On macOS, object files written with -c start with a Mach-O header and carry FTLC's data in a note load command; before, they began with FTLC's own marker. (*read*; [#345](https://github.com/rysana-os/ftlc/issues/345)† (probable), [#541](https://github.com/rysana-os/ftlc/issues/541)† (probable)) `b109`
  - Note: The files still hold no machine code. Read in the source; the macOS compiler cannot be run here.

**optimizer**

- Small structs with a defaulted destructor can be passed and returned in registers; structs with a deleted copy constructor are now passed and returned in memory. (*read*, **upstream**; [#1156](https://github.com/rysana-os/ftlc/issues/1156)†) `b071`
  - Note: Kind changed from speed to behaviour: upstream states the second half, for a deleted copy constructor, as intended. It concerns FTLC's own calls between functions; the struct must also be trivially copyable. Speed was not measured.

**preprocessor**

- C++ feature-test macros report newer values, among them __cpp_constexpr 202211, __cpp_concepts 202002, __cpp_generic_lambdas 201707, __cpp_deduction_guides 202207, __cpp_lib_format 202304, __cpp_lib_optional 202110, __cpp_lib_expected 202211 and __cpp_lib_ranges 202302. (**tested**, **upstream**; [#701](https://github.com/rysana-os/ftlc/issues/701)) `c051`
  - Note: Code that tests these macros can take another branch. Upstream states that the macros have the values of the features the library provides. For the 14 macros of the test GCC prints the values of the new release; Clang differs for __cpp_deduction_guides (201703). The result of the issue's example changes at 0.5.7 but still differs from the expected one.

## New (35)

**c++-library**

- std::chrono::parse now supports %U and %W (week of the year, together with a year and a weekday) and %c. (**tested**, **upstream**; [#778](https://github.com/rysana-os/ftlc/issues/778), [#751](https://github.com/rysana-os/ftlc/issues/751)) `a043`
  - Note: libc++ could not be compared: it has no std::chrono::parse.
- std::filesystem::path can be constructed from wide, UTF-8, UTF-16 and UTF-32 string views and from an input iterator to a null-terminated sequence, and operator+= takes a single wide character. (**tested**, **upstream**; [#1136](https://github.com/rysana-os/ftlc/issues/1136), [#1078](https://github.com/rysana-os/ftlc/issues/1078), [#1053](https://github.com/rysana-os/ftlc/issues/1053)) `a059`
- std::stack, std::queue and std::priority_queue can now be formatted with std::format. (**tested**, **upstream**; [#1400](https://github.com/rysana-os/ftlc/issues/1400)) `a067`
- std::source_location now has the nested type __impl with the members that libstdc++ uses. (**tested**, **upstream**; [#1161](https://github.com/rysana-os/ftlc/issues/1161)) `a087`
  - Note: The type is private in both libstdc++ and libc++, which reject the reader's test that names it directly; the new release accepts it.
- In C++26 mode, deduction for std::extents and std::mdspan turns integral constant arguments into static extents. (**tested**; [#810](https://github.com/rysana-os/ftlc/issues/810)) `a088`

**c++/templates**

- The builtin type trait __builtin_is_implicit_lifetime(T) is available, and __has_builtin reports it. (**tested**) `c053`
  - Note: Two halves of one change: the name and its evaluation. The readers gave two areas (c++/parse and c++/templates).

**c-library**

- getlogin_r is available on Linux. (**tested**, **upstream**; [#1076](https://github.com/rysana-os/ftlc/issues/1076), [#279](https://github.com/rysana-os/ftlc/issues/279)) `b036`

**codegen-x64**

- Inline assembly on x86-64 accepts the instructions stac, clac, sysret, sysretl and sysretq. (**tested**, **upstream**; [#85](https://github.com/rysana-os/ftlc/issues/85)) `b078`
  - Note: Upstream's bullet cites issue 85.
- Inline assembly on x86-64 accepts mov between a 64-bit register and a control register (%cr0 to %cr15) or a debug register. (**tested**, **upstream**; [#85](https://github.com/rysana-os/ftlc/issues/85)) `b079`
  - Note: The issue's own example, ltr, compiles since 0.4.26.
- Inline assembly on x86-64 accepts the instruction invpcid. (**tested**, **upstream**; [#85](https://github.com/rysana-os/ftlc/issues/85)) `b080`
  - Note: Upstream's bullet cites issue 85.

**driver-and-options**

- For Windows targets, the linker option --stack,<bytes> (through -Wl or -Xlinker) sets the reserved stack size; the default stays 8 MiB. (*read*; [#696](https://github.com/rysana-os/ftlc/issues/696)†) `b112`
  - Note: Effect changed from unknown to wrong-code: according to the issue a program that needs the larger stack crashed. Read in the source; the Windows compiler cannot be run here.

**headers-and-os-names**

- Many more system call numbers are available as SYS_ names in <sys/syscall.h>, and every known SYS_ name also exists with the prefix __NR_. (**tested**, **upstream**; [#744](https://github.com/rysana-os/ftlc/issues/744), [#875](https://github.com/rysana-os/ftlc/issues/875)) `b029`
  - Note: The numbers for a64-linux were read, not tested.
- <netinet/ip.h> provides the IPTOS_ constants, and <netinet/in.h> the interface for source-specific multicast: struct ip_mreqn, ip_mreq_source, group_req and group_source_req with IP_ADD_SOURCE_MEMBERSHIP, MCAST_JOIN_GROUP and the related options, which setsockopt also supports on macOS. (**tested**, **upstream**; [#931](https://github.com/rysana-os/ftlc/issues/931), [#971](https://github.com/rysana-os/ftlc/issues/971)) `b030`
  - Note: Two groups of names in one change, because one reader entry covers both. The macOS part was read, not tested; macOS gets a part of the IPTOS_ constants.
- <linux/joystick.h> provides struct js_event and js_corr, the JS_ and JSIOC names and the key and axis codes of <linux/input.h>. (**tested**, **upstream**; [#1159](https://github.com/rysana-os/ftlc/issues/1159), [#1664](https://github.com/rysana-os/ftlc/issues/1664)†) `b031`
  - Note: Issue 1664 reports what is still missing in this release, for a64-linux.
- <linux/if_alg.h> provides struct sockaddr_alg, sockaddr_alg_new and af_alg_iv and the ALG_ constants. (**tested**, **upstream**; [#911](https://github.com/rysana-os/ftlc/issues/911)) `b032`
  - Note: The issue reports it for a64-linux; the tests ran on x64-linux.
- mallopt, malloc_trim and the mallopt parameter names (M_TRIM_THRESHOLD, M_MMAP_THRESHOLD, M_ARENA_MAX and others) are available from <malloc.h> on Linux. (**tested**, **upstream**; [#939](https://github.com/rysana-os/ftlc/issues/939), [#1967](https://github.com/rysana-os/ftlc/issues/1967)) `b033`
- sysconf(_SC_THREAD_STACK_MIN) is supported. (**tested**, **upstream**; [#1076](https://github.com/rysana-os/ftlc/issues/1076)) `b034`
- <elf.h> and <link.h> provide the ELF note type names NT_PRSTATUS, NT_GNU_BUILD_ID, NT_FILE, NT_X86_XSTATE and others. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `b037`
- More futex names are available: FUTEX_WAIT_REQUEUE_PI, FUTEX_CMP_REQUEUE_PI, FUTEX_LOCK_PI2, the _PRIVATE forms, FUTEX_CMD_MASK, FUTEX_WAITERS, FUTEX_OWNER_DIED and FUTEX_TID_MASK. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `b038`
  - Note: The new release differs from the references in one value: FUTEX_CMD_MASK is -385, and with the Linux headers installed on the test machine GCC and Clang give -1921.
- struct sigevent has the member _sigev_un (with _tid and _sigev_thread), as in glibc. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `b039`
- struct in6_addr has the member __in6_u with __u6_addr8, __u6_addr16 and __u6_addr32, as in glibc. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `b040`
- The macros IN6_IS_ADDR_MC_NODELOCAL, _LINKLOCAL, _SITELOCAL, _ORGLOCAL and _GLOBAL are available from <netinet/in.h>. (**tested**, **upstream**; [#940](https://github.com/rysana-os/ftlc/issues/940)) `b041`
- The variable __libc_single_threaded (<sys/single_threaded.h>) is available on Linux; it is 1 until the first thread is created. (**tested**, **upstream**; [#283](https://github.com/rysana-os/ftlc/issues/283)) `b042`
- mount, umount and umount2 (<sys/mount.h>) are available on Linux. (**tested**, **upstream**; [#872](https://github.com/rysana-os/ftlc/issues/872)) `b043`
  - Note: The issue table has no usable example for the issue.
- The type name sig_t is available from <signal.h>. (**tested**, **upstream**; [#1113](https://github.com/rysana-os/ftlc/issues/1113)) `b044`
  - Note: The issue reports it for a64-macos; the name is available on all targets.
- <sys/param.h> provides NOFILE and MAXHOSTNAMELEN, and <sys/stat.h> provides ACCESSPERMS, ALLPERMS and DEFFILEMODE. (**tested**, **upstream**; [#294](https://github.com/rysana-os/ftlc/issues/294)) `b045`
  - Note: The issue is about a64-macos and lists other names too, for which no entry of this part was found; its example cannot be compiled for x64-linux.
- For macOS, more system names are available: the headers mach/thread_act.h and mach/thread_policy.h with thread_policy_set, mach_host_self, host_page_size, host_statistics64, vm_allocate, vm_page_size, thread_array_t, NOTE_EXITSTATUS, st_birthtime and _POSIX_THREAD_ATTR_STACKSIZE; mach/mach_time.h also provides the KERN_ names. (*read*, **upstream**; [#81](https://github.com/rysana-os/ftlc/issues/81)†, [#60](https://github.com/rysana-os/ftlc/issues/60)†, [#1102](https://github.com/rysana-os/ftlc/issues/1102)†, [#910](https://github.com/rysana-os/ftlc/issues/910)†, [#1101](https://github.com/rysana-os/ftlc/issues/1101)†) `b046`
  - Note: Read in the source; the macOS compiler cannot be run here.
- On macOS, pthread_get_stackaddr_np, pthread_get_stacksize_np, pthread_mach_thread_np, backtrace and backtrace_symbols are available. (*read*, **upstream**; [#60](https://github.com/rysana-os/ftlc/issues/60)†, [#1101](https://github.com/rysana-os/ftlc/issues/1101)†) `b047`
  - Note: Read in the source; the macOS compiler cannot be run here.
- On macOS, struct stat has the member st_birthtimespec, and stat fills in the file's creation time. (*read*, **upstream**; [#910](https://github.com/rysana-os/ftlc/issues/910)†) `b048`
  - Note: Read in the source; the macOS compiler cannot be run here.
- On macOS, socket addresses have the system's layout, with a length byte (sa_len, sin_len, sun_len) and a one-byte family, and struct dirent has d_namlen. (*read*, **upstream**; [#910](https://github.com/rysana-os/ftlc/issues/910)†) `b049`
  - Note: Kind set to new: the readers' values were behaviour and fix, and the issue asks for the missing members. The layout of these structures changes. Read in the source; the macOS compiler cannot be run here.
- More AVX-512 intrinsics are available in <immintrin.h>, among them srav_epi16, masked set1, blends, unsigned conversions, masked fmsub, fnmadd and fnmsub, two-source permutes of floating-point vectors, scalef and rcp14_sd. (**tested**, **upstream**; [#710](https://github.com/rysana-os/ftlc/issues/710), [#280](https://github.com/rysana-os/ftlc/issues/280), [#281](https://github.com/rysana-os/ftlc/issues/281)) `b052`
  - Note: Shown by compilation only: the test machine has no AVX-512, so the values were not checked. GCC accepts the reader's test; Clang, also with libc++, rejects it because of its #pragma GCC target.
- The AVX-512 intrinsics _mm256_fpclass_ps_mask, _mm256_fpclass_pd_mask, their masked forms, the masked 512-bit fpclass forms and _mm256_maskz_dbsad_epu8 are available. (**tested**, **upstream**; [#710](https://github.com/rysana-os/ftlc/issues/710) (probable)) `b053`
  - Note: Shown by compilation only.
- The builtin __builtin_is_implicit_lifetime is available. (**tested**) `b054`
  - Note: Clang with libc++ agrees with the new release in the reader's test.

**plugins**

- A plugin can carry a pointer to data of its own (userdata), and every plugin hook can reach the plugin it runs for through a new plugin field. (*read*, **upstream**; [#965](https://github.com/rysana-os/ftlc/issues/965)†) `b120`
  - Note: It concerns people who build ftlc with plugins of their own; the released compilers have none built in, so no test is possible.

**preprocessor**

- About 40 further C++ feature-test macros are defined, for example __cpp_constexpr_in_decltype, __cpp_lib_flat_map, __cpp_lib_mdspan, __cpp_lib_generator, __cpp_lib_shared_mutex and __cpp_lib_unwrap_ref; __cpp_lib_string_udls is defined when a header that provides it is included. (**tested**, **upstream**; [#701](https://github.com/rysana-os/ftlc/issues/701)) `c052`
  - Note: The result of the issue's example changes at 0.5.7 but still differs from the expected one.

## Fixes (230)

<details><summary><b>c++-library</b> (92)</summary>

- The element type of a std::vector is now completed, when it is a class template instance that is still pending, before the compiler accesses, fills, changes or destroys the vector's elements. (*read*) `a001`
  - Note: Both entries describe the same helper (vector_element) used in different places. The tests show no difference; the change rests on reading the code.
- A const std::vector can now be initialized from a list or from another vector in places where the compiler reported a call of a non-const member function. (**tested**, **upstream**; [#916](https://github.com/rysana-os/ftlc/issues/916)) `a004`
  - Note: Effect corrected from "unknown": the issue's example is rejected by 0.5.6 and compiles with 0.5.7. The reader's own test showed no difference.
- swap between an object of a class publicly derived from a library class and an object of that library class, such as std::string or std::vector, is now accepted. (**tested**, **upstream**; [#1109](https://github.com/rysana-os/ftlc/issues/1109)) `a005`
- std::sqrt and the other one-argument functions of <cmath>, such as std::sin and std::floor, now return the argument's type for _Float32 and _Float64 (std::float32_t, std::float64_t). (**tested**) `a007`
  - Note: libc++ could not be compared: it has no <stdfloat>, and it finds the call of std::sin ambiguous. Clang with libstdc++ also reports the call as ambiguous.
- The library's trait variables such as std::is_integral_v<int> are now constants with an address: & works on them, and decltype((...)) gives const bool&. (**tested**, **upstream**; [#647](https://github.com/rysana-os/ftlc/issues/647)) `a008`
- std::is_default_constructible is now false for a std::priority_queue whose comparator has no default constructor. (**tested**, **upstream**; [#648](https://github.com/rysana-os/ftlc/issues/648)) `a009`
  - Note: The entry's test run with Clang and libc++ gives the old release's result; the new release agrees with libstdc++.
- std::priority_queue::swap now also swaps an empty comparator, so a swap function that the program defines for it is called. (**tested**, **upstream**; [#992](https://github.com/rysana-os/ftlc/issues/992)) `a010`
- std::copy, copy_n, copy_backward, move and move_backward now call the assignment operator that overload resolution selects for a trivially copyable class when that operator is not trivial; before, they copied the bytes. (**tested**) `a011`
  - Note: The entry's test run with Clang and libc++ gives the old release's result; the new release agrees with libstdc++.
- std::ranges::iter_move and iter_swap now pass the iterator to a user-defined iter_move or iter_swap with its own constness and value category; before, it was passed as a const lvalue. (**tested**, **upstream**; [#1056](https://github.com/rysana-os/ftlc/issues/1056)) `a012`
  - Note: The two entries show the helpers in algorithm.hpp and the function objects in ranges.hpp.
- std::unique_copy from input iterators to a forward iterator with the same value type no longer makes a copy of the element; it compares with the last element written. (**tested**, **upstream**; [#1131](https://github.com/rysana-os/ftlc/issues/1131)) `a015`
  - Note: The issue's example also shows a second effect: an element type without a copy constructor is now accepted.
- std::search_n now takes the count in the caller's own integer type, so a large unsigned count is no longer read as a negative one, and it has the standard order of template parameters, so a call that names them explicitly compiles. (**tested**, **upstream**; [#992](https://github.com/rysana-os/ftlc/issues/992)) `a019`
  - Note: Effect corrected from "compile-accepts": the issue's example is a built program that prints another result. The accepted call with explicit template arguments is the second effect, shown by the reader's test.
- std::partial_sort_copy now accepts an output element type that can be assigned from the input element but not constructed from it. (**tested**, **upstream**; [#1095](https://github.com/rysana-os/ftlc/issues/1095)) `a020`
  - Note: The issue's first case, the return type of std::iter_swap, gives the same result on both releases.
- The pointer overload of std::midpoint no longer takes part in overload resolution for pointers to void or to functions. (**tested**, **upstream**; [#1046](https://github.com/rysana-os/ftlc/issues/1046)) `a021`
- std::to_chars and the integer form of std::from_chars no longer take part in overload resolution for enumerations, pointers, classes and other types that are not integers. (**tested**, **upstream**; [#1046](https://github.com/rysana-os/ftlc/issues/1046)) `a022`
- std::advance no longer uses operator-- of an iterator whose category is not bidirectional, so a wrapper of a forward iterator whose operator-- cannot be instantiated now compiles. (**tested**, **upstream**; [#990](https://github.com/rysana-os/ftlc/issues/990)) `a023`
  - Note: By reading, a negative distance for a forward iterator that has a working operator-- now has no effect.
- Building a pair in a container with a polymorphic or scoped allocator from a non-const pair lvalue now passes its members as non-const lvalues. (**tested**, **upstream**; [#1126](https://github.com/rysana-os/ftlc/issues/1126)) `a025`
- On move assignment, vectors, strings, std::list, std::forward_list and the unordered containers now move an allocator that propagates instead of copying it, and swapping containers with propagating allocators calls the allocator's own swap function. (**tested**, **upstream**; [#1050](https://github.com/rysana-os/ftlc/issues/1050), [#1125](https://github.com/rysana-os/ftlc/issues/1125)) `a026`
  - Note: The string part and the swap of std::list are read from the code; the tests cover vector, list, forward_list and unordered_map.
- Move assignment between two non-empty node handles keeps the target's allocator when the allocator does not propagate on move assignment, and swap of two non-empty node handles exchanges the allocators only when they propagate on swap, with the allocator's own swap function. (**tested**, **upstream**; [#1125](https://github.com/rysana-os/ftlc/issues/1125)) `a027`
- Comparing or subtracting a vector or string iterator and an object that converts to that iterator type now compiles when the object is the right operand. (**tested**, **upstream**) `a029`
  - Note: Upstream's bullet says that iterators of strings and vectors no longer pick up the program's own operator templates; the entry shows the iterator operators rewritten with exact parameter types, which fits it, but no test of the reader has a program with such a template. The entry's test is rejected by libc++, as by the old release; the new release agrees with libstdc++.
- std::string_view can now be constructed from a contiguous range whose size comes from size() when its end sentinel cannot be subtracted from the iterator. (**tested**, **upstream**; [#1084](https://github.com/rysana-os/ftlc/issues/1084)) `a030`
- Selecting an element type of a very long pack (std::tuple_element, std::get, __type_pack_element) no longer needs one nested instantiation per position, so a tuple of 3000 elements no longer reaches the instantiation depth limit. (**tested**) `a031`
- A std::tuple can now be assigned from a std::array when its elements can be assigned, but not constructed, from the array's elements. (**tested**, **upstream**; [#1047](https://github.com/rysana-os/ftlc/issues/1047)) `a032`
- std::optional::or_else now accepts a function that returns a reference to, or a const, optional of the same type. (**tested**, **upstream**; [#1048](https://github.com/rysana-os/ftlc/issues/1048)) `a033`
- std::chrono::duration_cast, floor, ceil and round are now left out of overload resolution when the target is not a duration, and std::chrono::abs when the representation is unsigned. (**tested**, **upstream**; [#1044](https://github.com/rysana-os/ftlc/issues/1044), [#1142](https://github.com/rysana-os/ftlc/issues/1142), [#997](https://github.com/rysana-os/ftlc/issues/997)) `a040`
  - Note: By reading, a direct call of abs with an unsigned representation is now rejected.
- A std::chrono::duration whose representation is a class type can now be written to a narrow or wide stream, also with a width set. (**tested**; [#1138](https://github.com/rysana-os/ftlc/issues/1138)) `a041`
  - Note: Kind: the readers gave fix and looser. In the wide test libstdc++ rejects the program and libc++ accepts it with the same output as the new release. In the issue's third case the new release prints x2s where GCC with libstdc++ prints 2s, and the first two cases give the same result on both releases.
- std::chrono::time_point::min and max now use the duration's own min and max, so a specialization of duration_values is respected. (**tested**, **upstream**; [#1137](https://github.com/rysana-os/ftlc/issues/1137)) `a042`
- A call with double arguments through a using-declaration of std::fmin now chooses the library's double overload over a function template of the program; std::fmin and std::fmax have separate overloads for double. (**tested**, **upstream**; [#637](https://github.com/rysana-os/ftlc/issues/637), [#1810](https://github.com/rysana-os/ftlc/issues/1810)) `a044`
  - Note: Kind and effect corrected from "internal" and "unknown": the issue's example is rejected by 0.5.6 and compiles with 0.5.7. The reader's two tests show no difference. The example of [#1810](https://github.com/rysana-os/ftlc/issues/1810) prints 51 71 51.5 1.5 on 0.5.6 and 51 1 51.5 71.5 from 0.5.7 on; GCC and Clang print 51 71 1 1.5.
- exp, sin, cos, tan, sinh, cosh and tanh of std::complex<long double> are now computed with long double precision and range where long double is the 80-bit format. (**tested**, **upstream**; [#848](https://github.com/rysana-os/ftlc/issues/848)) `a045`
  - Note: One line of the issue's example, the sine of 1e4000, still gives a NaN with the new release where GCC gives a finite value.
- compare_exchange_strong and compare_exchange_weak of std::atomic and std::atomic_ref for a type with padding now ignore the padding bits. (**tested**, **upstream**; [#994](https://github.com/rysana-os/ftlc/issues/994), [#1298](https://github.com/rysana-os/ftlc/issues/1298)) `a046`
  - Note: In the test of std::atomic libc++ gives the old release's result; the new release agrees with GCC and libstdc++. The std::atomic_ref test could not be linked with Clang.
- std::locale::combine with the wchar_t codecvt facet now takes over the UTF-8 or non-UTF-8 conversion of the other locale. (**tested**, **upstream**; [#820](https://github.com/rysana-os/ftlc/issues/820)) `a047`
- std::is_error_code_enum and std::is_error_condition_enum are now derived from std::true_type or std::false_type, also for std::io_errc, std::errc and std::future_errc. (**tested**, **upstream**; [#1143](https://github.com/rysana-os/ftlc/issues/1143)) `a048`
  - Note: The second entry shows the mark of future_errc moving into the general template, and the definition of enable_borrowed_range moving to another header, which is not visible by itself.
- std::chrono::parse now fails when %C is given without a year of the century, accepts a sign with %C, a width with %F and a time zone offset without a sign, and ends a month or weekday name where it no longer matches. (**tested**, **upstream**; [#777](https://github.com/rysana-os/ftlc/issues/777), [#775](https://github.com/rysana-os/ftlc/issues/775), [#768](https://github.com/rysana-os/ftlc/issues/768), [#753](https://github.com/rysana-os/ftlc/issues/753), [#742](https://github.com/rysana-os/ftlc/issues/742)) `a051`
  - Note: In the example of [#742](https://github.com/rysana-os/ftlc/issues/742) the parse no longer fails and gives the year 2076, as GCC 16 does; the report expects -1976. In [#775](https://github.com/rysana-os/ftlc/issues/775) the one-digit %Ez offset is accepted where GCC 16 sets the failed state. libc++ could not be compared: it has no std::chrono::parse.
- std::chrono::parse now reads the fraction of a second after the decimal point character of the stream's locale, for narrow and wide streams. (**tested**, **upstream**; [#752](https://github.com/rysana-os/ftlc/issues/752)) `a053`
  - Note: libc++ could not be compared: it has no std::chrono::parse.
- A program that calls std::pow or std::hypot with two _Float32 arguments no longer stops with an illegal instruction. (**tested**) `a054`
  - Note: By reading, the code is shared by the other two-argument functions of <cmath>.
- std::chrono::duration::period is now the reduced ratio, for example ratio<1, 2> for a duration declared with ratio<2, 4>. (**tested**, **upstream**; [#997](https://github.com/rysana-os/ftlc/issues/997)) `a055`
- std::filesystem::path::assign, append and concat with an iterator pair convert wide characters to UTF-8 instead of cutting each one to a char. (**tested**, **upstream**; [#1053](https://github.com/rysana-os/ftlc/issues/1053)) `a060`
- Formatting a range of pairs as a map now applies the fill, alignment and width given for the elements, as in {::*>8}. (**tested**, **upstream**; [#735](https://github.com/rysana-os/ftlc/issues/735)) `a063`
- Formatting a pair or tuple with an invalid specification such as {:d} or {::d} now throws std::format_error instead of ignoring it, in narrow and wide formatting. (**tested**, **upstream**; [#735](https://github.com/rysana-os/ftlc/issues/735)) `a064`
  - Note: In the issue's example std::format is called with a constant format string: GCC and Clang reject it when compiling, the new release builds it and the program stops with the exception, and the report expects the specification to be applied. The wide entry also shows that the wide formatter of a pair is disabled when an element type has no formatter, which belongs to the change about disabled formatters.
- std::formatter for a type that cannot be formatted, or for a container, pair or tuple of such a type, is now a disabled specialization that is not default constructible or copyable. (**tested**; [#334](https://github.com/rysana-os/ftlc/issues/334), [#1380](https://github.com/rysana-os/ftlc/issues/1380), [#1363](https://github.com/rysana-os/ftlc/issues/1363)) `a065`
  - Note: A second effect, seen in [#1363](https://github.com/rysana-os/ftlc/issues/1363), is that a program that creates such an object is now rejected.
- basic_format_args::get and basic_format_context::arg now return an empty argument for indexes of 2^63 and above, instead of reading outside the argument array. (**tested**) `a068`
- std::vformat now throws std::format_error for an argument number too large for the integer type, and for a nested argument number with a leading zero. (**tested**, **upstream**; [#1043](https://github.com/rysana-os/ftlc/issues/1043), [#995](https://github.com/rysana-os/ftlc/issues/995)) `a069`
  - Note: The second case of [#995](https://github.com/rysana-os/ftlc/issues/995), std::format with a format string that is not a constant, is still accepted by the new release.
- std::span can now be constructed from a temporary of a user type for which enable_borrowed_range is true. (**tested**, **upstream**; [#1084](https://github.com/rysana-os/ftlc/issues/1084)) `a070`
- std::span can now be constructed from a range whose begin, end or size are free functions found by argument-dependent lookup. (**tested**, **upstream**; [#1084](https://github.com/rysana-os/ftlc/issues/1084)) `a071`
- The char streams now use the ctype<char> facet of their locale to decide what is white space, for operator>> and std::ws. (**tested**, **upstream**; [#767](https://github.com/rysana-os/ftlc/issues/767)) `a072`
- widen and narrow of the char streams now call the locale's ctype<char> facet, and std::endl, getline and get use the widened newline. (**tested**, **upstream**; [#764](https://github.com/rysana-os/ftlc/issues/764), [#1088](https://github.com/rysana-os/ftlc/issues/1088)) `a073`
- Output of numbers, bool and pointers to a char stream now calls the num_put facet of the stream's locale, so a program's own facet takes effect. (**tested**, **upstream**; [#765](https://github.com/rysana-os/ftlc/issues/765)) `a074`
- Input of bool without boolalpha and of void* now calls the num_get facet of the stream's locale, and a num_get facet of the program's own takes effect without a numpunct facet having been created. (**tested**, **upstream**; [#765](https://github.com/rysana-os/ftlc/issues/765)) `a075`
- Reading the text -9223372036854775806 into a bool now sets failbit and stores true; before, the stream stayed good and the bool was not changed. (**tested**, **upstream**; [#1079](https://github.com/rysana-os/ftlc/issues/1079), [#1474](https://github.com/rysana-os/ftlc/issues/1474)) `a076`
- std::ios_base::xalloc can now be called from several threads at the same time and gives each call its own index. (**tested**, **upstream**; [#1054](https://github.com/rysana-os/ftlc/issues/1054)) `a077`
  - Note: The reader wrote no test; the issue's example shows the difference.
- Streams and stream buffers now start with the global locale set by std::locale::global, instead of always with the classic one. (**tested**, **upstream**; [#740](https://github.com/rysana-os/ftlc/issues/740)) `a078`
- std::streambuf::swap now also exchanges the locales of the two buffers. (**tested**, **upstream**; [#1081](https://github.com/rysana-os/ftlc/issues/1081)) `a079`
- Exceptions from the stream buffer in readsome, putback, unget, tellg and seekg are now caught and set badbit, instead of leaving the function. (**tested**, **upstream**; [#1042](https://github.com/rysana-os/ftlc/issues/1042), [#992](https://github.com/rysana-os/ftlc/issues/992)) `a080`
- std::isalpha and the other character tests, std::toupper and std::tolower with a locale argument now use the ctype facet of that locale. (**tested**, **upstream**; [#766](https://github.com/rysana-os/ftlc/issues/766)) `a081`
- Reading a number with thousands separators now sets failbit when a group follows one that the locale's grouping declares unlimited. (**tested**, **upstream**; [#844](https://github.com/rysana-os/ftlc/issues/844)) `a083`
  - Note: The entry's test run with Clang and libc++ gives the old release's result; the new release agrees with libstdc++.
- Reading a bool with boolalpha in a locale where the name of one value is the beginning of the other's now accepts the shorter name when another character follows. (**tested**, **upstream**; [#1133](https://github.com/rysana-os/ftlc/issues/1133)) `a085`
  - Note: The other cases of the issue, about a ctype facet that widens digits, give the same result on both releases.
- std::put_time now calls the time_put facet of the stream's locale. (**tested**, **upstream**; [#763](https://github.com/rysana-os/ftlc/issues/763)) `a086`
  - Note: The second half of the issue's example, a time_get facet with std::get_time, is still not called by the new release.
- A default-constructed std::layout_stride::mapping now has the strides of layout_right instead of zeros. (**tested**, **upstream**; [#808](https://github.com/rysana-os/ftlc/issues/808)) `a089`
- std::submdspan now keeps layout_right or layout_left when the selected part is contiguous in that layout, instead of always returning layout_stride. (**tested**; [#791](https://github.com/rysana-os/ftlc/issues/791)) `a092`
  - Note: Kind corrected from "behaviour": GCC gives the new result, and the issue's example changes to the expected one at this release. libc++ could not be compared: it has no std::submdspan.
- std::unique_ptr's converting move assignment is now available when the deleter is a reference, and when it can only be assigned from the other deleter and not converted from it. (**tested**, **upstream**; [#1093](https://github.com/rysana-os/ftlc/issues/1093)) `a093`
- std::shared_ptr's constructor with deleter and allocator now keeps the type of the given pointer for the deleter, accepts nullptr, and accepts a deleter that can only be moved. (**tested**, **upstream**; [#993](https://github.com/rysana-os/ftlc/issues/993), [#1091](https://github.com/rysana-os/ftlc/issues/1091)) `a095`
- A std::shared_ptr constructed from a null pointer of type T* now owns it: use_count is 1 instead of 0. (**tested**, **upstream**; [#993](https://github.com/rysana-os/ftlc/issues/993)) `a096`
- std::make_shared for arrays of over-aligned elements now copy-constructs the elements from the given value instead of default-constructing and then assigning them. (**tested**, **upstream**; [#1124](https://github.com/rysana-os/ftlc/issues/1124)) `a098`
- std::get_deleter<const D> now finds the deleter of a shared_ptr. (**tested**, **upstream**; [#993](https://github.com/rysana-os/ftlc/issues/993)) `a099`
- std::reinterpret_pointer_cast now keeps the address of the pointer; before, a cast between related classes could shift it as static_pointer_cast does. (**tested**, **upstream**; [#993](https://github.com/rysana-os/ftlc/issues/993)) `a100`
- std::mersenne_twister_engine with a result type narrower than int and a smaller word size now gives numbers within the word size. (**tested**, **upstream**; [#1080](https://github.com/rysana-os/ftlc/issues/1080)) `a102`
- Seeding a linear_congruential_engine whose modulus is 2^32 from a seed sequence now gives another state, the same as with libstdc++. (**tested**, **upstream**; [#1002](https://github.com/rysana-os/ftlc/issues/1002)) `a104`
- std::ranges::distance now ignores a size member that returns bool and counts the elements instead. (**tested**, **upstream**; [#1056](https://github.com/rysana-os/ftlc/issues/1056)) `a105`
- views::split, views::filter, views::common and views::join on a range whose end, or whose inner ranges' end, has another type than the begin now return std::ranges::split_view, filter_view, common_view and join_view. (**tested**, **upstream**; [#833](https://github.com/rysana-os/ftlc/issues/833), [#805](https://github.com/rysana-os/ftlc/issues/805), [#832](https://github.com/rysana-os/ftlc/issues/832)) `a109`
  - Note: In the example of [#832](https://github.com/rysana-os/ftlc/issues/832) creating the filter view no longer reads the first element of the stream; the lines for transform, take, drop, take_while and drop_while are as before.
- std::ranges::size and sized_range now accept a size() that returns a reference to an integer, and use a free size() when the member size() does not return an integer. (**tested**, **upstream**; [#1132](https://github.com/rysana-os/ftlc/issues/1132), [#1056](https://github.com/rysana-os/ftlc/issues/1056)) `a110`
- views::as_const now returns ref_view<const R> for an lvalue container, and all_t of the argument for a view that is already constant. (**tested**, **upstream**; [#807](https://github.com/rysana-os/ftlc/issues/807)) `a111`
  - Note: libc++ could not be compared: it has no views::as_const.
- Iterating views::cartesian_product with a single-pass first range, such as views::istream, and an owned container no longer skips an element of the first range. (**tested**, **upstream**; [#804](https://github.com/rysana-os/ftlc/issues/804)) `a112`
  - Note: libc++ could not be compared: it has no views::cartesian_product.
- std::ranges::move and move_backward now check the output against the type that the iterator's own iter_move returns. (**tested**, **upstream**; [#1128](https://github.com/rysana-os/ftlc/issues/1128)) `a114`
- std::ranges::shuffle(first, last, g) now accepts a sentinel of another type than the iterator. (**tested**, **upstream**; [#1127](https://github.com/rysana-os/ftlc/issues/1127)) `a117`
- A std::regex compiled with the nosubs flag now refuses a back-reference in the pattern with regex_error (error_backref). (**tested**, **upstream**; [#1144](https://github.com/rysana-os/ftlc/issues/1144)) `a120`
  - Note: The readers gave fix and stricter as kind.
- After an empty match, std::regex_iterator now tries for a non-empty match with the current position as the start of the text, so ^ can match there. (**tested**, **upstream**; [#760](https://github.com/rysana-os/ftlc/issues/760)) `a122`
  - Note: The entry's test run with Clang and libc++ gives the old release's result; the new release agrees with libstdc++.
- regex_iterator and regex_token_iterator objects now compare equal only if they also have the same range, expression, flags and list of sub-matches. (**tested**, **upstream**; [#780](https://github.com/rysana-os/ftlc/issues/780)) `a123`
- regex_search, regex_match and regex_replace with match_prev_avail now look at the character before the first iterator when the iterators are not contiguous, such as those of std::list. (**tested**, **upstream**; [#835](https://github.com/rysana-os/ftlc/issues/835)) `a124`
  - Note: In the entry's test the new release agrees with libstdc++; libc++ gives a third result.
- emit_on_flush, noemit_on_flush and flush_emit now work on a std::basic_osyncstream with an allocator other than std::allocator. (**tested**, **upstream**; [#827](https://github.com/rysana-os/ftlc/issues/827)) `a126`
  - Note: libc++ could not be compared: it has no std::basic_osyncstream.
- std::ispanstream::span() now returns what the buffer's span() returns, which is the written part when the stream is also open for writing. (**tested**, **upstream**; [#825](https://github.com/rysana-os/ftlc/issues/825)) `a129`
  - Note: libc++ could not be compared: it has no <spanstream>.
- std::is_nothrow_convertible now looks only at the implicit conversion, no longer also at direct initialization. (**tested**, **upstream**; [#1119](https://github.com/rysana-os/ftlc/issues/1119)) `a136`
- std::strong_order, weak_order and partial_order now pass their arguments on with value category and constness, so a user-defined overload for non-const or rvalue arguments is used. (**tested**, **upstream**; [#1117](https://github.com/rysana-os/ftlc/issues/1117)) `a138`
- Library functions that hold elements in temporaries, such as std::sort, now use the iterator's value_type when *it returns a reference to a proxy object. (**tested**, **upstream**; [#830](https://github.com/rysana-os/ftlc/issues/830)) `a139`
  - Note: In the entry's test the new release agrees with libstdc++; libc++ gives a third result.
- is_assignable for std::pair from a two-element tuple or array is now true only if both members are assignable. (**tested**, **upstream**; [#1047](https://github.com/rysana-os/ftlc/issues/1047)) `a140`
- std::is_heap and the heap algorithms now pass *(it + n) to the comparison, so an iterator whose operator[] returns a proxy works in more cases. (**tested**) `a141`
  - Note: [#830](https://github.com/rysana-os/ftlc/issues/830), linked to the change about proxy references, also names the heap algorithms, but the heap line of its example is the same on both releases. Some uses of base[n] remain in the other heap functions.
- std::valarray::apply now accepts the name of an overloaded function. (**tested**, **upstream**; [#997](https://github.com/rysana-os/ftlc/issues/997)) `a143`
- std::variant with a bool alternative now accepts an object that has both operator bool and a conversion to a pointer. (**tested**, **upstream**; [#1100](https://github.com/rysana-os/ftlc/issues/1100)) `a145`
- The converting constructors of std::expected<T, E> from const T& and T&& are now explicit when T itself is not implicitly convertible, so is_convertible_v<const T&, expected<T, E>> is false for such a T. (**tested**, **upstream**; [#992](https://github.com/rysana-os/ftlc/issues/992)) `a151`
- The result of std::not_fn is no longer callable through its const overload when the wrapped object is not callable with the qualifiers of the call. (**tested**, **upstream**; [#1104](https://github.com/rysana-os/ftlc/issues/1104)) `a155`
- std::reference_wrapper<T> now converts its constructor argument with the argument's own value category, so an rvalue that converts to T& through an rvalue-qualified conversion operator is accepted. (**tested**, **upstream**; [#1116](https://github.com/rysana-os/ftlc/issues/1116)) `a156`
  - Note: The issue's first example shows a second effect: with both operators present, a built program now uses the rvalue-qualified one.
- The object returned by std::bind is now reported as callable only when the bound function can be called with the resulting arguments. (**tested**, **upstream**; [#1104](https://github.com/rysana-os/ftlc/issues/1104)) `a157`
  - Note: Kind and effect corrected from "behaviour" and "unknown" after the issue's example. The reader's own test shows no difference; in it libc++ agrees with both releases, and libstdc++ reports bind<R> as callable where they do not.
- std::regex now accepts character class names in any letter case, such as [[:ALPHA:]], and the names [:d:] and [:s:]. (**tested**, **upstream**; [#779](https://github.com/rysana-os/ftlc/issues/779)) `a159`
- Small std::vector buffers of over-aligned element types are now aligned as the type asks when the program defines its own malloc. (**tested**, **upstream**; [#517](https://github.com/rysana-os/ftlc/issues/517)) `a160`

</details>

<details><summary><b>c++/classes</b> (12)</summary>

- A class first named inside the body of another class ('struct X { struct Y* p; };') is now declared in the surrounding namespace, so that it is found there also when another namespace has a class of that name. (**tested**; [#1067](https://github.com/rysana-os/ftlc/issues/1067)) `c010`
  - Note: Kind and effect changed from unknown: the issue's example is rejected by 0.5.6 and accepted by 0.5.7. Not tested by the reader.
- `Base::operator=(std::move(x))` with a derived object and an implicit assignment operator moves the base part instead of copying it. (**tested**, **upstream**; [#907](https://github.com/rysana-os/ftlc/issues/907)) `c020`
- In `a ?: b` with a class object made by the first operand, that object is used directly and no longer copied. (**tested**, **upstream**; [#1163](https://github.com/rysana-os/ftlc/issues/1163)) `c024`
  - Note: The issue reports a crash on a64-macos and a rejected program with std::unique_ptr; on x64-linux its first example gives the expected result with every release, so the table shows no change.
- [[no_unique_address]] and alignas (or an aligned attribute) can now stand together on a member declaration, in either order and with several members in one declaration. (**tested**, **upstream**; [#1070](https://github.com/rysana-os/ftlc/issues/1070)) `c039`
  - Note: Two halves of one change (strip_attributes and Parser::class_body), for the two orders of the internal marks. The sizes differ between compilers: for one struct of the test GCC gives 8 and Clang and 0.5.7 give 16; for an empty [[no_unique_address]] alignas(16) member between a char and an int GCC and Clang give 16 and 0.5.7 gives 32.
- Calling a captureless lambda through a function pointer no longer makes one extra move of a class parameter passed by value. (**tested**) `c059`
  - Note: The difference is in the number of move constructor calls.
- A type trait such as std::is_default_constructible now evaluates default member initializers with the access rights of the class that has the member, and a trait used inside such an initializer does not take over that class's access rights. (**tested**, **upstream**; [#464](https://github.com/rysana-os/ftlc/issues/464)) `c063`
  - Note: Two halves of one change (Parser::access_classes and Parser::trait_probe). Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- A static data member declared constinit without const can be modified; before, some forms, such as those in a class template, were treated as read-only. (**tested**, **upstream**; [#260](https://github.com/rysana-os/ftlc/issues/260)) `c065`
  - Note: The issue's first example has been as expected since 0.5.5 and does not change here.
- When a constructor made by the compiler is left by an exception during the construction of a later virtual base, the virtual bases already built are destroyed. (*read*) `c066`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- If the body of a delegating constructor of a class with virtual bases throws while a base class subobject is being built, the virtual bases are destroyed once; before, they were destroyed twice. (**tested**, **upstream**) `c070`
- Catching a pointer to a class by a base that is itself a base of a virtual base now gives the right address. (**tested**, **upstream**; [#617](https://github.com/rysana-os/ftlc/issues/617)) `c078`
- An exception of a class derived from a library class such as std::string or std::vector is now caught by a handler for that library class. (**tested**, **upstream**; [#465](https://github.com/rysana-os/ftlc/issues/465)) `c079`
- A lambda in a default member initializer now has the same type in every constructor of the class, so static variables that depend on it are shared. (**tested**, **upstream**; [#1105](https://github.com/rysana-os/ftlc/issues/1105)) `c091`
  - Note: Upstream names the issue in the bullet on several source files; the reader's test shows the change with several constructors.

</details>

<details><summary><b>c++/constant-evaluation</b> (6)</summary>

- Global objects of classes with virtual functions and a constexpr constructor are initialised at compile time, so earlier dynamic initialisers see their values. (**tested**, **upstream**; [#367](https://github.com/rysana-os/ftlc/issues/367)) `c018`
- A constexpr pointer to member declared inside a function can be used in constant expressions, for example in static_assert or as a template argument. (**tested**, **upstream**; [#1160](https://github.com/rysana-os/ftlc/issues/1160)) `c035`
  - Note: A pointer to member with a non-constant initializer was and is rejected (second test).
- A static local variable that is a pointer to member, or a constexpr one whose initializer makes temporaries, is now initialised at compile time, so its value can be used in static_assert. (**tested**, **upstream**; [#888](https://github.com/rysana-os/ftlc/issues/888)) `c072`
  - Note: Kind and effect changed from speed: with 0.5.6 the false static assertion of the issue's example passes with a warning, with 0.5.7 it is an error. The run-time value is the same either way, and the guarded initialisation at run time is no longer needed. No test of the reader's shows a difference.
- In constant evaluation, initializing an empty member that shares its address with data no longer overwrites that data. (**tested**, **upstream**; [#1120](https://github.com/rysana-os/ftlc/issues/1120)) `c075`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- A global object whose initializer holds pointers to the object itself is now initialized at compile time, so other global initializers that run earlier see its final value. (**tested**, **upstream**; [#369](https://github.com/rysana-os/ftlc/issues/369)) `c076`
- Vector types with long double elements no longer stop with 'global initializer is not a compile-time constant'. (**tested**, **upstream**; [#712](https://github.com/rysana-os/ftlc/issues/712)) `c130`
  - Note: Kind and effect changed from unknown / diagnostic: the issue's example, which only stores such a vector, is rejected by 0.5.6 and accepted by 0.5.7. The reader's test is still rejected, with the message 'invalid vector type: the element is not arithmetic'; GCC and Clang accept it.

</details>

<details><summary><b>c++/overload-and-lookup</b> (27)</summary>

- In a nested class, a member that has the name of an enclosing class is found as the member instead of the class. (**tested**, **upstream**; [#933](https://github.com/rysana-os/ftlc/issues/933)) `c005`
- In `c ? base : derived`, the base operand is no longer considered convertible to the derived class, so the expression has the base type instead of being rejected. (**tested**, **upstream**; [#909](https://github.com/rysana-os/ftlc/issues/909)) `c022`
- Overloaded function templates that differ only in the member-pointer or function-pointer type of a value parameter are now told apart by the argument, in calls and when the address of such a template is taken. (**tested**, **upstream**; [#908](https://github.com/rysana-os/ftlc/issues/908)) `c026`
  - Note: Two halves of one change, both through the new Parser::pointer_args_fit. Main effect: calls that were rejected are accepted; when the address is taken, another overload can be chosen (wrong-code in the reader's test).
- A using-directive that names an inline namespace, such as 'using namespace A::v1;', makes only the names of that inline namespace visible, no longer all names of the enclosing namespace A. (**tested**, **upstream**; [#958](https://github.com/rysana-os/ftlc/issues/958)) `c049`
  - Note: A name that was wrongly visible before can now be undeclared (second test, also rejected by GCC and Clang).
- In C++, the value of a post-increment or post-decrement of a bit-field now has the declared type of the field instead of being promoted to int, so for example 's.a++ - 1 < 0' with an unsigned field is false. (**tested**) `c057`
  - Note: GCC gives the result of the old release here, Clang that of the new one. Upstream's bullet on differences from GCC names a bit-field in '?:' but not this case.
- In the search for a member through virtual bases, a data member or using-declaration of a class now hides the member of the same name in its virtual base. (**tested**, **upstream**; [#419](https://github.com/rysana-os/ftlc/issues/419)) `c062`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- A braced list is now checked against std::pair with explicit constructors taken into account: a std::map can be initialised with an extra pair of braces, and a call with a braced list can become ambiguous where another overload was chosen before. (**tested**, **upstream**; [#1069](https://github.com/rysana-os/ftlc/issues/1069), [#113](https://github.com/rysana-os/ftlc/issues/113)) `c067`
  - Note: Kind and effect changed from behaviour / compile-rejects: the example of [#1069](https://github.com/rysana-os/ftlc/issues/1069) is rejected by 0.5.6 and accepted by 0.5.7. The other visible effect is that of the reader's test, a call that is now ambiguous; GCC reports it too, Clang chooses the overload of the old release.
- Copy-initialization of a class whose copy constructor is explicit now considers its other constructors, such as a constructor template; before, it was rejected. (**tested**, **upstream**; [#656](https://github.com/rysana-os/ftlc/issues/656)) `c069`
- Comparison of an object with a function name through a defaulted operator== converts the function to a pointer first. (**tested**, **upstream**; [#481](https://github.com/rysana-os/ftlc/issues/481)) `c073`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- The operators && and || on objects of a class derived from a library class use the conversion to bool of the derived class; before, the library base was used and the expression could be rejected. (**tested**, **upstream**; [#954](https://github.com/rysana-os/ftlc/issues/954)) `c080`
  - Note: The messages differ because the library base is another one (std::string in the reader's test, std::vector in the issue).
- Pointers to const and pointers to non-const of the same class are no longer mixed up in template argument deduction, for example for the results of std::get_if on a const and a non-const std::variant. (**tested**, **upstream**; [#1071](https://github.com/rysana-os/ftlc/issues/1071)) `c082`
  - Note: Effect changed from unknown and the summary written after the issue. The reader's words: pointer types with a const mark that the compiler makes from a cached type no longer keep that type's cached qualified forms. No test of the reader's shows the change; the issue's example does.
- In C++, the right side of a compound assignment is now evaluated before the left side also when only the left side has side effects, as in 'a[i++] += i', and when the right side is a class object that converts to a number. (**tested**, **upstream**; [#985](https://github.com/rysana-os/ftlc/issues/985)) `c083`
  - Note: Upstream states the new order as intended, as what the C++ standard asks where GCC differs. Clang gives the results of the new release; GCC differs from both for 'a[i++] += i'.
- A compound assignment or increment of a bit-field whose object is a comma expression, such as '(n++, s).a += 2', now evaluates the object expression once instead of twice. (**tested**, **upstream**; [#963](https://github.com/rysana-os/ftlc/issues/963)) `c085`
- In 'p->v.push_back(x)' and 'p->v[i]' for std::vector and std::string, the object is now determined before the argument is evaluated, so an argument that changes 'p' no longer changes which object is used. (**tested**, **upstream**; [#1045](https://github.com/rysana-os/ftlc/issues/1045)) `c086`
  - Note: For member functions of std::string the reader's tests show no difference; for std::vector::push_back and the index operator of both classes they do.
- A call through a function pointer that was cast to another type no longer considers functions that return a different class, or a class instead of a reference, and converts a returned reference to the expected type. (**tested**, **upstream**; [#1064](https://github.com/rysana-os/ftlc/issues/1064)) `c087`
  - Note: Kind and effect changed from behaviour / wrong-code: the issue's example is rejected by 0.5.6 and accepted by 0.5.7. In the reader's test a function returning Der& is called as one returning Base&, which the language leaves undefined; the old release, GCC and Clang return the unchanged address, the new release the address of the base part.
- swap(a, b) now chooses among all fitting swap functions of the arguments' namespace by overload resolution; before, the first fitting one in declaration order was called. (**tested**, **upstream**; [#983](https://github.com/rysana-os/ftlc/issues/983)) `c096`
  - Note: The other visible effect is that an ambiguous unqualified call to swap is now an error, which upstream lists among the invalid programs that compiled before.
- An unqualified swap on objects of a class that cannot be moved now finds a swap function written for its base class. (**tested**, **upstream**; [#982](https://github.com/rysana-os/ftlc/issues/982)) `c097`
- In overload resolution, a list with one designated initializer, such as '{.x = 1}', no longer matches a number, so f({{.x = 1}}) chooses a vector of structs over a vector of int. (**tested**, **upstream**; [#344](https://github.com/rysana-os/ftlc/issues/344)) `c100`
  - Note: The issue's first example has been as expected since 0.5.5 and does not change here. Whether the issue's case with members inherited from a base class changes was not seen in a hunk.
- In overload resolution, a designated initializer that names a member of a base class no longer matches the derived class. (**tested**, **upstream**; [#315](https://github.com/rysana-os/ftlc/issues/315)) `c101`
- In overload resolution, an object with a conversion to a function pointer matches a std::function parameter only if the function can be called with that signature. (**tested**, **upstream**; [#1073](https://github.com/rysana-os/ftlc/issues/1073)) `c102`
- An inherited conversion function to std::string& or std::string is now considered when an argument is matched with a std::string parameter. (**tested**, **upstream**; [#643](https://github.com/rysana-os/ftlc/issues/643)) `c103`
  - Note: The old messages differ: the reader's test calls a function, the issue uses operator[] of std::map.
- In overload resolution, a list of two objects of a class is taken as an iterator range for a std::vector only if the class has operator*. (**tested**, **upstream**; [#316](https://github.com/rysana-os/ftlc/issues/316)) `c104`
- Between a constructor and an inherited constructor, the comparison looks only at the parameters for which arguments are given, not at trailing default parameters. (**tested**, **upstream**; [#913](https://github.com/rysana-os/ftlc/issues/913)) `c105`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- Functions in an unnamed inline namespace directly at global scope are treated as members of the global namespace in overload resolution. (*read*) `c108`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- Whether an operator== also serves with reversed operands now depends on an operator!= with the same parameter types; an unrelated operator!= template no longer turns the reversed form off. (**tested**, **upstream**; [#747](https://github.com/rysana-os/ftlc/issues/747)) `c109`
  - Note: The issue shows the opposite case of the reader's test: a call that was ambiguous because the reversed form was not turned off.
- A static member function that was already picked from an overload set, for example a function template's value parameter, can now be passed to a function template that takes it by reference. (**tested**, **upstream**; [#96](https://github.com/rysana-os/ftlc/issues/96)) `c124`
- In a requires-expression and in decltype under SFINAE, a program's function that shares its name only with a C library function is no longer taken for an overload set, so the expression is now valid. (**tested**) `c125`
  - Note: An earlier form of the reader's test that also had sizeof(&index) inside the requires-expression gives false with both releases and true with GCC and Clang.

</details>

<details><summary><b>c++/parse</b> (12)</summary>

- A member function or local declaration whose parenthesised name is also the name of a type (`int (foo)(int)`) is accepted. (**tested**, **upstream**; [#924](https://github.com/rysana-os/ftlc/issues/924)) `c012`
  - Note: The issue has a repeated typedef, the reader's test a function.
- Member calls qualified with the full library type name, such as `v.std::vector<int>::size()` and `s.std::string::size()`, are accepted. (**tested**, **upstream**; [#1107](https://github.com/rysana-os/ftlc/issues/1107)) `c025`
  - Note: In the issue the type is a template parameter and the result of a requires-expression changes.
- A block-scope 'extern' declaration with __attribute__((weak)) inside an inline function is now weak: the address of an undefined variable is null there. (**tested**) `c032`
  - Note: In 0.5.6 the reader's program linked and reported a non-null address.
- In C++, a std::function (or similar wrapper) can be declared with '=' in the condition of an if statement: 'if (std::function<int()> f = g())'. (**tested**, **upstream**; [#1068](https://github.com/rysana-os/ftlc/issues/1068)) `c034`
- In C++, a statement can start with __remove_cv(T), __remove_reference(T), __remove_cvref(T), __remove_pointer(T) or __underlying_type(E) used as the type of a declaration. (**tested**, **upstream**; [#1158](https://github.com/rysana-os/ftlc/issues/1158)) `c036`
  - Note: GCC accepts the test. Clang rejects __remove_cv, __remove_reference, __remove_cvref and __remove_pointer in this form.
- An alias for std declared inside a namespace, 'namespace N { namespace s = std; }', can be used from outside as N::s::name. (**tested**, **upstream**; [#948](https://github.com/rysana-os/ftlc/issues/948)) `c050`
- In C++, a compound assignment to a nested comma expression that ends in an assignment, such as '(n++, (m++, s.c = 3)) += 4', is now accepted for bit-fields. (**tested**) `c084`
- The default argument of a lambda parameter can name a constexpr or const variable of the enclosing function when the lambda is called outside that function. (**tested**, **upstream**; [#975](https://github.com/rysana-os/ftlc/issues/975), [#1811](https://github.com/rysana-os/ftlc/issues/1811)) `c092`
  - Note: Clang accepts the reader's test; GCC rejects the use of a local variable in this place. An earlier form with a static local variable in the default argument is accepted by the new release and rejected by GCC and Clang. The second example of [#1811](https://github.com/rysana-os/ftlc/issues/1811), a generic lambda whose template parameter has the name of an outer constexpr variable, compiles up to 0.5.6; from 0.5.7 on it is rejected with "redefinition of 'n'". Its first example is rejected by every release.
- A default argument that contains '>' is now evaluated in full when the call stands inside a template argument list, as in 'I<f()>' with 'int f(int a = 3 > 2)'; before, the part from '>' on was ignored. (**tested**) `c093`
- The attributes always_inline and noinline on a lambda are taken over. (*read*, **upstream**; [#1149](https://github.com/rysana-os/ftlc/issues/1149)) `c095`
  - Note: Read from the source: the reader's test only shows that both releases accept the attributes. The issue's result has to be read from the generated a64 code, which the table does not show.
- A member function template defined outside its class with the qualified name in parentheses, as in `int (N::S::f)(T t)`, is now accepted. (**tested**, **upstream**; [#658](https://github.com/rysana-os/ftlc/issues/658)) `c116`
- Functions declared in templates with their name in parentheses, such as `int (first)(T);`, no longer give the error "use of undeclared identifier". (**tested**, **upstream**; [#655](https://github.com/rysana-os/ftlc/issues/655)) `c129`

</details>

<details><summary><b>c++/templates</b> (18)</summary>

- Explicit instantiations of single members of a class template (`template Box<int>::Box(int);`, destructors, member functions, also with a namespace) produce definitions in the object file. (**tested**, **upstream**; [#1152](https://github.com/rysana-os/ftlc/issues/1152), [#1929](https://github.com/rysana-os/ftlc/issues/1929) (probable)) `c014`
  - Note: The reader's tests link the instantiating object from an archive; the issue gives both files in one command and had the old message 'use of undeclared identifier'. The example of [#1929](https://github.com/rysana-os/ftlc/issues/1929), with an explicit instantiation of a constructor, exits 0 up to 0.5.6, as the report expects and as with Clang, and exits 1 from 0.5.7 on; the result depends on the order of the files.
- A partial specialization of a static member variable template is also considered when the primary template already has an initializer. (*read*) `c060`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- A constrained variable template can be named with a template parameter as its argument inside a function template's signature, such as 'A<big<N>>'; before, this was rejected with 'template constraint failure'. (**tested**, **upstream**; [#677](https://github.com/rysana-os/ftlc/issues/677)) `c061`
- Parameter types of constructors in class templates are no longer completed when the constructor is only declared. (*read*) `c064`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- When only some template arguments are given explicitly, the parameters inside a library class pattern (such as the element type of std::vector) are no longer taken as already given. (*read*; [#1072](https://github.com/rysana-os/ftlc/issues/1072) (probable)) `c077`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- Naming an overloaded static member function template with explicit arguments, such as 'S::f<int>', now considers all matching templates and their constraints; before, the first one that could be instantiated was taken. (**tested**) `c081`
  - Note: With a leading '&' ('&S::f<long>') both releases choose the first template although its constraint is not met; GCC and Clang choose the second.
- Conversion function templates with an explicit object parameter, such as 'template <class T> operator T(this const S&)', are now used in conversions. (**tested**) `c110`
- An explicit or partial specialization of a variable template whose type is written with decltype(...) is now accepted. (**tested**, **upstream**; [#1036](https://github.com/rysana-os/ftlc/issues/1036)) `c111`
  - Note: The issue shows a partial specialization with the old message 'cannot parse template declaration', the reader's test an explicit one with 'redefinition of'. An earlier form of the reader's test, a struct with a static member template of such a type, is rejected by the new release and accepted by GCC and Clang.
- A name in the parentheses of a template declaration is now looked up among the template's own parameters first: 'template <int N> int v(N);' initialises a variable template, and 'template <typename T> void f(T);' stays a function when a global constant is also called T. (**tested**, **upstream**; [#1075](https://github.com/rysana-os/ftlc/issues/1075)) `c112`
  - Note: The second half of the summary comes from the issue and the source. There the effect is another result of overload resolution (wrong-code), not a rejected program.
- A constructor template of a class template can be specialized explicitly, and a member function template can be when the class also has an ordinary function of the same name. (**tested**, **upstream**; [#915](https://github.com/rysana-os/ftlc/issues/915)) `c113`
- An explicit specialization of a static member variable template can be declared without an initializer and defined later. (**tested**, **upstream**; [#374](https://github.com/rysana-os/ftlc/issues/374)) `c114`
- A null pointer given as template argument to an overloaded function template now has the parameter's pointer type inside the template, so that partial specializations for pointer values are chosen. (**tested**, **upstream**; [#935](https://github.com/rysana-os/ftlc/issues/935)) `c119`
  - Note: The program of [#935](https://github.com/rysana-os/ftlc/issues/935) needs Boost and was not run; the maintainer states it as fixed in 0.5.7.
- The type of a member template's value parameter is now worked out with the class that owns the template as the current class, so that a protected member template of its base can be named there. (**tested**, **upstream**; [#54](https://github.com/rysana-os/ftlc/issues/54)) `c120`
  - Note: Kind and effect changed from unknown on the ground of the issue's example; no test of the reader connects the example with this hunk.
- A library class template named with a not yet needed instance of a program's class template, such as `std::vector<Bad<int>>` in an alias, no longer instantiates that class. (**tested**, **upstream**; [#974](https://github.com/rysana-os/ftlc/issues/974), [#914](https://github.com/rysana-os/ftlc/issues/914) (probable), [#1765](https://github.com/rysana-os/ftlc/issues/1765)) `c121`
  - Note: The example of [#1765](https://github.com/rysana-os/ftlc/issues/1765), a class derived from std::vector<Item<int>>, builds and exits 0 up to 0.5.6; from 0.5.7 on it is rejected with "no overload of 'empty' takes 0 arguments".
- Library templates over a nested class of a class template (list, vector, pair, function and others) now work when the nested class is defined outside the class, further down. (**tested**, **upstream**; [#1085](https://github.com/rysana-os/ftlc/issues/1085)) `c122`
  - Note: In the issue a global alias of the same name was taken instead, so the program gave a wrong result; in the reader's test there is none and the program was rejected. The issue's example was as expected up to 0.5.4 and differed in 0.5.5 and 0.5.6.
- A function template that uses an alias template of another class (`D::need<T>`, built on enable_if) is now dropped from overload resolution when the alias fails, instead of an error. (**tested**, **upstream**; [#88](https://github.com/rysana-os/ftlc/issues/88)) `c126`
  - Note: In the issue the constraint was ignored and the wrong overload was called (wrong-code); in the reader's test the program was rejected.
- `std::is_const` and `std::is_volatile` no longer instantiate the class template they are asked about. (**tested**) `c127`
- A noexcept function given as 'auto' template argument now matches a partial specialization written for plain function pointers. (**tested**, **upstream**; [#307](https://github.com/rysana-os/ftlc/issues/307)) `c128`
  - Note: Kind and effect changed from behaviour / wrong-code: the issue's example is rejected by 0.5.6 and accepted by 0.5.7. In the reader's test another specialization is chosen; Clang agrees with the new release there, GCC with the old one. A specialization that matches the noexcept type is still preferred.

</details>

<details><summary><b>c-library</b> (12)</summary>

- Up to 1021 files can be open for reading through FILE* at the same time, instead of 253; the stream tables hold 1024 descriptors instead of 256, also for wide characters and after fork. (**tested**, **upstream**; [#1058](https://github.com/rysana-os/ftlc/issues/1058)) `b001`
  - Note: Kind changed from looser to fix: the issue shows an ordinary program that failed before.
- On Linux, a thread that creates another thread keeps its own signal mask also when the new thread detaches itself and ends at once. (**tested**, **upstream**; [#525](https://github.com/rysana-os/ftlc/issues/525)) `b002`
  - Note: Effect changed from unknown to wrong-code: the issue's example shows the wrong mask on 0.5.6. The reader's own test, 80000 detached threads, showed no difference. A comment by the maintainer first named 0.5.0, a later one took that back and reopened the issue, and the last one names 0.5.7, where the example changes.
- copysignl, nextafterl, ldexpl, scalbnl, frexpl and modfl called through a function pointer work in 80-bit precision on x86-64; before, they rounded to double. (**tested**, **upstream**; [#1052](https://github.com/rysana-os/ftlc/issues/1052)) `b003`
  - Note: ldexpl is in the reader's test and not in the issue; scalbnl is in the issue's example and was not tested by the reader.
- freopen(NULL, "w", f) and "w+" now empty the file and start at its beginning; before, the call returned the stream unchanged. (**tested**, **upstream**; [#1049](https://github.com/rysana-os/ftlc/issues/1049)) `b004`
- difftime returns the right value for two times that are very far apart; before, the subtraction overflowed. (**tested**, **upstream**; [#991](https://github.com/rysana-os/ftlc/issues/991)) `b005`
- After ungetc on standard input at the end of the input, reading that character back leaves feof(stdin) at 0 until another read meets the end. (**tested**, **upstream**; [#1034](https://github.com/rysana-os/ftlc/issues/1034)) `b006`
  - Note: The issue table shows no change for the issue, because its examples are only compiled there.
- fread with a size or a count of 0 returns 0 at once and leaves the orientation of the stream as it was. (*read*, **upstream**; [#1034](https://github.com/rysana-os/ftlc/issues/1034)) `b008`
  - Note: Kind and effect changed from internal and none-visible to fix and wrong-code: the issue shows the visible difference through fwide. No run of the issue's second program is recorded, because the issue table only compiles its examples.
- A program's own variable named environ that is static or in a namespace no longer shares storage with the C library's environ. (**tested**, **upstream**; [#978](https://github.com/rysana-os/ftlc/issues/978)) `b009`
  - Note: The issue reports it for macOS; the tests and the issue's example show it on x64-linux. In the reader's C++ tests Clang with libc++ agrees with the new release.
- getloadavg on Linux asks the kernel with a system call and no longer reads /proc/loadavg, so it works without /proc or a free file descriptor; the values come in steps of 1/65536 instead of two decimals. (**tested**; [#535](https://github.com/rysana-os/ftlc/issues/535)†) `b010`
  - Note: The issue is about speed, which was not measured; the reader's test shows the call without a free file descriptor.
- On Windows, memory reserved with mmap and committed on first use is tracked correctly after munmap or mprotect(PROT_NONE) of a part of it, and up to 4096 such areas are tracked instead of 64. (*read*; [#694](https://github.com/rysana-os/ftlc/issues/694)†, [#695](https://github.com/rysana-os/ftlc/issues/695)†) `b011`
  - Note: Read in the source; the Windows compiler cannot be run here. When the table is full, mmap falls back to committing the memory at once, in both releases.
- On Windows, a trailing / or /. in a path is recognised correctly when the path contains non-ASCII characters. (*read*; [#496](https://github.com/rysana-os/ftlc/issues/496)†) `b012`
  - Note: Read in the source; the Windows compiler cannot be run here.
- On macOS, kevent with EVFILT_SIGNAL translates signal numbers between FTLC's and the system's numbering, in both directions. (*read*; [#135](https://github.com/rysana-os/ftlc/issues/135)†) `b013`
  - Note: Read in the source; the macOS compiler cannot be run here. It matters for signals whose numbers differ, such as SIGUSR1 and SIGCHLD.

</details>

<details><summary><b>c/front-end</b> (6)</summary>

- Wide, UTF-16 and similar string literals initialise a character array when the braces around the inner aggregate are left out. (**tested**, **upstream**; [#99](https://github.com/rysana-os/ftlc/issues/99)) `c021`
- In `a ?: b` and `a ? b : c`, a bit-field operand is promoted before the common type is formed. (**tested**, **upstream**; [#988](https://github.com/rysana-os/ftlc/issues/988)) `c023`
  - Note: Upstream states the new type as intended, as what the C++ standard asks where GCC differs. For the C++ form of the reader's test GCC gives the result of the old release and Clang that of the new one.
- In inline assembly for syscall, side effects in the operands are carried out once, and memory ("m") input operands are accepted. (**tested**, **upstream**; [#981](https://github.com/rysana-os/ftlc/issues/981), [#977](https://github.com/rysana-os/ftlc/issues/977)) `c029`
- In inline assembly for cpuid, xgetbv and rdtsc, side effects in the operands are carried out once. (**tested**, **upstream**; [#977](https://github.com/rysana-os/ftlc/issues/977)) `c030`
- A cast of a bit-field to its own declared type is kept as a cast, so that the result has that type and is not promoted as a bit-field. (*read*) `c058`
  - Note: Read from the source; the reader's tests show no difference between the two releases.
- A call through a null function pointer now stops the program with a segmentation fault; before, the call could return 0 and the program went on. (**tested**, **upstream**; [#1060](https://github.com/rysana-os/ftlc/issues/1060)) `c090`
  - Note: Two halves of one change: the generated code and the runtime function __ftl_null_call. Calling a null pointer is undefined behaviour; the test program ends the same way with GCC and Clang. The readers gave two areas (c++/overload-and-lookup and c/front-end).

</details>

<details><summary><b>codegen-a64</b> (1)</summary>

- On AArch64, reinterpreting a 32-bit float as an integer uses a 32-bit register move, so that bits beside the float in its register no longer reach the upper half of a 64-bit integer. (*read*; [#919](https://github.com/rysana-os/ftlc/issues/919)†) `b100`
  - Note: Kind and effect changed from unknown to fix and wrong-code: the issue shows a program with a wrong value, for a float returned by a library of another compiler. Read in the source; the AArch64 compiler cannot be run here.

</details>

<details><summary><b>codegen-x64</b> (4)</summary>

- Inline assembly with more "g" or "rm" operands than there are free registers is accepted on x86-64; the remaining operands are passed in memory. (**tested**, **upstream**; [#951](https://github.com/rysana-os/ftlc/issues/951)) `b081`
  - Note: Clang with libc++ agrees with the new release in the C++ test.
- In inline assembly with %h, the operands that need a register with a high byte get one of the four such registers first; when none is left, this is an error, where before the whole register could be used without a message. (**tested**, **upstream**; [#962](https://github.com/rysana-os/ftlc/issues/962)) `b082`
  - Note: Kind and effect changed from behaviour and diagnostic to fix and wrong-code: the issue's example compiled before and gave a wrong value. The change of the order was seen in the difference, in a hunk that the entry cites. The reader's test shows the message only, for a program that all compilers reject.
- The expression naming a bit-field output or in/out operand of an inline assembly statement is evaluated once; before, it was evaluated once for each read and write, so side effects happened twice. (**tested**) `b083`
  - Note: Clang with libc++ agrees with the new release. Issue 977 is about repeated evaluation in the cpuid and syscall forms, which other entries describe.
- Calls through a pointer to code that is not the program's own, such as code in mapped memory or a function found with dlsym, pass float arguments correctly. (**tested**, **upstream**; [#1035](https://github.com/rysana-os/ftlc/issues/1035)) `b084`
  - Note: The issue reports it for a64-macos, and its example cannot be built for x64-linux. A later comment on the issue, for 0.5.6, adds other cases (six parameters, a struct as the result, a pointer that was not cast); the entry covers float arguments only. Clang with libc++ agrees with the new release.

</details>

<details><summary><b>diagnostics</b> (4)</summary>

- The messages about a function that is declared but never defined show a class parameter passed by value as Big, where they showed Big&. (**tested**, **upstream**; [#1112](https://github.com/rysana-os/ftlc/issues/1112)) `b123`
  - Note: Only the message differs; all compilers reject the reader's program.
- The use-after-move warning is no longer given for a try_emplace call that has a braced argument before the moved one. (**tested**, **upstream**; [#1108](https://github.com/rysana-os/ftlc/issues/1108)) `b124`
  - Note: Clang with libc++ agrees with the new release.
- -Winclude reports an unused <ftl/sha256.h>. (**tested**; [#66](https://github.com/rysana-os/ftlc/issues/66)†) `b125`
  - Note: Kind changed from behaviour to fix because of the issue. GCC and Clang do not know the option.
- The undefined-behaviour report for a misaligned address prints the surrounding bytes using the system's real page size instead of a fixed 4096. (*read*; [#783](https://github.com/rysana-os/ftlc/issues/783)†) `b127`
  - Note: Read in the source: with 4096-byte pages, as on x64-linux, the result is the same.

</details>

<details><summary><b>driver-and-options</b> (3)</summary>

- On Windows, .exe is appended to the output name before the check that the output does not overwrite an input file. (*read*; [#496](https://github.com/rysana-os/ftlc/issues/496)†) `b117`
  - Note: Read in the source; the Windows compiler cannot be run here. The effect stays unknown because no class fits a file overwritten by the compiler.
- On Windows, ftlc run and the driver's other modes that build and run programs use file names ending in .exe and test for existence instead of the execute permission, so that a cached program is found again. (*read*; [#794](https://github.com/rysana-os/ftlc/issues/794)†) `b118`
  - Note: Effect changed from unknown to speed because of the issue. Read in the source; the Windows compiler cannot be run here. Speed was not measured.
- With contracts enabled, a source that uses __import also gets the contracts support, so that a file provided by a plugin can use contracts. (*read*; [#976](https://github.com/rysana-os/ftlc/issues/976)†) `b119`
  - Note: Kind and effect changed from unknown to fix and crash because of the issue. The released compilers have no plugins built in, so no test is possible.

</details>

<details><summary><b>headers-and-os-names</b> (3)</summary>

- posix_openpt, grantpt, unlockpt and ptsname are declared by <stdlib.h> and <cstdlib>. (**tested**, **upstream**; [#1076](https://github.com/rysana-os/ftlc/issues/1076)) `b035`
  - Note: Clang with libc++ agrees with the new release in the C++ test.
- TCP_CORK is no longer defined when compiling for macOS. (*read*; [#1008](https://github.com/rysana-os/ftlc/issues/1008)†) `b050`
  - Note: Effect changed from unknown to wrong-code: a program that tests #ifdef TCP_CORK takes the other branch, and the issue reports a delay of 5 seconds in the old one. A program that uses the name without a test is now rejected. Read in the source; the macOS compiler cannot be run here.
- On Linux, the less common socket names (AF_FILE, AF_CAN, MSG_FIN, SIOC... and others) are seen by the preprocessor only after a header that provides them has been included, so a program can define these names itself. (**tested**; [#889](https://github.com/rysana-os/ftlc/issues/889)†) `b051`
  - Note: Used as an expression without a header, AF_FILE is still accepted by both releases, where GCC and Clang reject it. AF_INET lies outside the range and is seen without a header in both releases. That MSG_FIN is in the range was seen in the source.

</details>

<details><summary><b>linker-and-objects</b> (5)</summary>

- In file-scope assembly and assembly files, data in front of the first label of a section is kept; before, it was dropped, and the label moved to its place. (**tested**, **upstream**; [#921](https://github.com/rysana-os/ftlc/issues/921), [#920](https://github.com/rysana-os/ftlc/issues/920)) `b105`
  - Note: Kind and effect changed from unknown to fix and wrong-code: the issues' example shows it. The reader's own test showed no difference.
- A function of which only the address is taken is listed among the undefined names of an object file, so that a link with archives finds it in the first pass. (**tested**; [#152](https://github.com/rysana-os/ftlc/issues/152)) `b106`
  - Note: Effect changed from unknown to speed: according to the issue the program was right before, but the link ran twice. The reader's tests show no difference. In one of them the address of a function that is defined nowhere is taken: both releases link the program, GCC and Clang (also with libc++) reject it.
- In C++, an extern "C" declaration of a C library function written by the program itself, also inside a namespace or used only through its address, refers to the built-in C library function instead of being reported as never defined. (**tested**, **upstream**; [#878](https://github.com/rysana-os/ftlc/issues/878), [#1766](https://github.com/rysana-os/ftlc/issues/1766)) `b107`
  - Note: Clang with libc++ agrees with the new release. The example of [#1766](https://github.com/rysana-os/ftlc/issues/1766), such a declaration in a namespace that also gives the function another assembly name, exits 0 up to 0.5.6; from 0.5.7 on the library's function is called and it exits 1.
- In macOS executables, the sizes of the rebase, bind and export tables in the load command are multiples of 8. (*read*; [#133](https://github.com/rysana-os/ftlc/issues/133)†) `b108`
  - Note: Kind changed from behaviour to fix because of the issue. Read in the source; the macOS compiler cannot be run here.
- In Windows programs, a jump in assembly to an imported host function gets its import thunk too. (*read*; [#496](https://github.com/rysana-os/ftlc/issues/496)†) `b110`
  - Note: Effect changed from unknown to wrong-code: the issue reports a crash of the built program. Read in the source; the Windows compiler cannot be run here.

</details>

<details><summary><b>optimizer</b> (2)</summary>

- When a counting loop that adds to an address kept in an integer is replaced by its closed form, the result is still treated as an address that may point to any object; before, a store through it could be ordered wrongly. (**tested**, **upstream**; [#1086](https://github.com/rysana-os/ftlc/issues/1086)) `b066`
  - Note: Effect changed from unknown to wrong-code: the issue's example shows it, where the reader's three attempts showed no difference. The issue says that whether the program must work depends on the version of the C++ standard.
- An empty inline assembly with a "+r" operand or an input tied to an output hides the value from the optimizer. (**tested**, **upstream**; [#629](https://github.com/rysana-os/ftlc/issues/629)) `b068`
  - Note: The issue reports it for a64-macos, and the tests show it on x64-linux; the code is shared. The effect stays unknown because no class fits: the generated code differs, not the program's output. In the table the issue's command ends in objdump, which fails for both releases there.

</details>

<details><summary><b>plugins</b> (1)</summary>

- A plugin attribute on a function declared = delete is always reported as being on a deleted function, also when another overload of that name exists. (*read*) `b121`
  - Note: The released compilers have no plugins built in, so the test cannot show the change.

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- The preprocessor accepts ## that joins a literal operator name with more characters, as in operator""_k ## m. (**tested**, **upstream**; [#949](https://github.com/rysana-os/ftlc/issues/949)) `c054`

</details>

<details><summary><b>several-files</b> (21)</summary>

- A function declared 'friend inline' in a class and defined after it without 'inline' is now an inline function, so a header with it can be included in several files without 'multiple definition'. (**tested**, **upstream**; [#1106](https://github.com/rysana-os/ftlc/issues/1106)) `c002`
  - Note: Two halves of one change, seen in two slices. The old release reported the error at the link step, also for separately compiled files.
- When several files are compiled together, `struct S` first named inside a namespace no longer refers to a class S of an outer namespace that only another file declares. (**tested**, **upstream**; [#1063](https://github.com/rysana-os/ftlc/issues/1063)) `c007`
  - Note: The old messages differ: 'cannot convert' in the reader's test, 'redefinition of' in the issue, where the class is also defined.
- When several C files are compiled together, struct tags first named in a parameter list or inside another struct, and the tags of nested struct definitions, are kept apart by file and by the position of their definition. (**tested**, **upstream**; [#680](https://github.com/rysana-os/ftlc/issues/680), [#1153](https://github.com/rysana-os/ftlc/issues/1153), [#130](https://github.com/rysana-os/ftlc/issues/130)) `c008`
  - Note: Kind and effect changed from unknown: the examples of the three issues are rejected by 0.5.6 and accepted by 0.5.7. The parameter list was added to the summary from the source (the condition file_tag). The reader's own test, a tag inside a struct, is rejected by both releases and accepted by GCC and Clang.
- When several files are compiled together, a program's own struct with the name of a library struct (such as struct tm or iovec) no longer hides the library's struct from the other files that include its header. (**tested**, **upstream**; [#578](https://github.com/rysana-os/ftlc/issues/578)) `c009`
  - Note: Two halves of one change: one hunk stores the library's type in runtime_tags_, the other puts it back. The reader's test has C files only (old message: variable has incomplete type 'struct tm'), the issue a C and a C++ file.
- When several files define the same class with different member function bodies, for example because of an assert and -DNDEBUG, this is no longer a 'redefinition' error; the class stays one type and the difference is reported by the warning on the one-definition rule. (**tested**, **upstream**; [#918](https://github.com/rysana-os/ftlc/issues/918)) `c015`
  - Note: Kind and effect changed from behaviour / unknown: the issue's example is rejected by 0.5.6 with 'redefinition of' and accepted by 0.5.7. In the reader's test both releases give the warning and build the program. Upstream's bullet on several source files does not name the issue.
- Two files that define the same class or enum except for a trailing comma or an extra semicolon before a closing brace no longer get a 'redefinition' error or the warning on the one-definition rule. (**tested**, **upstream**; [#884](https://github.com/rysana-os/ftlc/issues/884)) `c016`
  - Note: Effect changed from diagnostic: for the enum of the issue 0.5.6 stops with 'redefinition of'; for the class of the reader's test only the warning differs.
- When several files are compiled together, a global variable is kept apart from a static or const variable of the same name in a header that only another file includes; before, both were one variable and the program gave wrong values. (**tested**, **upstream**; [#405](https://github.com/rysana-os/ftlc/issues/405)) `c017`
  - Note: Two halves of one change (global_var_init and declare_checked, both through the new header_static_unseen).
- With several source files, a static function in one file no longer collides with a function of the same name that file-scope asm defines in another file. (**tested**, **upstream**; [#1041](https://github.com/rysana-os/ftlc/issues/1041), [#1955](https://github.com/rysana-os/ftlc/issues/1955)) `c031`
  - Note: The issue uses an assembly file, the reader's test file-scope asm. Upstream's bullet on several source files does not name the issue. The example of [#1955](https://github.com/rysana-os/ftlc/issues/1955), rejected from 0.4.25 to 0.5.6, builds from 0.5.7 on and prints 10 10, as up to 0.4.24; GCC and Clang print 10 4.
- With several source files, virtual functions of a class nested in a class template are compiled only when that class is constructed, and virtual functions that become necessary while others are compiled are picked up in further rounds. (**tested**, **upstream**; [#1074](https://github.com/rysana-os/ftlc/issues/1074)) `c042`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does. In the reader's test tu-poly-unused both releases reject a virtual function of a nested class that is never constructed and is invalid for its template argument; GCC and Clang accept it.
- With several source files, static and const variables and static functions of headers are kept apart more precisely by file, also when a header is read again, when a using-declaration names the variable, and when C and C++ files are mixed. (**tested**, **upstream**; [#214](https://github.com/rysana-os/ftlc/issues/214), [#456](https://github.com/rysana-os/ftlc/issues/456), [#953](https://github.com/rysana-os/ftlc/issues/953), [#1092](https://github.com/rysana-os/ftlc/issues/1092), [#1094](https://github.com/rysana-os/ftlc/issues/1094), [#1179](https://github.com/rysana-os/ftlc/issues/1179) (probable), [#883](https://github.com/rysana-os/ftlc/issues/883) (probable)) `c043`
  - Note: Effect changed from unknown: the examples of [#456](https://github.com/rysana-os/ftlc/issues/456) and [#1094](https://github.com/rysana-os/ftlc/issues/1094) give other results; those of [#214](https://github.com/rysana-os/ftlc/issues/214), [#953](https://github.com/rysana-os/ftlc/issues/953), [#1092](https://github.com/rysana-os/ftlc/issues/1092) and [#1179](https://github.com/rysana-os/ftlc/issues/1179) were rejected and are accepted. The readers' tests show no difference. [#456](https://github.com/rysana-os/ftlc/issues/456) was named as fixed in 0.5.0 by the maintainer and reopened, and is now named as fixed in 0.5.7; its example gives the expected result from 0.5.7 on. The global variable with the name of a header's static variable is the subject of a change of its own.
- When several files are compiled together, an unnamed namespace that a header opens, also through a macro, is now separate in each file; before, files could share its variables and types or could not find its functions. (**tested**, **upstream**; [#406](https://github.com/rysana-os/ftlc/issues/406), [#520](https://github.com/rysana-os/ftlc/issues/520), [#923](https://github.com/rysana-os/ftlc/issues/923), [#288](https://github.com/rysana-os/ftlc/issues/288), [#1198](https://github.com/rysana-os/ftlc/issues/1198), [#1201](https://github.com/rysana-os/ftlc/issues/1201), [#443](https://github.com/rysana-os/ftlc/issues/443) (probable), [#1670](https://github.com/rysana-os/ftlc/issues/1670), [#1672](https://github.com/rysana-os/ftlc/issues/1672) (probable), [#1673](https://github.com/rysana-os/ftlc/issues/1673), [#1674](https://github.com/rysana-os/ftlc/issues/1674), [#1676](https://github.com/rysana-os/ftlc/issues/1676)) `c044`
  - Note: Two halves of one change, seen in two slices: the end of the namespace at the end of a file, and the recognition of a header that opens one through a macro (shown by the reader's test). The single cases rest on the issues' examples; [#923](https://github.com/rysana-os/ftlc/issues/923), [#288](https://github.com/rysana-os/ftlc/issues/288) and [#1201](https://github.com/rysana-os/ftlc/issues/1201) were rejected before. The example of [#1201](https://github.com/rysana-os/ftlc/issues/1201) was as expected up to 0.4.28 and differed from 0.5.0 to 0.5.6. Five examples that gave the expected result up to 0.5.6 are rejected from 0.5.7 on: [#1670](https://github.com/rysana-os/ftlc/issues/1670) ("use of undeclared identifier '(anonymous2)::twice'"), [#1672](https://github.com/rysana-os/ftlc/issues/1672) ("redefinition of 'erase'"), [#1673](https://github.com/rysana-os/ftlc/issues/1673) ("call to 'N::(anonymous3)::s1' is ambiguous"), [#1674](https://github.com/rysana-os/ftlc/issues/1674) ("use of undeclared identifier 'width'") and [#1676](https://github.com/rysana-os/ftlc/issues/1676) ("function used as a value").
- With several source files, a deduction guide from a header is only used in files that include that header. (**tested**, **upstream**; [#1087](https://github.com/rysana-os/ftlc/issues/1087)) `c045`
  - Note: The first example of the issue was as expected up to 0.5.4, differed in 0.5.5 and is as expected again from 0.5.6 on, so it does not change at 0.5.7; the case of the later comment is what this release changes.
- With several source files, name lookup skips functions, function templates and operators that the current file has not declared at that point, and finds a visible one of the same name instead. (**tested**, **upstream**; [#1006](https://github.com/rysana-os/ftlc/issues/1006), [#168](https://github.com/rysana-os/ftlc/issues/168), [#1090](https://github.com/rysana-os/ftlc/issues/1090)) `c046`
  - Note: The reader's test and [#1090](https://github.com/rysana-os/ftlc/issues/1090) show a rejected program, [#1006](https://github.com/rysana-os/ftlc/issues/1006) and [#168](https://github.com/rysana-os/ftlc/issues/168) a program with a wrong result.
- With several source files, an enum or class that shares its name with an enumerator, variable or function no longer gives 'redefinition of' in another file. (**tested**, **upstream**; [#917](https://github.com/rysana-os/ftlc/issues/917), [#1082](https://github.com/rysana-os/ftlc/issues/1082)) `c047`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does. The summary names enumerators from the source (declare_checked calls the function for them too). The example of [#1082](https://github.com/rysana-os/ftlc/issues/1082) was as expected up to 0.5.4 and differed in 0.5.5 and 0.5.6.
- When several files are compiled together, a header that was read for one file is reused for the next only if the macros it depends on, including those that nested headers define, change or remove, are the same there; before, macros and declarations of a header could be missing or have the values of another file. (**tested**, **upstream**; [#386](https://github.com/rysana-os/ftlc/issues/386), [#388](https://github.com/rysana-os/ftlc/issues/388), [#389](https://github.com/rysana-os/ftlc/issues/389), [#253](https://github.com/rysana-os/ftlc/issues/253), [#885](https://github.com/rysana-os/ftlc/issues/885), [#955](https://github.com/rysana-os/ftlc/issues/955), [#957](https://github.com/rysana-os/ftlc/issues/957), [#1083](https://github.com/rysana-os/ftlc/issues/1083)) `c055`
  - Note: Two halves of one change in the preprocessor. Kind (unknown in one entry) and effect changed from unknown: the examples of [#386](https://github.com/rysana-os/ftlc/issues/386), [#388](https://github.com/rysana-os/ftlc/issues/388), [#389](https://github.com/rysana-os/ftlc/issues/389) and [#885](https://github.com/rysana-os/ftlc/issues/885) print or return other values, those of [#253](https://github.com/rysana-os/ftlc/issues/253), [#955](https://github.com/rysana-os/ftlc/issues/955), [#957](https://github.com/rysana-os/ftlc/issues/957) and [#1083](https://github.com/rysana-os/ftlc/issues/1083) were rejected. The readers' tests show no difference. The example of [#1083](https://github.com/rysana-os/ftlc/issues/1083) was as expected up to 0.5.4 and differed in 0.5.5 and 0.5.6. A macro defined again with the same content counts as unchanged; the reader takes this for a matter of speed or correctness.
- When several files are compiled in one command, a const variable in a header that is initialized with a lambda is now separate in each file; before, the state inside such a lambda was shared. (**tested**, **upstream**; [#682](https://github.com/rysana-os/ftlc/issues/682)) `c056`
- When C and C++ files are compiled in one command, function pointer types that name an unnamed struct through a typedef are matched between the files; before, a call through such a pointer could return 0 without calling the function. (**tested**, **upstream**; [#247](https://github.com/rysana-os/ftlc/issues/247), [#497](https://github.com/rysana-os/ftlc/issues/497)) `c088`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- When C files that see a function with different declarations are compiled in one command, function pointers to it keep one identity, so a call through such a pointer reaches the function; before, it could return 0. (**tested**, **upstream**; [#698](https://github.com/rysana-os/ftlc/issues/698)) `c089`
  - Note: Effect changed from unknown. No test of the reader's shows the change; the issue's example does.
- When several files are compiled in one command and share a header, a call in a template from that header also counts functions declared earlier in the current file's own copy of the header as visible. (*read*, **upstream**) `c107`
  - Note: Read from the source; no test was written. The case needs a header that is partly shared and partly read again.
- With several source files, a `static` function template now has a separate function, with its own local static variables, in each file; before, equal instances from a shared header were one function. (**tested**, **upstream**; [#518](https://github.com/rysana-os/ftlc/issues/518)) `c117`
- With several source files, the same function template with external linkage written out in two `.cpp` files now gives one function, with one set of local static variables; before, each file had its own. (**tested**, **upstream**; [#519](https://github.com/rysana-os/ftlc/issues/519)) `c118`

</details>

## Now accepted or no longer warned about (2)

**codegen-a64**

- On AArch64, inline assembly that copies the stack pointer (mov %0, sp) into one output operand is accepted. (*read*; [#1103](https://github.com/rysana-os/ftlc/issues/1103)†) `b102`
  - Note: Read in the source; the AArch64 compiler cannot be run here.

**driver-and-options**

- The options -f[no-]caret-diagnostics and -f[no-]objc-arc are accepted and change nothing. (**tested**, **upstream**; [#606](https://github.com/rysana-os/ftlc/issues/606), [#745](https://github.com/rysana-os/ftlc/issues/745)) `b114`
  - Note: Clang accepts both options, GCC neither. Issue 745 asks for unknown options to be skipped in general; other unknown options are still rejected.

## Speed and memory (74)

<details><summary><b>c++-library</b> (22)</summary>

- std::inplace_merge no longer moves the elements at the front of the first half that are already in place, and moves nothing when the two halves are already in order. (**tested**, **upstream**; [#539](https://github.com/rysana-os/ftlc/issues/539)) `a013`
  - Note: The bullet names no inplace_merge but says that many library functions are faster and cites the issue. GCC's library and libc++ both move elements in the entry's test. No time was measured.
- std::search now looks for the first element of the pattern in a loop of its own. (*read*) `a014`
  - Note: Read from the code; no speed was measured.
- std::boyer_moore_searcher and std::boyer_moore_horspool_searcher now use a skip table for integer elements with the default comparison; before, both used the plain search. (*read*, **upstream**; [#556](https://github.com/rysana-os/ftlc/issues/556)) `a017`
  - Note: The bullet does not name the searchers but says that many library functions are faster and cites the issue. No speed was measured; a searcher with the table is about 1 KB larger.
- std::rotate by one position on contiguous trivially copyable elements now moves the block at once. (*read*) `a024`
  - Note: Read from the code; no speed was measured.
- std::stable_partition now moves the elements that satisfy the predicate directly to their place and keeps one temporary vector instead of two. (**tested**) `a049`
  - Note: The test counts element moves; no time was measured.
- std::search_n on random access iterators now calls the predicate fewer times: it checks each window from its end and skips ahead. (**tested**, **upstream**; [#483](https://github.com/rysana-os/ftlc/issues/483)) `a056`
  - Note: The bullet does not name search_n but says that many library functions are faster and cites the issue. The test counts predicate calls; no time was measured.
- std::from_chars for 8-byte integers in base 10 now reads the first digits eight at a time, as the smaller types already did. (*read*) `a058`
  - Note: Read from the code; no speed was measured.
- The std::filesystem::path queries has_stem, has_filename, has_parent_path, has_relative_path and has_extension, and generic_string for paths without a double slash, no longer build temporary paths or copy character by character. (*read*) `a061`
  - Note: Read from the code; the results are the same as before.
- std::filesystem::copy_file on Linux copies the data with sendfile before falling back to the read and write loop. (*read*) `a062`
  - Note: Read from the code; the test only shows that the copy is still correct.
- std::collate<char>::compare now compares the two texts as blocks of bytes instead of one character at a time. (*read*) `a082`
  - Note: Read from the code; no speed was measured.
- A views::split view made from a range of plain iterators now remembers its first separator, so a second begin() does not search again. (**tested**, **upstream**; [#231](https://github.com/rysana-os/ftlc/issues/231)) `a108`
- std::ranges::max_element and min_element now read each element once when the compared value is arithmetic and the projection is absent or a data member. (**tested**) `a118`
  - Note: The test counts calls of a views::transform function: the new release makes fewer than libstdc++ and libc++, which agree with the old one. No time was measured.
- std::ranges::copy, copy_n, copy_backward, move, move_backward and rotate_copy now use block copies for contiguous trivially copyable elements, and std::ranges::find_end uses the std::find_end implementation for random-access ranges. (*read*, **upstream**; [#526](https://github.com/rysana-os/ftlc/issues/526) (probable)) `a119`
  - Note: Read from the code; no speed was measured. The bullet also cites [#526](https://github.com/rysana-os/ftlc/issues/526), which is about std::find_end; the entry shows a change of ranges::find_end only.
- Comparing std::sub_match objects over contiguous iterators no longer copies the matched text into temporary strings. (*read*) `a121`
  - Note: The test counts allocations and shows none with either release, so the saving is read from the code.
- std::list::merge now links the rest of the other list in one step once the end of this list is reached. (*read*, **upstream**) `a125`
  - Note: Read from the code; no speed was measured.
- Operations of the string class behind std::wstring, std::u16string and similar types (construction from iterators, compare, erase, insert, replace, resize_and_overwrite) do less copying and filling, and resize_and_overwrite leaves the string unchanged when the size is too large. (**tested**, **upstream**; [#1455](https://github.com/rysana-os/ftlc/issues/1455)) `a130`
  - Note: The effect on resize_and_overwrite after a length_error is a second effect, a changed result, shown by the issue's example; the reader wrote no test.
- std::stod, stof and stold for std::wstring now convert only the leading part of the string that can belong to the number, not the whole string. (*read*, **upstream**) `a131`
  - Note: Read from the code; no speed was measured. The bullet names wide strings in general.
- On x64, std::atomic_thread_fence(memory_order_seq_cst) now uses a locked instruction instead of mfence. (*read*) `a133`
  - Note: Shown in the generated assembly; GCC and Clang also use a locked instruction. No speed was measured.
- std::reverse_iterator over vector-like iterators, and end() and erase() of the vector-like containers, now work directly on pointers and make fewer nested calls. (*read*) `a137`
  - Note: Read from the code; no speed was measured.
- std::valarray now needs less memory and work for slices, gslices and shift. (*read*) `a142`
  - Note: Read from the code; no speed was measured.
- std::bitset::to_string now visits only the bits that are set. (*read*, **upstream**; [#234](https://github.com/rysana-os/ftlc/issues/234)) `a144`
  - Note: The bullet does not name bitset but says that many library functions are faster and cites the issue. No speed was measured by the reader.
- Writing a single char to a wide stream no longer builds a temporary string. (*read*) `a158`
  - Note: Read from the code; no difference in output is expected.

</details>

<details><summary><b>c++/classes</b> (1)</summary>

- The generated code for virtual calls reuses the branches it already made for each class when the dispatch function is built again. (*read*) `c071`
  - Note: Read from the source; affects compile time and memory use, not measured.

</details>

<details><summary><b>c++/overload-and-lookup</b> (1)</summary>

- Checks for deleted functions look only at candidates that fit the argument classes when a name has 16 or more deleted overloads, and conversion checks no longer allocate a node for each probe. (*read*) `c106`
  - Note: Read from the source; affects compile time and memory use, not measured.

</details>

<details><summary><b>c-library</b> (14)</summary>

- On macOS, realpath uses the system's realpath$DARWIN_EXTSN variant, the one Apple's headers select by default. (*read*; [#973](https://github.com/rysana-os/ftlc/issues/973)†) `b014`
  - Note: Kind and effect changed from behaviour and unknown to speed: the issue reports the time per call as the difference between the two variants. Read in the source; the macOS compiler cannot be run here. Speed was not measured. The extended variant also accepts a null result buffer.
- On x86-64, strrchr, memchr, memrchr and strcmp work in 32-byte steps on longer inputs with AVX2; strspn, strcspn and strpbrk use vectors for one more set character and a lookup table after 64 characters. (*read*, **upstream**; [#233](https://github.com/rysana-os/ftlc/issues/233), [#1018](https://github.com/rysana-os/ftlc/issues/1018)†, [#442](https://github.com/rysana-os/ftlc/issues/442)†, [#353](https://github.com/rysana-os/ftlc/issues/353)†) `b015`
  - Note: Speed was not measured. The table's times for the example of issue 233 are single runs and no measurement. That AVX2 is decided when the program is compiled is inferred from the code by a reader.
- wcslen, wcsnlen, wcschr, wmemchr, wcscpy, wcsncpy, wcscmp, wcsstr and wmemcmp handle several characters at a time. (*read*, **upstream**; [#469](https://github.com/rysana-os/ftlc/issues/469)†, [#1020](https://github.com/rysana-os/ftlc/issues/1020)†, [#1026](https://github.com/rysana-os/ftlc/issues/1026)†, [#1014](https://github.com/rysana-os/ftlc/issues/1014)†) `b016`
  - Note: Speed was not measured. The 16-byte routines are for x86-64; the other changes are in the shared part of the library.
- On x64 Linux, sched_getcpu asks the kernel's vDSO instead of making a system call. (*read*, **upstream**; [#509](https://github.com/rysana-os/ftlc/issues/509)†) `b017`
  - Note: Speed was not measured.
- fnmatch skips positions that cannot match when a * is followed by an ordinary character. (*read*, **upstream**; [#581](https://github.com/rysana-os/ftlc/issues/581)†) `b018`
  - Note: Speed was not measured.
- strncasecmp, and strcasecmp, which calls it, compare eight bytes at a time. (*read*, **upstream**; [#352](https://github.com/rysana-os/ftlc/issues/352)†) `b019`
  - Note: Speed was not measured. That strcasecmp calls strncasecmp was seen in the source.
- In programs with threads, freed blocks above 1 MiB are kept in a small cache shared by all threads and used again, instead of being unmapped when the freeing thread's own two places are taken. (*read*, **upstream**; [#798](https://github.com/rysana-os/ftlc/issues/798)†) `b020`
  - Note: Speed was not measured. Up to four large blocks can stay mapped in addition, so resident memory can be higher.
- fmod and remquo reduce arguments with distant exponents by multiplying with a precomputed reciprocal instead of repeated 128-bit division. (*read*, **upstream**) `b021`
  - Note: Upstream gives figures: remquo 1.5 to 3 times faster, fmod with a large exponent gap 1.6 times. They were not measured for this record.
- ldexp, frexp, scalbn, ilogb, logb, nextafterf, isnormal, fpclassify and their float forms work on the bits of the number with fewer steps; fpclassify no longer raises FE_INVALID for a quiet NaN in a vectorized loop. (**tested**, **upstream**; [#1032](https://github.com/rysana-os/ftlc/issues/1032)) `b022`
  - Note: Two visible effects: speed, which most of the functions share, and the floating-point exception flag of fpclassify, a fix that the issue's example shows and that the reader did not find by reading. Upstream says 1.5 to 3 times faster for ilogb, logb, ldexp and their float forms; this was not measured here.
- Complex division does fewer scaling steps for ordinary operands and skips the final scaling when nothing was scaled. (*read*, **upstream**; [#564](https://github.com/rysana-os/ftlc/issues/564)† (probable)) `b023`
  - Note: Speed was not measured.
- On processors without fused multiply-add, exp and log avoid most of the software emulation of that operation. (*read*; [#543](https://github.com/rysana-os/ftlc/issues/543)† (probable)) `b024`
  - Note: A guess from reading: the code runs only where the hardware operation is missing, and differences in the last digit are possible.
- cosh uses a short polynomial for arguments below 0.25 in magnitude; the last bit of some results differs from 0.5.6. (**tested**, **upstream**; [#427](https://github.com/rysana-os/ftlc/issues/427)†) `b025`
  - Note: The new release differs from the references: of 24999 arguments, 111 results differ from the rounded long double value, against 11 in 0.5.6 and 8 with glibc (GCC and Clang); Clang with libc++, which uses glibc's cosh here, also gives 8. The largest error is 0.526 instead of 0.500 units in the last place. Speed was not measured.
- Opening a file makes one system call fewer; whether the file can be positioned is asked at the first ftell or fseek. (*read*, **upstream**; [#486](https://github.com/rysana-os/ftlc/issues/486)†) `b026`
  - Note: Speed was not measured.
- POSIX regexec finds matches faster when no positions are asked for, and for expressions without groups. (*read*, **upstream**; [#468](https://github.com/rysana-os/ftlc/issues/468)†) `b027`
  - Note: Speed was not measured.

</details>

<details><summary><b>codegen-a64</b> (6)</summary>

- Optimized AArch64 code places rarely executed blocks after the other blocks of a function. (*read*; [#902](https://github.com/rysana-os/ftlc/issues/902)†, [#721](https://github.com/rysana-os/ftlc/issues/721)† (probable)) `b096`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.
- On AArch64, two loads inside a loop are no longer joined into a load pair when only one of the two addresses is stored to again shortly afterwards. (*read*; [#1096](https://github.com/rysana-os/ftlc/issues/1096)†) `b097`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.
- On AArch64, address and multiplication code placed in front of a loop reuses equal instructions and multiplies by a negative power of two with a shift and a subtraction. (*read*; [#1037](https://github.com/rysana-os/ftlc/issues/1037)†) `b098`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.
- On AArch64, large constant offsets that fit the scaled immediate of all the loads and stores using them stay in those instructions, and a multiplication is no longer folded into an addition in a deeper loop. (*read*; [#801](https://github.com/rysana-os/ftlc/issues/801)†, [#1037](https://github.com/rysana-os/ftlc/issues/1037)†) `b099`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.
- Optimized AArch64 executables place functions so that fewer short loops cross a 4096-byte page boundary, counted with the final address of the code in the file. (*read*; [#801](https://github.com/rysana-os/ftlc/issues/801)†) `b101`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured. On x64 Linux the start of the code may move by a few bytes.
- On AArch64, reading one byte out of a 32-bit word by a shift that depends on the index becomes a single byte load. (*read*; [#950](https://github.com/rysana-os/ftlc/issues/950)†) `b103`
  - Note: Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.

</details>

<details><summary><b>codegen-x64</b> (11)</summary>

- On x86-64, a sequentially consistent thread fence and __sync_synchronize are emitted as a locked or on the stack instead of mfence. (**tested**; [#530](https://github.com/rysana-os/ftlc/issues/530)†) `b077`
  - Note: The tests look at the instruction. Speed was not measured.
- With BMI enabled, x ^ (x - 1) compiles to the blsmsk instruction. (**tested**; [#1029](https://github.com/rysana-os/ftlc/issues/1029)†) `b085`
  - Note: The test looks for the instruction. Speed was not measured.
- With BMI enabled, x - (x & -x), x ^ (x & -x) and the same forms with x - 1 use fewer operations. (*read*; [#1029](https://github.com/rysana-os/ftlc/issues/1029)†) `b086`
  - Note: Speed was not measured.
- After an unsigned addition with a wrap-around check that selects a value, the generated code uses the carry flag of the addition instead of a separate compare. (**tested**; [#1023](https://github.com/rysana-os/ftlc/issues/1023)†) `b087`
  - Note: The test counts compares in the generated code. Speed was not measured.
- A rotate whose count is a negated value uses the opposite rotate instruction and no separate negation. (**tested**; [#1024](https://github.com/rysana-os/ftlc/issues/1024)†) `b088`
  - Note: The test counts negations in the generated code. Speed was not measured.
- rdtsc in inline assembly and in __rdtsc is no longer treated as a call when registers are assigned, so values need not be saved around it. (*read*; [#912](https://github.com/rysana-os/ftlc/issues/912)†) `b089`
  - Note: Speed was not measured.
- The _mm512_stream_si512, _mm512_stream_ps and _mm512_stream_pd intrinsics produce non-temporal store instructions, without a mask register, instead of ordinary stores. (*read*; [#930](https://github.com/rysana-os/ftlc/issues/930)†) `b090`
  - Note: The reader saw the instructions in the generated code. The entry on stores without a mask was joined because the new definitions of the intrinsics carry the mark that it describes. Speed was not measured.
- _mm256_insert_epi8, epi16, epi32 and epi64, _mm256_zextps128_ps256, _mm256_zextpd128_pd256 and _mm256_maskz_fmadd_ps are built from vector instructions instead of going through memory or a separate masking step. (*read*; [#550](https://github.com/rysana-os/ftlc/issues/550)†, [#551](https://github.com/rysana-os/ftlc/issues/551)†) `b091`
  - Note: A test shows the same results with both releases. Speed was not measured.
- On x86-64, large memory copies whose source starts less than 64 bytes after the destination use the vector loop instead of rep movsb. (*read*, **upstream**) `b092`
  - Note: Upstream names memmove among the faster functions. Speed was not measured.
- On x86-64, arithmetic and comparisons on GNU vector types of 128 and 256 bytes use SSE/AVX instructions instead of the general path. (*read*; [#1033](https://github.com/rysana-os/ftlc/issues/1033)†) `b093`
  - Note: Speed was not measured.
- With the build cache, compiled functions are reused more often when only the numbering of lambdas differs; the key also covers the targets of function pointer tables and the stack protector's failure function. (*read*; [#394](https://github.com/rysana-os/ftlc/issues/394)†, [#357](https://github.com/rysana-os/ftlc/issues/357)† (probable)) `b094`
  - Note: Speed was not measured. The added key parts may also prevent a wrong reuse; no program showing that was sought.

</details>

<details><summary><b>optimizer</b> (18)</summary>

- Straight-line code that does the same operation on neighbouring values is turned into vector instructions for more operations: integer minimum and maximum, arithmetic shifts and shifts by differing amounts, 64-bit multiplication by constants below 2^32, negation, bitwise not, byte swap, floating-point absolute value and negation, fused multiply-add, and vectors of different constants. (*read*, **upstream**; [#619](https://github.com/rysana-os/ftlc/issues/619)†, [#620](https://github.com/rysana-os/ftlc/issues/620)†, [#624](https://github.com/rysana-os/ftlc/issues/624)†, [#625](https://github.com/rysana-os/ftlc/issues/625)†, [#627](https://github.com/rysana-os/ftlc/issues/627)†, [#630](https://github.com/rysana-os/ftlc/issues/630)†, [#633](https://github.com/rysana-os/ftlc/issues/633)†, [#660](https://github.com/rysana-os/ftlc/issues/660)†, [#661](https://github.com/rysana-os/ftlc/issues/661)†, [#662](https://github.com/rysana-os/ftlc/issues/662)†, [#664](https://github.com/rysana-os/ftlc/issues/664)†) `b055`
  - Note: Tests exist for minimum and for shifts; the other operations were read. Speed was not measured.
- Loops that convert float to unsigned int are vectorized with AVX2. (*read*, **upstream**; [#593](https://github.com/rysana-os/ftlc/issues/593)†) `b056`
  - Note: The reader's tests show the vector instructions in the generated code; results of such code are the same as before and as with GCC and Clang. Speed was not measured.
- Loops with a conditional &= or -= on an accumulator and conditional accumulators of 64-bit integers are vectorized; subtracting accumulators and 32-bit counts of 64-bit comparisons are handled in more loops. (*read*, **upstream**; [#584](https://github.com/rysana-os/ftlc/issues/584)†, [#597](https://github.com/rysana-os/ftlc/issues/597)†, [#582](https://github.com/rysana-os/ftlc/issues/582)†, [#1021](https://github.com/rysana-os/ftlc/issues/1021)†) `b057`
  - Note: The reader's tests show the vector instructions in the generated code; results of such code are the same as before and as with GCC and Clang. Speed was not measured.
- Loops that multiply all elements of an integer array together are vectorized. (*read*, **upstream**; [#548](https://github.com/rysana-os/ftlc/issues/548)†) `b058`
  - Note: The reader's tests show the vector instructions in the generated code; results of such code are the same as before and as with GCC and Clang. Speed was not measured. GCC at -O2 does not vectorize the reader's loop, Clang does.
- With AVX-512 enabled, vectorized loops use its instructions for 64-bit minimum, maximum, multiplication and absolute value, for 32- and 64-bit leading and trailing zero counts, and, on the Ice Lake level, for population counts; loops of 64-bit zero counts were not vectorized before. (*read*, **upstream**; [#1028](https://github.com/rysana-os/ftlc/issues/1028)†, [#1027](https://github.com/rysana-os/ftlc/issues/1027)†, [#1019](https://github.com/rysana-os/ftlc/issues/1019)†) `b059`
  - Note: Tests show the instructions for the 64-bit minimum and the 64-bit leading zero count; the others were read. Speed was not measured.
- For some integer loops the choice between two vectorization methods changes: the more general lane method is tried before the form of the integer method with 32-bit lanes. (*read*) `b060`
  - Note: Which loops are affected is not visible in the code. Speed was not measured.
- Loops that walk a pointer up to an end pointer (for (; p < e; p++)) over 2-, 4- or 8-byte elements are vectorized. (*read*, **upstream**; [#533](https://github.com/rysana-os/ftlc/issues/533)†) `b061`
  - Note: The reader's tests show the vector instructions in the generated code; results of such code are the same as before and as with GCC and Clang. Speed was not measured.
- Loops whose body has an if/else on a bit test (if (a[i] & 4)) or on an unsigned comparison can be flattened and vectorized in more cases. (*read*, **upstream**; [#603](https://github.com/rysana-os/ftlc/issues/603)†, [#673](https://github.com/rysana-os/ftlc/issues/673)†) `b062`
  - Note: Three loops with a bit test were tried and are vectorized by both releases, so no test shows the difference; the change was read. Speed was not measured.
- Loops counted with an int and ended by != (for (int i = s; i != n; i++)) are treated like loops ended by <, and more index computations are widened to 64 bits, so that such loops can be vectorized. (*read*, **upstream**; [#495](https://github.com/rysana-os/ftlc/issues/495)†, [#1004](https://github.com/rysana-os/ftlc/issues/1004)† (probable)) `b063`
  - Note: The reader's tests show the vector instructions in the generated code; results of such code are the same as before and as with GCC and Clang. Speed was not measured. The change relies on signed overflow being undefined; a loop with s > n is undefined in the source as well.
- A value stored in one loop iteration and loaded in the next is kept in a register also for 8-bit and 16-bit elements and for 32-bit loop counters. (*read*; [#590](https://github.com/rysana-os/ftlc/issues/590)†) `b064`
  - Note: Speed was not measured.
- Comparisons with zero of memcmp over 17 to 64 bytes of known length are expanded in place; when optimizing for size the limit stays at 16. (*read*; [#1005](https://github.com/rysana-os/ftlc/issues/1005)†) `b065`
  - Note: Speed was not measured.
- __attribute__((may_alias)) on a union no longer turns off type-based alias optimization for the whole program; on other types it still does. (*read*, **upstream**; [#797](https://github.com/rysana-os/ftlc/issues/797)) `b067`
  - Note: The reader's test only shows that such a program gives the same result. Speed was not measured.
- On targets without x86 vector instructions, operators of vector_size types are no longer kept from being inlined by a test meant for 512-bit x86 code. (**tested**; [#896](https://github.com/rysana-os/ftlc/issues/896)) `b069`
  - Note: Kind and effect changed from internal and none-visible to speed: the issue shows the calls that were left on arm64. The issue's second point, the choice by a mask, is not part of this entry. Read in the source; the AArch64 compiler cannot be run here. Speed was not measured.
- Calls in a loop to functions declared inline are inlined more readily when they stand under a test that does not change within the loop. (*read*; [#1114](https://github.com/rysana-os/ftlc/issues/1114)†) `b070`
  - Note: Speed was not measured.
- Local variables of 8 or 16 bits that are read both as signed and as unsigned can be kept in registers. (*read*; [#906](https://github.com/rysana-os/ftlc/issues/906)†) `b072`
  - Note: Speed was not measured.
- The optimizer knows tighter upper limits for values chosen by a comparison (x < 10 ? x : 9) and for sign-extended values. (*read*; [#1039](https://github.com/rysana-os/ftlc/issues/1039)†) `b073`
  - Note: Speed was not measured.
- Longer chains of shifts and ors that reverse or move the bytes of a 64-bit value are recognized. (*read*; [#1022](https://github.com/rysana-os/ftlc/issues/1022)†) `b074`
  - Note: Speed was not measured.
- More arithmetic is simplified: minimum and maximum written with ?:, two unsigned comparisons that form a range, and two multiplications by constants in a row. (*read*; [#1017](https://github.com/rysana-os/ftlc/issues/1017)†, [#670](https://github.com/rysana-os/ftlc/issues/670)† (probable)) `b075`
  - Note: Speed was not measured.

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- Groups under `#ifdef __FTLC__` and `#ifndef __FTLC__` are decided while the include files are collected, unless the program undefines __FTLC__, so files included only for other compilers are not read there. (*read*) `c004`
  - Note: Read from the source; not tested. The effect on speed is an inference from the code.

</details>

## Changes whose effect could not be told (4)

**c++/templates**

- A class template specialisation named in a cast or `T(...)` expression is completed before the expression is checked. (*read*) `c027`
  - Note: Read from the source; not tested, and a visible effect was not established.

**preprocessor**

- Files for #embed in the --embed-dir folders are looked up through the compiler's own file table instead of by a direct check on the disk; a visible effect was not established. (*read*) `c001`
  - Note: Read from the source; not tested.
- Include names that contain a backslash are left out of the search shortcut for plain file names. (*read*) `c003`
  - Note: Read from the source; not tested. That this matters for Windows paths is the reader's inference.

**several-files**

- With several source files, the question whether a header has been read at the current point only looks at the tokens of the current source file. (*read*) `c041`
  - Note: Read from the source; no test was written and the effect on a program was not worked out.

## Internal (10)

<details><summary><b>c++-library</b> (3)</summary>

- No visible change is expected: the loops that count equal elements in std::is_permutation add 0 or 1 instead of branching. (*read*) `a016`
- Library code for vectors and strings now works on the plain pointers inside their iterators instead of the iterators' operators. (*read*, **upstream**) `a057`
  - Note: Upstream's bullet says that iterators of strings and vectors no longer pick up the program's own operator templates; code that does not use the iterators' operators fits it. The reader found no visible effect and has no test.
- No visible change is expected: remove_all reads directory entry names at the offset given by struct dirent instead of a fixed offset of 19. (*read*) `a106`

</details>

<details><summary><b>c++/templates</b> (1)</summary>

- Library class templates whose only argument is an empty pack, such as `std::tuple<>`, are instantiated only when they are needed. (*read*) `c123`
  - Note: Read from the source; no test was written.

</details>

<details><summary><b>c-library</b> (1)</summary>

- Internal: on WebAssembly the runtime treats the flag for hardware fused multiply-add as a constant. (*read*) `b028`

</details>

<details><summary><b>optimizer</b> (1)</summary>

- Internal: dead code is removed once more after struct members loaded through a choice of addresses are split up. (*read*) `b076`

</details>

<details><summary><b>other</b> (4)</summary>

- Internal: a redundant condition is removed, and a step that runs only when the library image is made recognises requires clauses. (*read*) `b128`
- Internal: declarations for functions and data defined in other files, a helper function split off, and one variable moved to the state that is saved during tentative parsing. (*read*) `b129`
- Internal: a saved variable is dropped around the noexcept check of member initializers, and the wide function pointer tables are built only at the end of the input. (*read*) `b130`
- Internal: __builtin_fpclassify calls the runtime's fpclassify, and the version number is 0.5.7. (*read*) `b131`

</details>

## Issues linked by their text alone (94)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#60](https://github.com/rysana-os/ftlc/issues/60) (`b046`), [#60](https://github.com/rysana-os/ftlc/issues/60) (`b047`), [#66](https://github.com/rysana-os/ftlc/issues/66) (`b125`), [#81](https://github.com/rysana-os/ftlc/issues/81) (`b046`), [#133](https://github.com/rysana-os/ftlc/issues/133) (`b108`), [#135](https://github.com/rysana-os/ftlc/issues/135) (`b013`), [#345](https://github.com/rysana-os/ftlc/issues/345) (`b109`), [#346](https://github.com/rysana-os/ftlc/issues/346) (`b115`), [#352](https://github.com/rysana-os/ftlc/issues/352) (`b019`), [#353](https://github.com/rysana-os/ftlc/issues/353) (`b015`), [#357](https://github.com/rysana-os/ftlc/issues/357) (`b094`), [#394](https://github.com/rysana-os/ftlc/issues/394) (`b094`), [#427](https://github.com/rysana-os/ftlc/issues/427) (`b025`), [#442](https://github.com/rysana-os/ftlc/issues/442) (`b015`), [#468](https://github.com/rysana-os/ftlc/issues/468) (`b027`), [#469](https://github.com/rysana-os/ftlc/issues/469) (`b016`), [#486](https://github.com/rysana-os/ftlc/issues/486) (`b026`), [#495](https://github.com/rysana-os/ftlc/issues/495) (`b063`), [#496](https://github.com/rysana-os/ftlc/issues/496) (`b012`), [#496](https://github.com/rysana-os/ftlc/issues/496) (`b110`), [#496](https://github.com/rysana-os/ftlc/issues/496) (`b111`), [#496](https://github.com/rysana-os/ftlc/issues/496) (`b117`), [#509](https://github.com/rysana-os/ftlc/issues/509) (`b017`), [#530](https://github.com/rysana-os/ftlc/issues/530) (`b077`), [#533](https://github.com/rysana-os/ftlc/issues/533) (`b061`), [#535](https://github.com/rysana-os/ftlc/issues/535) (`b010`), [#541](https://github.com/rysana-os/ftlc/issues/541) (`b109`), [#543](https://github.com/rysana-os/ftlc/issues/543) (`b024`), [#548](https://github.com/rysana-os/ftlc/issues/548) (`b058`), [#550](https://github.com/rysana-os/ftlc/issues/550) (`b091`), [#551](https://github.com/rysana-os/ftlc/issues/551) (`b091`), [#564](https://github.com/rysana-os/ftlc/issues/564) (`b023`), [#581](https://github.com/rysana-os/ftlc/issues/581) (`b018`), [#582](https://github.com/rysana-os/ftlc/issues/582) (`b057`), [#584](https://github.com/rysana-os/ftlc/issues/584) (`b057`), [#590](https://github.com/rysana-os/ftlc/issues/590) (`b064`), [#593](https://github.com/rysana-os/ftlc/issues/593) (`b056`), [#597](https://github.com/rysana-os/ftlc/issues/597) (`b057`), [#603](https://github.com/rysana-os/ftlc/issues/603) (`b062`), [#619](https://github.com/rysana-os/ftlc/issues/619) (`b055`), [#620](https://github.com/rysana-os/ftlc/issues/620) (`b055`), [#624](https://github.com/rysana-os/ftlc/issues/624) (`b055`), [#625](https://github.com/rysana-os/ftlc/issues/625) (`b055`), [#627](https://github.com/rysana-os/ftlc/issues/627) (`b055`), [#630](https://github.com/rysana-os/ftlc/issues/630) (`b055`), [#633](https://github.com/rysana-os/ftlc/issues/633) (`b055`), [#660](https://github.com/rysana-os/ftlc/issues/660) (`b055`), [#661](https://github.com/rysana-os/ftlc/issues/661) (`b055`), [#662](https://github.com/rysana-os/ftlc/issues/662) (`b055`), [#664](https://github.com/rysana-os/ftlc/issues/664) (`b055`), [#670](https://github.com/rysana-os/ftlc/issues/670) (`b075`), [#673](https://github.com/rysana-os/ftlc/issues/673) (`b062`), [#694](https://github.com/rysana-os/ftlc/issues/694) (`b011`), [#695](https://github.com/rysana-os/ftlc/issues/695) (`b011`), [#696](https://github.com/rysana-os/ftlc/issues/696) (`b112`), [#721](https://github.com/rysana-os/ftlc/issues/721) (`b096`), [#783](https://github.com/rysana-os/ftlc/issues/783) (`b127`), [#794](https://github.com/rysana-os/ftlc/issues/794) (`b118`), [#798](https://github.com/rysana-os/ftlc/issues/798) (`b020`), [#801](https://github.com/rysana-os/ftlc/issues/801) (`b099`), [#801](https://github.com/rysana-os/ftlc/issues/801) (`b101`), [#902](https://github.com/rysana-os/ftlc/issues/902) (`b096`), [#906](https://github.com/rysana-os/ftlc/issues/906) (`b072`), [#910](https://github.com/rysana-os/ftlc/issues/910) (`b046`), [#910](https://github.com/rysana-os/ftlc/issues/910) (`b048`), [#910](https://github.com/rysana-os/ftlc/issues/910) (`b049`), [#912](https://github.com/rysana-os/ftlc/issues/912) (`b089`), [#930](https://github.com/rysana-os/ftlc/issues/930) (`b090`), [#950](https://github.com/rysana-os/ftlc/issues/950) (`b103`), [#965](https://github.com/rysana-os/ftlc/issues/965) (`b120`), [#967](https://github.com/rysana-os/ftlc/issues/967) (`b116`), [#973](https://github.com/rysana-os/ftlc/issues/973) (`b014`), [#976](https://github.com/rysana-os/ftlc/issues/976) (`b119`), [#1008](https://github.com/rysana-os/ftlc/issues/1008) (`b050`), [#1037](https://github.com/rysana-os/ftlc/issues/1037) (`b098`), [#1037](https://github.com/rysana-os/ftlc/issues/1037) (`b099`), [#1039](https://github.com/rysana-os/ftlc/issues/1039) (`b073`), [#1114](https://github.com/rysana-os/ftlc/issues/1114) (`b070`), [#1664](https://github.com/rysana-os/ftlc/issues/1664) (`b031`).

Closed: [#889](https://github.com/rysana-os/ftlc/issues/889) (`b051`), [#919](https://github.com/rysana-os/ftlc/issues/919) (`b100`), [#1004](https://github.com/rysana-os/ftlc/issues/1004) (`b063`), [#1005](https://github.com/rysana-os/ftlc/issues/1005) (`b065`), [#1014](https://github.com/rysana-os/ftlc/issues/1014) (`b016`), [#1017](https://github.com/rysana-os/ftlc/issues/1017) (`b075`), [#1018](https://github.com/rysana-os/ftlc/issues/1018) (`b015`), [#1019](https://github.com/rysana-os/ftlc/issues/1019) (`b059`), [#1020](https://github.com/rysana-os/ftlc/issues/1020) (`b016`), [#1021](https://github.com/rysana-os/ftlc/issues/1021) (`b057`), [#1022](https://github.com/rysana-os/ftlc/issues/1022) (`b074`), [#1023](https://github.com/rysana-os/ftlc/issues/1023) (`b087`), [#1024](https://github.com/rysana-os/ftlc/issues/1024) (`b088`), [#1026](https://github.com/rysana-os/ftlc/issues/1026) (`b016`), [#1027](https://github.com/rysana-os/ftlc/issues/1027) (`b059`), [#1028](https://github.com/rysana-os/ftlc/issues/1028) (`b059`), [#1029](https://github.com/rysana-os/ftlc/issues/1029) (`b085`), [#1029](https://github.com/rysana-os/ftlc/issues/1029) (`b086`), [#1033](https://github.com/rysana-os/ftlc/issues/1033) (`b093`), [#1096](https://github.com/rysana-os/ftlc/issues/1096) (`b097`), [#1101](https://github.com/rysana-os/ftlc/issues/1101) (`b046`), [#1101](https://github.com/rysana-os/ftlc/issues/1101) (`b047`), [#1102](https://github.com/rysana-os/ftlc/issues/1102) (`b046`), [#1103](https://github.com/rysana-os/ftlc/issues/1103) (`b102`), [#1156](https://github.com/rysana-os/ftlc/issues/1156) (`b071`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.7 on (217):** [#54](https://github.com/rysana-os/ftlc/issues/54), [#88](https://github.com/rysana-os/ftlc/issues/88), [#96](https://github.com/rysana-os/ftlc/issues/96), [#99](https://github.com/rysana-os/ftlc/issues/99), [#130](https://github.com/rysana-os/ftlc/issues/130), [#168](https://github.com/rysana-os/ftlc/issues/168), [#214](https://github.com/rysana-os/ftlc/issues/214), [#231](https://github.com/rysana-os/ftlc/issues/231), [#247](https://github.com/rysana-os/ftlc/issues/247), [#253](https://github.com/rysana-os/ftlc/issues/253), [#288](https://github.com/rysana-os/ftlc/issues/288), [#307](https://github.com/rysana-os/ftlc/issues/307), [#315](https://github.com/rysana-os/ftlc/issues/315), [#316](https://github.com/rysana-os/ftlc/issues/316), [#334](https://github.com/rysana-os/ftlc/issues/334), [#367](https://github.com/rysana-os/ftlc/issues/367), [#374](https://github.com/rysana-os/ftlc/issues/374), [#386](https://github.com/rysana-os/ftlc/issues/386), [#388](https://github.com/rysana-os/ftlc/issues/388), [#389](https://github.com/rysana-os/ftlc/issues/389), [#405](https://github.com/rysana-os/ftlc/issues/405), [#406](https://github.com/rysana-os/ftlc/issues/406), [#419](https://github.com/rysana-os/ftlc/issues/419), [#456](https://github.com/rysana-os/ftlc/issues/456), [#464](https://github.com/rysana-os/ftlc/issues/464), [#465](https://github.com/rysana-os/ftlc/issues/465), [#481](https://github.com/rysana-os/ftlc/issues/481), [#489](https://github.com/rysana-os/ftlc/issues/489), [#497](https://github.com/rysana-os/ftlc/issues/497), [#525](https://github.com/rysana-os/ftlc/issues/525), [#578](https://github.com/rysana-os/ftlc/issues/578), [#617](https://github.com/rysana-os/ftlc/issues/617), [#637](https://github.com/rysana-os/ftlc/issues/637), [#643](https://github.com/rysana-os/ftlc/issues/643), [#647](https://github.com/rysana-os/ftlc/issues/647), [#648](https://github.com/rysana-os/ftlc/issues/648), [#655](https://github.com/rysana-os/ftlc/issues/655), [#656](https://github.com/rysana-os/ftlc/issues/656), [#658](https://github.com/rysana-os/ftlc/issues/658), [#677](https://github.com/rysana-os/ftlc/issues/677), [#680](https://github.com/rysana-os/ftlc/issues/680), [#698](https://github.com/rysana-os/ftlc/issues/698), [#710](https://github.com/rysana-os/ftlc/issues/710), [#712](https://github.com/rysana-os/ftlc/issues/712), [#740](https://github.com/rysana-os/ftlc/issues/740), [#742](https://github.com/rysana-os/ftlc/issues/742), [#744](https://github.com/rysana-os/ftlc/issues/744), [#747](https://github.com/rysana-os/ftlc/issues/747), [#751](https://github.com/rysana-os/ftlc/issues/751), [#752](https://github.com/rysana-os/ftlc/issues/752), [#765](https://github.com/rysana-os/ftlc/issues/765), [#766](https://github.com/rysana-os/ftlc/issues/766), [#767](https://github.com/rysana-os/ftlc/issues/767), [#768](https://github.com/rysana-os/ftlc/issues/768), [#778](https://github.com/rysana-os/ftlc/issues/778), [#779](https://github.com/rysana-os/ftlc/issues/779), [#780](https://github.com/rysana-os/ftlc/issues/780), [#791](https://github.com/rysana-os/ftlc/issues/791), [#804](https://github.com/rysana-os/ftlc/issues/804), [#805](https://github.com/rysana-os/ftlc/issues/805), [#807](https://github.com/rysana-os/ftlc/issues/807), [#808](https://github.com/rysana-os/ftlc/issues/808), [#809](https://github.com/rysana-os/ftlc/issues/809), [#810](https://github.com/rysana-os/ftlc/issues/810), [#820](https://github.com/rysana-os/ftlc/issues/820), [#825](https://github.com/rysana-os/ftlc/issues/825), [#826](https://github.com/rysana-os/ftlc/issues/826), [#827](https://github.com/rysana-os/ftlc/issues/827), [#830](https://github.com/rysana-os/ftlc/issues/830), [#833](https://github.com/rysana-os/ftlc/issues/833), [#835](https://github.com/rysana-os/ftlc/issues/835), [#844](https://github.com/rysana-os/ftlc/issues/844), [#845](https://github.com/rysana-os/ftlc/issues/845), [#860](https://github.com/rysana-os/ftlc/issues/860), [#875](https://github.com/rysana-os/ftlc/issues/875), [#878](https://github.com/rysana-os/ftlc/issues/878), [#884](https://github.com/rysana-os/ftlc/issues/884), [#885](https://github.com/rysana-os/ftlc/issues/885), [#888](https://github.com/rysana-os/ftlc/issues/888), [#904](https://github.com/rysana-os/ftlc/issues/904), [#907](https://github.com/rysana-os/ftlc/issues/907), [#908](https://github.com/rysana-os/ftlc/issues/908), [#909](https://github.com/rysana-os/ftlc/issues/909), [#911](https://github.com/rysana-os/ftlc/issues/911), [#913](https://github.com/rysana-os/ftlc/issues/913), [#914](https://github.com/rysana-os/ftlc/issues/914), [#915](https://github.com/rysana-os/ftlc/issues/915), [#916](https://github.com/rysana-os/ftlc/issues/916), [#917](https://github.com/rysana-os/ftlc/issues/917), [#918](https://github.com/rysana-os/ftlc/issues/918), [#920](https://github.com/rysana-os/ftlc/issues/920), [#921](https://github.com/rysana-os/ftlc/issues/921), [#923](https://github.com/rysana-os/ftlc/issues/923), [#924](https://github.com/rysana-os/ftlc/issues/924), [#933](https://github.com/rysana-os/ftlc/issues/933), [#939](https://github.com/rysana-os/ftlc/issues/939), [#940](https://github.com/rysana-os/ftlc/issues/940), [#948](https://github.com/rysana-os/ftlc/issues/948), [#949](https://github.com/rysana-os/ftlc/issues/949), [#951](https://github.com/rysana-os/ftlc/issues/951), [#953](https://github.com/rysana-os/ftlc/issues/953), [#954](https://github.com/rysana-os/ftlc/issues/954), [#955](https://github.com/rysana-os/ftlc/issues/955), [#957](https://github.com/rysana-os/ftlc/issues/957), [#958](https://github.com/rysana-os/ftlc/issues/958), [#962](https://github.com/rysana-os/ftlc/issues/962), [#963](https://github.com/rysana-os/ftlc/issues/963), [#974](https://github.com/rysana-os/ftlc/issues/974), [#975](https://github.com/rysana-os/ftlc/issues/975), [#977](https://github.com/rysana-os/ftlc/issues/977), [#979](https://github.com/rysana-os/ftlc/issues/979), [#981](https://github.com/rysana-os/ftlc/issues/981), [#982](https://github.com/rysana-os/ftlc/issues/982), [#983](https://github.com/rysana-os/ftlc/issues/983), [#985](https://github.com/rysana-os/ftlc/issues/985), [#988](https://github.com/rysana-os/ftlc/issues/988), [#990](https://github.com/rysana-os/ftlc/issues/990), [#991](https://github.com/rysana-os/ftlc/issues/991), [#992](https://github.com/rysana-os/ftlc/issues/992), [#993](https://github.com/rysana-os/ftlc/issues/993), [#994](https://github.com/rysana-os/ftlc/issues/994), [#997](https://github.com/rysana-os/ftlc/issues/997), [#998](https://github.com/rysana-os/ftlc/issues/998), [#1000](https://github.com/rysana-os/ftlc/issues/1000), [#1002](https://github.com/rysana-os/ftlc/issues/1002), [#1003](https://github.com/rysana-os/ftlc/issues/1003), [#1006](https://github.com/rysana-os/ftlc/issues/1006), [#1032](https://github.com/rysana-os/ftlc/issues/1032), [#1036](https://github.com/rysana-os/ftlc/issues/1036), [#1041](https://github.com/rysana-os/ftlc/issues/1041), [#1042](https://github.com/rysana-os/ftlc/issues/1042), [#1043](https://github.com/rysana-os/ftlc/issues/1043), [#1044](https://github.com/rysana-os/ftlc/issues/1044), [#1045](https://github.com/rysana-os/ftlc/issues/1045), [#1046](https://github.com/rysana-os/ftlc/issues/1046), [#1047](https://github.com/rysana-os/ftlc/issues/1047), [#1048](https://github.com/rysana-os/ftlc/issues/1048), [#1049](https://github.com/rysana-os/ftlc/issues/1049), [#1050](https://github.com/rysana-os/ftlc/issues/1050), [#1052](https://github.com/rysana-os/ftlc/issues/1052), [#1053](https://github.com/rysana-os/ftlc/issues/1053), [#1054](https://github.com/rysana-os/ftlc/issues/1054), [#1056](https://github.com/rysana-os/ftlc/issues/1056), [#1058](https://github.com/rysana-os/ftlc/issues/1058), [#1060](https://github.com/rysana-os/ftlc/issues/1060), [#1063](https://github.com/rysana-os/ftlc/issues/1063), [#1064](https://github.com/rysana-os/ftlc/issues/1064), [#1067](https://github.com/rysana-os/ftlc/issues/1067), [#1068](https://github.com/rysana-os/ftlc/issues/1068), [#1069](https://github.com/rysana-os/ftlc/issues/1069), [#1070](https://github.com/rysana-os/ftlc/issues/1070), [#1071](https://github.com/rysana-os/ftlc/issues/1071), [#1072](https://github.com/rysana-os/ftlc/issues/1072), [#1073](https://github.com/rysana-os/ftlc/issues/1073), [#1074](https://github.com/rysana-os/ftlc/issues/1074), [#1075](https://github.com/rysana-os/ftlc/issues/1075), [#1076](https://github.com/rysana-os/ftlc/issues/1076), [#1078](https://github.com/rysana-os/ftlc/issues/1078), [#1079](https://github.com/rysana-os/ftlc/issues/1079), [#1080](https://github.com/rysana-os/ftlc/issues/1080), [#1081](https://github.com/rysana-os/ftlc/issues/1081), [#1082](https://github.com/rysana-os/ftlc/issues/1082), [#1083](https://github.com/rysana-os/ftlc/issues/1083), [#1084](https://github.com/rysana-os/ftlc/issues/1084), [#1085](https://github.com/rysana-os/ftlc/issues/1085), [#1086](https://github.com/rysana-os/ftlc/issues/1086), [#1088](https://github.com/rysana-os/ftlc/issues/1088), [#1090](https://github.com/rysana-os/ftlc/issues/1090), [#1091](https://github.com/rysana-os/ftlc/issues/1091), [#1092](https://github.com/rysana-os/ftlc/issues/1092), [#1093](https://github.com/rysana-os/ftlc/issues/1093), [#1094](https://github.com/rysana-os/ftlc/issues/1094), [#1097](https://github.com/rysana-os/ftlc/issues/1097), [#1104](https://github.com/rysana-os/ftlc/issues/1104), [#1106](https://github.com/rysana-os/ftlc/issues/1106), [#1109](https://github.com/rysana-os/ftlc/issues/1109), [#1113](https://github.com/rysana-os/ftlc/issues/1113), [#1116](https://github.com/rysana-os/ftlc/issues/1116), [#1117](https://github.com/rysana-os/ftlc/issues/1117), [#1118](https://github.com/rysana-os/ftlc/issues/1118), [#1119](https://github.com/rysana-os/ftlc/issues/1119), [#1120](https://github.com/rysana-os/ftlc/issues/1120), [#1121](https://github.com/rysana-os/ftlc/issues/1121), [#1122](https://github.com/rysana-os/ftlc/issues/1122), [#1124](https://github.com/rysana-os/ftlc/issues/1124), [#1125](https://github.com/rysana-os/ftlc/issues/1125), [#1126](https://github.com/rysana-os/ftlc/issues/1126), [#1127](https://github.com/rysana-os/ftlc/issues/1127), [#1128](https://github.com/rysana-os/ftlc/issues/1128), [#1129](https://github.com/rysana-os/ftlc/issues/1129), [#1130](https://github.com/rysana-os/ftlc/issues/1130), [#1131](https://github.com/rysana-os/ftlc/issues/1131), [#1132](https://github.com/rysana-os/ftlc/issues/1132), [#1136](https://github.com/rysana-os/ftlc/issues/1136), [#1137](https://github.com/rysana-os/ftlc/issues/1137), [#1139](https://github.com/rysana-os/ftlc/issues/1139), [#1140](https://github.com/rysana-os/ftlc/issues/1140), [#1141](https://github.com/rysana-os/ftlc/issues/1141), [#1142](https://github.com/rysana-os/ftlc/issues/1142), [#1143](https://github.com/rysana-os/ftlc/issues/1143), [#1145](https://github.com/rysana-os/ftlc/issues/1145), [#1146](https://github.com/rysana-os/ftlc/issues/1146), [#1152](https://github.com/rysana-os/ftlc/issues/1152), [#1153](https://github.com/rysana-os/ftlc/issues/1153), [#1158](https://github.com/rysana-os/ftlc/issues/1158), [#1159](https://github.com/rysana-os/ftlc/issues/1159), [#1160](https://github.com/rysana-os/ftlc/issues/1160), [#1161](https://github.com/rysana-os/ftlc/issues/1161), [#1167](https://github.com/rysana-os/ftlc/issues/1167), [#1179](https://github.com/rysana-os/ftlc/issues/1179), [#1198](https://github.com/rysana-os/ftlc/issues/1198), [#1201](https://github.com/rysana-os/ftlc/issues/1201), [#1363](https://github.com/rysana-os/ftlc/issues/1363), [#1380](https://github.com/rysana-os/ftlc/issues/1380), [#1400](https://github.com/rysana-os/ftlc/issues/1400), [#1455](https://github.com/rysana-os/ftlc/issues/1455), [#1474](https://github.com/rysana-os/ftlc/issues/1474)

**Worked before and differ from 0.5.7 on (9), each read by hand:**

- [#1670](https://github.com/rysana-os/ftlc/issues/1670). Still differs on 0.5.9. The two-file example builds and exits with the expected 4 up to 0.5.6; from 0.5.7 to 0.5.9 it is rejected with the reported "use of undeclared identifier '(anonymous2)::twice'". This matches the report, which names 0.5.7 as the first release with the error. Change: `c044`.
- [#1672](https://github.com/rysana-os/ftlc/issues/1672). Still differs on 0.5.9. The two-file example builds and exits with the expected 1 up to 0.5.6; from 0.5.7 to 0.5.9 it is rejected with the reported "redefinition of 'erase'". This matches the report, which names 0.5.7 as the first release with the error. Change: `c044`.
- [#1673](https://github.com/rysana-os/ftlc/issues/1673). Still differs on 0.5.9. The two-file example builds and exits with the expected 6 up to 0.5.6; from 0.5.7 to 0.5.9 the call is rejected as ambiguous with the reported message. This agrees with the report, which names 0.5.7 as the first release with the error; gcc and clang build it. Change: `c044`.
- [#1674](https://github.com/rysana-os/ftlc/issues/1674). Still differs on 0.5.9. The two-file example builds and exits with 0 up to 0.5.6; from 0.5.7 to 0.5.9 it is rejected with the reported "use of undeclared identifier 'width'". This matches the report, which names 0.5.7 as the first release with the error. Change: `c044`.
- [#1675](https://github.com/rysana-os/ftlc/issues/1675). Still differs on 0.5.9. The two C files build and the program exits with 0 up to 0.5.6 (with a warning about incompatible pointer types in impl.c); from 0.5.7 to 0.5.9 the compile fails with the reported 'conflicting types' message. This agrees with the report, which names 0.5.7 as the first release with the error; gcc and clang build it. Change: `c098`.
- [#1676](https://github.com/rysana-os/ftlc/issues/1676). Still differs on 0.5.9. The two-file example builds and exits with 0 up to 0.5.6; from 0.5.7 to 0.5.9 it is rejected with the reported "function used as a value". This matches the report, which names 0.5.7 as the first release with the error. Change: `c044`.
- [#1765](https://github.com/rysana-os/ftlc/issues/1765). Still differs on 0.5.9. Reported for arm64 macOS, and x64-linux shows the same: the example compiles and exits with 0 up to 0.5.6, and from 0.5.7 to 0.5.9 it fails with the first message the report quotes ("no overload of 'empty' takes 0 arguments"). The report names the same releases, 0.5.6 as good and 0.5.7 as the first that fails. Change: `c121`.
- [#1766](https://github.com/rysana-os/ftlc/issues/1766). Still differs on 0.5.9. The example exits with 0 up to 0.5.6 and with the reported 1 from 0.5.7 to 0.5.9 (reported for arm64 macOS, the same on x64-linux). The self-check reads not-shown only because the tool took 0.5.6, which the report names as the last release that works, for the reported release. Change: `b107`.
- [#1929](https://github.com/rysana-os/ftlc/issues/1929). Still differs on 0.5.9. The two-file example exits with 0 up to 0.5.6 and with the reported 1 from 0.5.7 to 0.5.9. Clang gives 0; gcc stops with an internal compiler error on this example, as the report also says, so the expected result rests on the report and Clang. Change: `c014`.

<details><summary>Issues connected with this release that no change above could be linked to (2)</summary>

- [#922](https://github.com/rysana-os/ftlc/issues/922): Upstream's notes cite it under several source files in one command; its example gives the same result on both releases, and no entry could be connected.
- [#926](https://github.com/rysana-os/ftlc/issues/926): The example was rejected up to 0.5.6 ("static assertion not checked") and is accepted from 0.5.7 on; the maintainer names 0.5.7 and says that std::pow and related functions are now evaluated at compile time. No reader's entry could be connected with it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.7), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.7), [difference to 0.5.6](https://github.com/rysana-os/ftlc/compare/0.5.6...0.5.7).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.7/`](../../readings/0.5.7/) (the readers' entries and tests).
