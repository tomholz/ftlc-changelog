# FTLC 0.5.6

Released 2026-12-30, after 0.5.5. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 89 |
| of these, shown by a test on the released compilers | 70 |
| read from the source only | 19 |
| also stated by upstream (notes or a closing comment) | 20 |
| Issue examples that behave as expected from this release on | 14 |
| Issue examples that worked before and differ from this release on | 1 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

Most of the release is one change seen from several sides: the members of std::string and std::vector became ordinary overloaded member functions and their iterators class types. It is split here by what a user sees. Upstream's bullets 1 to 7 are linked; the general one is linked to nothing. Two examples that began to differ at 0.5.5 are as expected again ([#1040](https://github.com/rysana-os/ftlc/issues/1040) and [#1087](https://github.com/rysana-os/ftlc/issues/1087)); one that was as expected up to 0.5.5 differs from 0.5.6 on ([#1663](https://github.com/rysana-os/ftlc/issues/1663)). GCC and Clang were run with the same library, libstdc++; the notes say where libc++ was also compared. docs/differences.md also has a new line that std::formatter for std::vector<bool>::reference needs <format>; no reader entry corresponds to it, and whether the behaviour is new in this release was not established. Speed changes were not timed.

## Programs that compiled before and are now rejected or warned about (14)

**c++-library**

- Calls of std::string and std::vector members with arguments that fit no declared overload, or with too many arguments, are now rejected, and requires-expressions report them as invalid; examples are s.substr("l"), s.find with a scoped enumerator, s.compare(1), v.empty(1) and v.at with a pointer. (**tested**, **upstream**; [#1030](https://github.com/rysana-os/ftlc/issues/1030), [#1377](https://github.com/rysana-os/ftlc/issues/1377), [#1378](https://github.com/rysana-os/ftlc/issues/1378)) `c03`
  - Note: Upstream describes the members as ordinary overloaded member functions, chosen as in GCC and Clang. A second visible effect: a program that asks with requires or if constexpr can take another branch. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release in almost all tested calls. In one test two columns still differ from both libraries, in both releases: emplace_back(t) is reported valid only where the element can be made from t, and std::vector<int>(t) is reported valid for a scoped enumerator.
- Assignments to and constructions of a std::string that match no declared form are now rejected, for example s = 0, s = E::a with a scoped enumerator, std::string(3, E::a) and std::string(s, 1, 2, 3); std::is_constructible is false for such constructors. (**tested**, **upstream**) `c04`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release. Messages for such calls now name the operator or the constructor.
- std::sort and std::reverse through const string or vector iterators are now rejected with a message ("sorting requires writable elements", "reversing requires writable elements"); 0.5.5 compiled them and the program changed the const elements. (**tested**) `c18`
  - Note: With 0.5.5 the programs compiled and changed the const elements. All references reject them too, with other messages.
- Constructing a std::string from a range of std::byte is now rejected, because std::byte does not convert to char; it was accepted. (**tested**) `c22`
  - Note: The new release differs from GCC and Clang with libstdc++, which accept the test, and agrees with libc++, which rejects it. It follows from the change that converts each element (upstream's sixth bullet speaks of class elements only and is therefore not linked).
- Constructing or extending a std::vector of scalars from a range whose elements do not convert to the element type (int to an enumeration, void* to int*, const int* to int*) is now rejected; it was accepted with a cast. (**tested**) `c23`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- Calling a modifying member of a const std::string inside an instantiated template is now rejected. (**tested**) `c26`
- An explicit call s.operator=(x) on a const std::string is now rejected, and s.operator+=(x) on one is reported as a call of a non-const member. (**tested**) `c27`
  - Note: In 0.5.5 the operator= form compiled and changed the const string; the operator+= form was already rejected, with another message.
- std::vector<bool>::data() is no longer available: a call is an error, and a requires expression or other detection reports it as absent. (**tested**) `c29`
  - Note: A direct call is an error; the test shows the changed result of a requires-expression. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.

**c++/constant-evaluation**

- A static_assert outside templates whose condition is ill-formed is now rejected with the error of the expression; before, it passed with a "static assertion not checked" warning or with no message. (**tested**, **upstream**; [#410](https://github.com/rysana-os/ftlc/issues/410), [#925](https://github.com/rysana-os/ftlc/issues/925), [#1332](https://github.com/rysana-os/ftlc/issues/1332) (probable), [#1663](https://github.com/rysana-os/ftlc/issues/1663)) `c51`
  - Note: Upstream adds that a false condition that was skipped is an error too, and that a condition FTLC cannot evaluate stays a warning (-Wstatic-assert-unchecked). The change also makes other gaps visible: two of the linked issues are about library names whose static_assert was skipped before. Source and reports differ on [#1663](https://github.com/rysana-os/ftlc/issues/1663): the issue says that 0.5.5 had std::ranges::range_common_reference_t, while the name was not found in the source of either tag. Some undeclared names in a condition were already an error in 0.5.5. A check made for this record, on 0.5.4 to 0.5.7 (x64-linux): a program that uses std::ranges::range_common_reference_t as the type of a variable is rejected by all four releases. A false static_assert at namespace scope that names it compiles and runs on 0.5.4 and 0.5.5, and is rejected by 0.5.6 and 0.5.7 with "does not name a type". So the name was missing before 0.5.6 too, and 0.5.5 skipped the static_assert that named it.

**c++/overload-and-lookup**

- Naming a member function of std::string or std::vector without calling it, as in v.size, is now an error; before, the function was called. (**tested**, **upstream**) `c09`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- A compound assignment such as c += 1.0 on a const object of a library class type, for example const std::complex<double>, is now rejected. (**tested**) `c28`
  - Note: In 0.5.5 the test compiled and changed the const object.
- The name npos is now looked up like any other name: an unqualified npos, or X::npos with an undeclared X, is rejected; before, it had the value of std::string::npos. (**tested**) `c46`
  - Note: std::string::npos, npos through an alias and s.npos work alike in both releases.
- Initializing an enumeration variable from an __int128 value without a cast is now an error. (**tested**) `c58`
  - Note: Only __int128 was tested.

**preprocessor**

- An #else, #elif or #endif in an included file that has no #if in that same file is now an error; before, it acted on the #if of the including file. (**tested**) `c65`

## Behaviour that changes (8)

**c++-library**

- The iterators of std::vector and of std::string (every character type and allocator) are now class types instead of plain pointers: code that uses one as a pointer, such as char* p = s.begin(), or passes a pointer where an iterator is needed is now rejected, and a function can be overloaded on T* and on the iterator. (**tested**, **upstream**; [#1385](https://github.com/rysana-os/ftlc/issues/1385), [#1379](https://github.com/rysana-os/ftlc/issues/1379), [#1378](https://github.com/rysana-os/ftlc/issues/1378) (probable), [#1660](https://github.com/rysana-os/ftlc/issues/1660), [#1661](https://github.com/rysana-os/ftlc/issues/1661)†) `c01`
  - Note: Upstream states this as intended and names the replacements s.data() and v.begin() + i; it also says that objects and libraries that exchange iterators have to be rebuilt. Other visible effects: std::is_pointer_v is false for these iterators, programs with overloads on both types compile, and std::string::insert_range returns the iterator type. The readers used the kinds fix, stricter and behaviour for parts of this one change; behaviour was taken because upstream describes it as a change of the type. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release. One difference stays and is documented in docs/differences.md: std::string::iterator and std::vector<char>::iterator are one type, as in libc++. Two issues opened after the release report side effects of the change ([#1660](https://github.com/rysana-os/ftlc/issues/1660) and [#1661](https://github.com/rysana-os/ftlc/issues/1661)).
- The reverse iterators of std::vector, std::string, std::wstring and std::list are now std::reverse_iterator<iterator>, so they can be mixed with std::make_reverse_iterator in one call. (**tested**, **upstream**; [#32](https://github.com/rysana-os/ftlc/issues/32)) `c02`
  - Note: Kind and effect changed from fix / wrong-code: upstream states the new type as intended and removes the line on rbegin() from docs/differences.md, and the issue's examples are rejected by 0.5.5 and compile with 0.5.6. The readers' tests show the changed result of std::is_same. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release. Upstream says 'every container'; the readers tested the four named here, and an entry on strings with another allocator (joined with the iterator change) says the same for those.
- noexcept(...) is now true for std::string starts_with, ends_with, contains and find_first_of with a const char* argument. (**tested**) `c14`
  - Note: The readers chose behaviour and fix; behaviour was taken because the standard does not require noexcept here. For these calls libstdc++ also gives true; libc++ gives true for starts_with, ends_with and find_first_of and false for contains. In a wider test the two libraries disagree on some other expressions too; the new release gives the answer of one or the other for each.
- On x86-64 and wasm, arguments with side effects of std::string and std::vector member calls are now evaluated from right to left also where they were evaluated from left to right before, for example when one of them is a class object. (**tested**; [#1045](https://github.com/rysana-os/ftlc/issues/1045) (probable)) `c15`
  - Note: The order among arguments is unspecified in C++: GCC evaluates from right to left and Clang (with libstdc++ and with libc++) from left to right. Only x64-linux was run.
- std::is_constant_evaluated is now declared constexpr and noexcept. (*read*) `c45`
  - Note: Read from the source difference; the readers' tests show no difference between the two releases.

**diagnostics**

- In error messages the iterators of std::vector and std::string are now named as such, for example 'std::vector<int>::iterator', where a pointer type was shown before. (**tested**) `c17`
  - Note: Follows from the change of the iterator types.

**plugins**

- In the call records given to plugins, a member call that the compiler carries out through a free helper function no longer names that helper as the called function. (*read*) `c75`
  - Note: Not tested: it needs a plugin.

**preprocessor**

- __has_builtin(__builtin_lt_synthesizes_from_spaceship) now gives 0; it gave 1 before. (**tested**) `c64`
  - Note: GCC reports 0, as the new release does, and Clang reports 1.

## New (8)

**c++-library**

- The template arguments of std::basic_format_args can now be deduced from the result of std::make_format_args. (**tested**) `c38`
- std::stringstream, std::istringstream and std::ostringstream now have the member type allocator_type. (**tested**) `c39`
- std::mdspan can now be deduced from a one-dimensional array (with a static extent) and from a pointer alone (rank 0). (**tested**) `c40`
- std::basic_regex now has the member type locale_type. (**tested**) `c41`
- std::wstring_view and std::u16string_view now have the (pointer, position, count) overloads of find_first_of, find_last_of, find_first_not_of and find_last_not_of. (**tested**) `c42`
  - Note: The same template serves the other character types except char; the test covers wchar_t and char16_t.

**c++/templates**

- The type-trait builtin __is_nothrow_convertible(From, To) is now available and __has_builtin reports it. (**tested**) `c63`

**diagnostics**

- For a misspelled or unknown member of a std::string or std::vector, the "did you mean" suggestion now covers all declared members, for example get_allocator, max_size and shrink_to_fit, instead of a fixed list. (**tested**) `c16`
  - Note: The tests count the suggestion in the messages; Clang gives none in these tests.

**plugins**

- The SQL plugin accepts CREATE VIRTUAL TABLE statements and passes over them; its message for an unexpected word after CREATE now lists VIRTUAL TABLE. (*read*) `c73`
  - Note: Not tested: plugins need a separately built compiler.

## Fixes (41)

**c++-library**

- Members of std::string such as find, rfind and compare now accept an object of a class derived from std::string, and arguments that the earlier fixed conversion rules refused, such as {} for resize. (**tested**, **upstream**; [#1031](https://github.com/rysana-os/ftlc/issues/1031), [#1376](https://github.com/rysana-os/ftlc/issues/1376)) `c05`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release. The members are now chosen by overload resolution; the earlier rules by kind of argument (string_arg) are removed.
- std::string::reserve() without an argument is now accepted. (**tested**, **upstream**; [#1297](https://github.com/rysana-os/ftlc/issues/1297)) `c06`
  - Note: GCC and Clang accept the call with a deprecation warning.
- Member functions of std::string and std::vector accept explicit template arguments, as in v.assign<int*>(a, b), v.insert<const int*>(...) and s.append<const char*>(...). (**tested**, **upstream**) `c08`
  - Note: emplace and emplace_back keep their own way.
- std::smatch, std::sregex_iterator and std::sregex_token_iterator now work on std::string::const_iterator and are types distinct from std::cmatch, std::cregex_iterator and std::cregex_token_iterator, so a function can be overloaded on both. (**tested**) `c19`
  - Note: A second visible effect: searching a const char* into a std::smatch is now rejected. In 0.5.5 string::const_iterator was const char*, so both were one type. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- Standard algorithms and other library functions no longer pick up a program's function of the same name (lower_bound, sort, rotate, iter_swap, destroy_at and others) from the namespace of the element type; before, such a call was reported as ambiguous or reached the program's function. (**tested**) `c20`
  - Note: Effect: most tests were rejected before; in some the program's function was called (wrong-code). The tests cover a part of the changed calls, the others were read from the source. The libc++ used has no std::execution::par, so one test could not be compared with it.
- A std::string constructed or assigned from a range of a one-byte class type that converts to char now uses that conversion; the bytes of the objects were copied before. (**tested**, **upstream**) `c21`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- std::vector construction, assign and insert with two arguments of class types that convert to an integer or to the element type, as in std::vector<int> w(a, b), are now taken as count and value; before, they were taken for an iterator pair and rejected. (**tested**) `c24`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- A braced list for std::string may now contain objects of class type that convert implicitly to char, as in std::string s{C{}, 'b'}. (**tested**) `c25`
- When copying, moving or constructing the new element throws while std::vector insert, emplace or emplace_back grows the storage, the new storage is now freed; it was leaked before. (**tested**) `c31`
  - Note: For element types that are not trivially relocatable. The entries do not cover push_back.
- The std::from_range constructors of the set, map and unordered containers now take part in overload resolution only for an input range whose elements convert to the value type, so std::is_constructible is false for other arguments. (**tested**) `c35`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- std::scoped_allocator_adaptor now has the member types size_type, difference_type, pointer, const_pointer, void_pointer and const_void_pointer. (**tested**) `c37`
- std::packaged_task now deduces its signature from function objects whose call operator is `&`-, `const&`- or volatile-qualified, with or without noexcept. (**tested**) `c43`
  - Note: The test covers & and const& noexcept; the volatile forms were read from the source.
- std::is_scoped_enum is now a class template, so it can be used as a base class and as a template template argument. (**tested**) `c44`
  - Note: std::is_scoped_enum<T>::value written directly already worked in 0.5.5.
- &std::string::npos and a reference bound to std::string::npos now name the same object. (**tested**) `c49`

**c++/classes**

- In a class derived from std::vector<bool>, a member function can now call flip() without naming the object. (**tested**) `c30`
- For a class derived from std::string, Derived::npos is now the std::string::npos object, so its address can be taken. (**tested**) `c48`
- A user's class with a data member named __base of type std::string or std::vector is no longer treated as if it were derived from that library class. (**tested**) `c50`
  - Note: The name is reserved for the implementation.
- decltype(a.n) for a static data member n named through an object now gives the member's declared type; before, a const member did not give its declared type. (**tested**) `c56`

**c++/constant-evaluation**

- A program's own function named is_constant_evaluated is now evaluated as written in constant expressions; before, a call to it gave true whatever its body said. (**tested**) `c62`

**c++/overload-and-lookup**

- std::string::insert(position, text) now accepts a position of a class type that converts both to an integer and to std::string_view. (**tested**, **upstream**) `c07`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- A member function declared as deleted in a class derived from std::vector or std::string now hides the member of the library base with the same name, and takes part in the ambiguity check with several bases; before, the call went to the base. (**tested**, **upstream**) `c10`
  - Note: Effect changed from wrong-code: upstream's notes say that calling such a member is an error. Before, the call went to the member of the library base; the reader's test shows the changed lookup.
- In a class derived from std::vector or std::string with a using-declaration for a base member and overloads of its own, the call is now chosen by overload resolution among both, and an own function with the same parameters hides the inherited one. (**tested**, **upstream**) `c11`
  - Note: Before, the inherited member was called unless an own function matched the argument types exactly. GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- A using-declaration for operator[] of a std::string or std::vector base together with an own operator[] now makes both available; before, only the own one was considered. (**tested**, **upstream**) `c12`
  - Note: An index of type int next to an own operator[](double) is now reported as ambiguous, as with GCC and Clang.
- A program's own operator+= with a std::string on the left now takes part in overload resolution for every right operand, including enumerations and integers; before, the string's own += could be taken instead. (**tested**, **upstream**) `c13`
  - Note: GCC and Clang with libstdc++, and Clang with libc++, agree with the new release.
- After 'using namespace std::ranges;', types of that namespace such as dangling and subrange can start a declaration. (**tested**) `c55`
  - Note: An enumeration of the namespace followed by :: (subrange_kind::sized) is reported as undeclared by both releases and accepted by GCC and Clang.
- A braced argument such as f({c}), where c converts to int through a conversion function, now prefers f(int&&) over f(const int&); before, the call was reported as ambiguous. (**tested**) `c70`
- A function that a C++ program defines in the global namespace with the signature of an inline library function, for example float fabs(float), is now a function of its own; before, calls to it could still reach the library function. (**tested**) `c71`
  - Note: Shown with fabs. In a trial with float sqrt(float), ::sqrt reached the library function with both releases, while GCC and Clang called the program's function. With libc++ the test program is rejected because its declaration conflicts with a using-declaration.

**c++/parse**

- S::npos, where S is an alias of std::string, is now read as a value where a declaration or type could also start, for example in bool x(S::npos > 3). (**tested**) `c47`
- A '>' operator inside square brackets or braces within a template argument, as in S<a[2 > 1]> or S<P{3 > 2}.x>, is now read as an operator and accepted. (**tested**) `c52`
- A function type that returns a reference to a function and has an unnamed declarator, such as int (&(int))(int), is now accepted. (**tested**) `c53`
  - Note: The named pointer form int (&(*fp)(int))(int) is rejected by both releases and accepted by GCC and Clang.

**c++/templates**

- Declaring a pointer to a class template specialization, as in Big<int>* p; or std::vector<S<int>*> v;, no longer instantiates the class when only the pointer is needed. (**tested**; [#565](https://github.com/rysana-os/ftlc/issues/565) (probable)) `c54`
- A static member variable template can be named through an object or pointer, as in a.size<char> or p->size<int>. (**tested**) `c57`
- Partial specializations that differ only in the function type of a non-type parameter, such as template<void (*F)(int)> and template<long (*F)(long)>, are now told apart when the argument is a function or a member function. (**tested**) `c66`
- A constrained parameter such as template<OneOf<int, long> T>, where the concept has a parameter pack, now takes part in the ordering of overloads by constraints. (**tested**) `c67`
- Constraints that use the alias templates of std::ranges, such as std::ranges::iterator_t<R>, are now recognised as equal to the same types in the library's own concepts, so the more constrained overload is chosen. (**tested**) `c68`
  - Note: A second reader saw the part that lets longer alias templates be compared; the two tests for it show no difference: one call is ambiguous for both releases and accepted by GCC and Clang, for the other GCC and Clang disagree.
- offsetof with a type that depends on a template parameter is now accepted in a template declaration, for example in the arguments of a partial specialization. (**tested**) `c69`

**c-library**

- wcwidth and wcswidth now return 2 for wide characters (CJK, Hangul, fullwidth forms, emoji) and 0 for combining and zero-width characters in a UTF-8 locale; before, every printable character counted as 1. (**tested**, **upstream**) `c76`
  - Note: Sources differ in detail: upstream says that the widths are those of glibc 2.39; the reader compared the whole Unicode range with the glibc of the test machine (2.44) and found the table close but not identical (for example 122104 characters of width 2 against 126710).
- cbrtl, and so std::cbrt of a long double, now returns the cube root for values near LDBL_MAX; before, it returned -inf. (**tested**, **upstream**; [#853](https://github.com/rysana-os/ftlc/issues/853)) `c77`
  - Note: The last bits of other results can change too: a checksum over 200000 arguments differed between the two releases, and both differed from glibc. The function works on the x87 80-bit format.

**driver-and-options**

- With the compile cache on, a dependency rule written to standard output (-MF -) is printed again when the result comes from the cache. (**tested**, **upstream**) `c72`

**plugins**

- The SQL plugin compares names without regard to case for the letters A to Z only, so quoted names that differ in characters such as '[' and '{' are no longer taken as the same name. (*read*) `c74`
  - Note: Not tested: plugins need a separately built compiler.

**several-files**

- With several source files in one command, constructor templates and deduction guides are no longer hidden from a later file because of where they were first read, so class template argument deduction works there again. (**tested**; [#1040](https://github.com/rysana-os/ftlc/issues/1040), [#1087](https://github.com/rysana-os/ftlc/issues/1087)) `c61`
  - Note: Kind and effect changed from unknown: the reader's tests show no difference, but both linked examples compile up to 0.5.4, are rejected by 0.5.5 and compile again with 0.5.6. Deduction guides were added to the summary from the source, where they carry the same mark as constructors. A later comment on [#1087](https://github.com/rysana-os/ftlc/issues/1087) reports that in 0.5.6 the order of the files can change the deduced type when only one file sees a written guide; this was not run for this record.

## Now accepted or no longer warned about (1)

**c++-library**

- std::vector::insert of a range of input iterators now accepts an element type whose constructor from the range's element is explicit. (**tested**) `c34`
  - Note: The new release differs from GCC and Clang with libstdc++, which reject the test, and agrees with libc++, which accepts it.

## Speed and memory (11)

**c++-library**

- std::vector::emplace into a full vector now constructs the new element directly in the new storage, which saves a temporary and one move. (**tested**, **upstream**) `c32`
  - Note: For element types that are not trivially relocatable. The tests count the moves: one fewer. No time was measured.
- std::vector::insert of a range of input iterators now moves the elements it has collected into the vector when their move operations do not throw; it copied them. (**tested**, **upstream**) `c33`
  - Note: The test counts the copies: 4 before, 0 now. No time was measured.
- The choice between the inner buffer and the heap buffer of a std::string, for its size and data pointer, is now compiled to a compare and a conditional select, where it was a sequence of shifts and masks. (*read*) `c81`
  - Note: No time was measured. At -O2 small test functions had the same code in both releases, so the difference may be limited to lower optimization levels or larger functions.

**c++/constant-evaluation**

- In constant evaluation, small constant objects that hold pointers are now read in place and their pointers resolved when used, where the whole object was copied and all its pointers resolved first. (*read*) `c80`
  - Note: Read from the source difference; no time was measured.

**c++/overload-and-lookup**

- The search for further functions by argument type is now skipped in more cases where nothing can be found. (*read*) `c82`
  - Note: Meant to lower compile time by the reading of the source; no time was measured.

**c++/templates**

- Instances of library class templates that were named before the template's definition are now completed when they are needed instead of at the definition. (*read*) `c86`
  - Note: Read from the source difference; no time was measured.

**codegen-x64**

- Two x86-64 instruction forms are encoded in fewer bytes: sign extension of eax to rax, and a memory operand with an unscaled index register and no base register. (*read*) `c78`
  - Note: The tests find the shorter forms in the generated program; no time was measured.

**optimizer**

- The trailing-zero count of a 32-bit value that is widened to 64 bits first now compiles to a single 32-bit instruction without the widening. (*read*) `c83`
  - Note: Shown in the generated assembly; no time was measured.
- With optimization, a small function is now also inlined at a rarely executed call when a constant argument decides its first branch and little code remains. (*read*) `c84`
  - Note: Read from the source difference; the readers' tests show no difference between the two releases. No time was measured.
- The optimizer now does less repeated work in functions with many comparisons with short string literals, many local variables, many stores or long chains of loads. (*read*) `c85`
  - Note: Meant to lower compile time by the reading of the source; no time was measured.

**preprocessor**

- Macro bodies and arguments with many ## operators are pasted in one pass over the tokens, where each paste moved the rest of the token list before. (*read*) `c79`
  - Note: Read from the source difference; no time was measured.

## Changes whose effect could not be told (3)

**c++-library**

- A program that names std::from_range now gets the library's ranges part together with its container or string header, also when the text contains neither 'ranges::' nor 'std::ranges;'. (*read*) `c36`
  - Note: Read from the source difference; the readers' tests show no difference between the two releases.

**c++/overload-and-lookup**

- A C-style or functional cast to __int128 no longer goes through the path for constructing a class object. (*read*) `c59`
  - Note: Read from the source difference; the readers' tests show no difference between the two releases. A cast to __int128 from a class whose only conversion is to int or to unsigned __int128 is rejected by both releases and accepted by GCC and Clang.

**c++/templates**

- While a template or a late-parsed function body is compiled in the middle of another function, its clean-up code now covers only its own objects, not the live objects of the surrounding function. (*read*) `c60`
  - Note: Read from the source difference; the readers' tests show no difference between the two releases. The order of destructor calls is the same in both releases.

## Internal (3)

<details><summary><b>build-and-release</b> (1)</summary>

- The version number is 0.5.6, and the new source file sema_owning.cpp is part of the build. (*read*) `c89`

</details>

<details><summary><b>c++-library</b> (1)</summary>

- Internal: chrono parsing marks a missing year with -32768 instead of -1, and the wide-string functions of filesystem::path have a deduced return type. (*read*) `c88`

</details>

<details><summary><b>other</b> (1)</summary>

- Internal: the code for std::string and std::vector is brought together under common names and in a new source file, and unused helpers are removed or moved, with no visible effect found. (*read*) `c87`

</details>

## Issues linked by their text alone (1)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#1661](https://github.com/rysana-os/ftlc/issues/1661) (`c01`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.6 on (14):** [#410](https://github.com/rysana-os/ftlc/issues/410), [#565](https://github.com/rysana-os/ftlc/issues/565), [#853](https://github.com/rysana-os/ftlc/issues/853), [#925](https://github.com/rysana-os/ftlc/issues/925), [#1031](https://github.com/rysana-os/ftlc/issues/1031), [#1040](https://github.com/rysana-os/ftlc/issues/1040), [#1087](https://github.com/rysana-os/ftlc/issues/1087), [#1297](https://github.com/rysana-os/ftlc/issues/1297), [#1332](https://github.com/rysana-os/ftlc/issues/1332), [#1376](https://github.com/rysana-os/ftlc/issues/1376), [#1377](https://github.com/rysana-os/ftlc/issues/1377), [#1378](https://github.com/rysana-os/ftlc/issues/1378), [#1379](https://github.com/rysana-os/ftlc/issues/1379), [#1385](https://github.com/rysana-os/ftlc/issues/1385)

**Worked before and differ from 0.5.6 on (1), each read by hand:**

- [#1663](https://github.com/rysana-os/ftlc/issues/1663). Still differs on 0.5.9. The example builds up to 0.5.5 and shows the reported error on 0.5.6 and 0.5.7, as the report says; gcc and clang build it. Change: `c51`.

<details><summary>Issues connected with this release that no change above could be linked to (4)</summary>

- [#896](https://github.com/rysana-os/ftlc/issues/896): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#929](https://github.com/rysana-os/ftlc/issues/929): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#1796](https://github.com/rysana-os/ftlc/issues/1796): Of its five examples only the fifth changes here: it compiled up to 0.5.5 and is rejected from 0.5.6 on with "no matching constructor for call to 'Box<int>(Box<S>)'", while GCC and Clang accept it. No reader's entry could be connected with it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.6), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.6), [difference to 0.5.5](https://github.com/rysana-os/ftlc/compare/0.5.5...0.5.6).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.6/`](../../readings/0.5.6/) (the readers' entries and tests).
