# FTLC 0.5.5

Released 2026-12-29, after 0.5.4. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 338 |
| of these, shown by a test on the released compilers | 283 |
| read from the source only | 55 |
| also stated by upstream (notes or a closing comment) | 222 |
| Issue examples that behave as expected from this release on | 203 |
| Issue examples that worked before and differ from this release on | 9 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

This release was read in fourteen slices; three editors joined the entries, each for a group of areas. Upstream's notes have five specific bullets, all linked; most changes rest on the source difference together with issues for which the maintainer's comments name 0.5.5. Twelve issue examples that worked up to 0.5.4 differ from 0.5.5 on by the table's rule, and each could be connected with a change. Seven of them are as expected again in a later release: [#1040](https://github.com/rysana-os/ftlc/issues/1040) and [#1087](https://github.com/rysana-os/ftlc/issues/1087) from 0.5.6 on, [#1079](https://github.com/rysana-os/ftlc/issues/1079), [#1082](https://github.com/rysana-os/ftlc/issues/1082), [#1083](https://github.com/rysana-os/ftlc/issues/1083), [#1085](https://github.com/rysana-os/ftlc/issues/1085) and [#1474](https://github.com/rysana-os/ftlc/issues/1474) from 0.5.7 on. [#1567](https://github.com/rysana-os/ftlc/issues/1567) and [#1789](https://github.com/rysana-os/ftlc/issues/1789) still differ on 0.5.9. For [#1288](https://github.com/rysana-os/ftlc/issues/1288), [#1326](https://github.com/rysana-os/ftlc/issues/1326) and [#1582](https://github.com/rysana-os/ftlc/issues/1582) the hand check found something else than a new difference: a feature that arrived with 0.5.5 and goes further than GCC and Clang, or a program that was rejected before for another reason. For six issues the example changes at this release but no reader's entry could be connected with them; they are listed at the end. 21 issues are linked by their text alone (marked †). Changes for arm64, macOS, Windows and WebAssembly were read in the source only, because only the x64-linux compilers could be run; speed changes were not timed. docs/build.md now says how to build on an arm64 machine, which documents existing behaviour. One hunk of the source difference could not be explained by its reader.

## Programs that compiled before and are now rejected or warned about (7)

**c++-library**

- Copy initialisation of a std::string from a number, as in std::string s = n; or return n;, is now an error inside templates too. (**tested**, **upstream**; [#887](https://github.com/rysana-os/ftlc/issues/887)) `a060`
  - Note: In 0.5.4 the number became one character of the string.

**c++/classes**

- alignas on a bit-field is now an error; __attribute__((aligned(n))) on a bit-field is still accepted. (**tested**; [#45](https://github.com/rysana-os/ftlc/issues/45)) `c049`
  - Note: In the readers' C++ tests Clang also reports an error and GCC accepts the program; in the C example of [#45](https://github.com/rysana-os/ftlc/issues/45) both report an error.

**c++/constant-evaluation**

- A call of a consteval function or constructor that is no constant expression is now an error also inside a constexpr function that is not a template. (**tested**, **upstream**; [#360](https://github.com/rysana-os/ftlc/issues/360)) `b099`
  - Note: In the issue the program built by 0.5.4 stopped at run time with an exception that was not caught.

**c++/overload-and-lookup**

- Two definitions of the same `extern "C"` function in different namespaces are now an error. (**tested**, **upstream**; [#385](https://github.com/rysana-os/ftlc/issues/385)) `b058`
  - Note: Clang gives an error as well; with GCC the assembler rejects the duplicate symbol. The maintainer describes the same error for 0.5.5. The issue reports that the compiler stopped with signal 7 on arm64 macOS; on x64-linux 0.5.4 compiled the example without a message.
- A `switch` on a class object that converts to two different integer or enumeration types is now an error (ambiguous) instead of using the first conversion function. (**tested**) `b071`
  - Note: GCC and Clang reject the test too.

**c-library**

- On macOS and Windows, close_range with CLOSE_RANGE_UNSHARE now fails with EINVAL. (*read*) `a028`
  - Note: Read only.

**diagnostics**

- A switch on a value that is neither an integer nor an enumeration, such as a double or a pointer, is now an error; the warning -Wswitch-non-integer is gone. (**tested**, **upstream**; [#383](https://github.com/rysana-os/ftlc/issues/383)) `c078`
  - Note: GCC and Clang also reject such a switch, as upstream's bullet says. The option -Wno-switch-non-integer is still accepted without a message.

## Behaviour that changes (12)

**c++-library**

- std::print and std::println are now provided by <print> only and no longer by <format>: a program that includes only <format> and calls println() is rejected, and a program's own print template no longer competes with them under using namespace std. (**tested**, **upstream**) `a075`
  - Note: Upstream states the change as intended. The second visible effect is wrong-code: the reader's program with its own print called the library's function before and calls its own now, as with libstdc++; libc++ calls it ambiguous. The sources differ on one form: std::print("{}\n", s) with only <format> and <string> compiled with both releases in an earlier form of the reader's test, while GCC and Clang reject it.

**c++/classes**

- In aggregate initialization, an empty base class given as {} produces no initialization step. (*read*) `c056`
  - Note: The reader's tests show no difference between the two releases; the entry rests on the source.

**c++/overload-and-lookup**

- The built-in handling of `min` and `max` is no longer applied to library templates of these names that belong to a namespace. (*read*) `b066`
- Unqualified min and max calls with an object of a library class of a nested std namespace are no longer resolved directly to std::min and std::max. (*read*) `b067`
  - Note: The effect is not known. In the test (`min` with two `std::chrono::day` objects and no using-declaration) 0.5.4, 0.5.5 and 0.5.7 accept the program; GCC and Clang reject it.

**c++/templates**

- A partial specialization whose argument is a pack expansion of a compound type, such as Pair<A, B>... with A a pack of the enclosing class, is now checked again after deduction, which changes the chosen specialization in some cases. (**tested**) `b048`
  - Note: GCC and Clang disagree here: for a member specialization with a pack of the enclosing class, 0.5.4 and Clang choose the specialization, 0.5.5 and GCC the primary template. For the pattern `const T...` GCC and Clang print 20 where 0.5.4, 0.5.5 and 0.5.7 print 00 (test e12a of slice 07).

**c-library**

- On macOS, and on arm64 Linux with pages larger than 4 KiB, malloc and realloc now size large blocks in whole system pages, and on macOS freed memory is given back in whole 16 KiB pages. (*read*) `a026`
  - Note: Read only; nothing changes on x64-linux.

**codegen-wasm**

- For WebAssembly with -mexec-model=reactor, a module that has functions exported by name now keeps only those as roots; before, every function defined in the sources was kept. (*read*; [#363](https://github.com/rysana-os/ftlc/issues/363)† (probable)) `c102`
  - Note: Not run: the released compilers do not write WebAssembly.

**diagnostics**

- Clang's ext_vector_type attribute is now an error that names it as unsupported and points to vector_size; before, it was ignored without a message. (**tested**, **upstream**; [#277](https://github.com/rysana-os/ftlc/issues/277)†) `c079`
  - Note: Kind changed from stricter: upstream states the missing support as intended in docs/differences.md. Clang supports the attribute; GCC ignores it with a warning.
- A failed static_assert now prints a message that is computed at compile time (an object with size() and data()). (**tested**, **upstream**; [#361](https://github.com/rysana-os/ftlc/issues/361)) `c080`
  - Note: The verdict for [#361](https://github.com/rysana-os/ftlc/issues/361) in the issue table does not change, because it does not compare the wording of messages; the hand check notes this.
- The error in a function template that is instantiated by taking its address now also shows the place where the address is taken. (**tested**) `c082`
- The error for running out of room for the tokens that templates produce is no longer called internal: it names the reserved number and a limit on address space as a possible cause. (*read*) `c083`
  - Note: Not tested. The earlier text is the message quoted in [#202](https://github.com/rysana-os/ftlc/issues/202), whose example compiles from 0.5.5 on. Related: b005, the larger room.

**linker-and-objects**

- In a -pie program, a variable with a large alignment that the program does not use no longer raises the alignment of the program's segments. (**tested**) `c100`
  - Note: GCC and Clang keep the alignment in one of the readers' tests; in the other GCC keeps it and Clang does not.

## New (46)

**build-and-release**

- The release has FTLC itself as an experimental WebAssembly module, ftlc-wasm64-wasi.wasm and ftlc-wasm32-wasi.wasm, which runs in a WASI engine and compiles to a module of its own target. (*read*, **upstream**) `c118`
  - Note: Kind, effect and area changed from internal / none-visible / other: the change rests on upstream's bullet and docs; the reader saw that the release workflow handles wasm32-wasi and file names ending in .wasm. The modules were not run for this record. The same entry also covers new fields in the syntax tree, whose use is in the change about functions that are declared but never defined.
- plugins/build.sh also works on arm64 Linux and arm64 macOS; it stops with a message on other systems and when a training compile fails. (*read*) `c119`
  - Note: Not run: it builds a compiler.

**c++-library**

- With -fhardened, C++ programs now stop with "FTLC: index out of range (-fhardened)" when an index into a std::vector, std::string, std::string_view, std::array or std::span is out of range, when front or back of an empty string_view or span is used, when an empty std::optional is dereferenced, and when first, last or subspan of a span is given a length or offset out of range. (**tested**, **upstream**; [#453](https://github.com/rysana-os/ftlc/issues/453), [#1567](https://github.com/rysana-os/ftlc/issues/1567)) `a055`
  - Note: The option existed before. GCC with -fhardened also stops in the readers' tests; Clang and so libc++ do not know the option. In the example of [#1567](https://github.com/rysana-os/ftlc/issues/1567) the new release differs from GCC, also in 0.5.7: no index is out of range there. Upstream's docs/differences.md lists operator[], front and back of the five classes and * and -> of optional, but not first, last and subspan of span; in the source, front and back of std::array are unchanged. The example in the table for [#453](https://github.com/rysana-os/ftlc/issues/453) shows the same result on both releases.
- __builtin_clear_padding is now supported. (**tested**, **upstream**; [#326](https://github.com/rysana-os/ftlc/issues/326)) `a061`
- std::variant has the member function visit (C++26). (**tested**, **upstream**; [#328](https://github.com/rysana-os/ftlc/issues/328), [#1582](https://github.com/rysana-os/ftlc/issues/1582)) `a072`
  - Note: The new release differs from the references in the earlier modes: the member is there also with -std=c++17, where GCC and Clang reject it ([#1582](https://github.com/rysana-os/ftlc/issues/1582), open; 0.5.7 is the same).
- std::atomic has the member functions fetch_max and fetch_min for arithmetic types (C++26). (**tested**, **upstream**; [#328](https://github.com/rysana-os/ftlc/issues/328)) `a073`
  - Note: libstdc++ offers them only with -std=c++26, FTLC 0.5.5 in every mode; the libc++ used does not have them.
- With -std=c++26, std::span<const T> can now be constructed from a braced list, so that a span<const int> parameter accepts {1, 2, 3}. (**tested**, **upstream**; [#328](https://github.com/rysana-os/ftlc/issues/328)) `a074`
  - Note: The new release differs from the references: the libstdc++ and the libc++ used both reject the test. This is a C++26 addition that they do not have.
- abi::__cxa_demangle now demangles C++ symbol and type names; before, it returned a null pointer with status -2 for every name. (**tested**, **upstream**; [#284](https://github.com/rysana-os/ftlc/issues/284)) `a076`
  - Note: Some forms still give status -2, among them expressions in template arguments and pack expansions with more than one element.
- std::promise can now be constructed with std::allocator_arg and an allocator, which is used for the shared state. (**tested**, **upstream**; [#649](https://github.com/rysana-os/ftlc/issues/649)) `a115`

**c++/parse**

- Vector types (vector_size) with __int128 or unsigned __int128 elements are supported, with arithmetic, comparisons and unary minus. (**tested**, **upstream**; [#163](https://github.com/rysana-os/ftlc/issues/163)) `a104`
  - Note: Three readers saw parts of one change: the check of the element type, unary minus, and the C++ class behind the attribute. Unary minus was tested in C, the rest in C++.
- With -std=c++26, a deleted function can give a reason, = delete("reason"), which is shown in the error about a use of the function; __cpp_deleted_function is 202403. (**tested**, **upstream**; [#355](https://github.com/rysana-os/ftlc/issues/355)) `c029`
  - Note: In earlier language modes 0.5.5 reports "a deletion reason requires C++26", where GCC and Clang accept the form (GCC with a warning). By the source, a reason with numeric escapes is an error; in a reader's three attempts 0.5.5 accepted it, as GCC does, while Clang rejects it. In a reader's test the error for a deleted friend and for the address of a deleted overload does not show the reason.
- In C++, the type functions __remove_cv(T), __remove_reference(T), __remove_cvref(T) and __remove_pointer(T) are accepted, and __has_builtin returns 1 for them. (**tested**) `c030`
  - Note: The installed Clang does not know __remove_reference and rejects the tests that use it; GCC has all four. A declaration in a function that starts with __remove_cv(const int) was rejected by both releases.
- With -std=c++26, template for over a braced list of integral constants is accepted, with break and continue in the body. (**tested**, **upstream**; [#399](https://github.com/rysana-os/ftlc/issues/399)) `c031`
  - Note: By the source, only braced lists of integral constants are supported.
- __builtin_clear_padding is supported. (**tested**, **upstream**; [#326](https://github.com/rysana-os/ftlc/issues/326)) `c048`
  - Note: The other name in upstream's bullet, __cxa_demangle, is in another part.

**c++/templates**

- The compiler built-in `__is_literal_type(T)` is available. (**tested**, **upstream**; [#654](https://github.com/rysana-os/ftlc/issues/654)) `b004`
  - Note: For a class whose only constructor is user-provided and not constexpr, 0.5.5 gives 1 where GCC and Clang give 0 (tests e11 and e11b of slice 07); later.json shows the same result with 0.5.7.
- With `-std=c++26`, pack indexing is accepted for type packs (`T...[0]`), function parameter packs (`t...[1]`) and as a template argument (`N...[1]`); an index outside the pack is reported with the pack size. (**tested**, **upstream**; [#359](https://github.com/rysana-os/ftlc/issues/359)) `b006`
  - Note: Four readers saw parts of one feature. In [#359](https://github.com/rysana-os/ftlc/issues/359) the example compiled with 0.5.4 and printed 0 for each size; the readers' tests of the other forms were rejected. In earlier language modes 0.5.5 gives an error that names the option, where GCC and Clang accept the form with a warning (test e03c of slice 02; the same with 0.5.7); docs/differences.md lists pack indexing under `-std=c++26` as experimental.
- With `-std=c++26`, a structured binding can introduce a pack (`auto [x, ...r, z] = t;`). (**tested**, **upstream**; [#327](https://github.com/rysana-os/ftlc/issues/327), [#1326](https://github.com/rysana-os/ftlc/issues/1326)) `b007`
  - Note: 0.5.5 also accepts such a pack outside a template, where GCC and Clang reject it: the example of [#1326](https://github.com/rysana-os/ftlc/issues/1326) was rejected up to 0.5.4, because the form was not known at all, is accepted from 0.5.5 on, and is still accepted by 0.5.7. The hand check of the issue table says that this marks the release in which the feature arrived, not a change of a check that had worked before.

**c-library**

- dup3 is now available. (**tested**, **upstream**; [#51](https://github.com/rysana-os/ftlc/issues/51)) `a019`
  - Note: As dup2 does in FTLC, dup3 to descriptor 1 or 2 first writes out what printf has buffered, which glibc does not do.
- copy_file_range, preadv2, pwritev2, waitid, setns, unshare, settimeofday, sendfile64 and the getxattr, setxattr, listxattr and removexattr families are now available on Linux. (**tested**, **upstream**; [#51](https://github.com/rysana-os/ftlc/issues/51), [#102](https://github.com/rysana-os/ftlc/issues/102), [#244](https://github.com/rysana-os/ftlc/issues/244)) `a020`
  - Note: Sources differ in the release for some names: the maintainer's comments in [#51](https://github.com/rysana-os/ftlc/issues/51) and [#244](https://github.com/rysana-os/ftlc/issues/244) list renameat, renameat2, sendfile, mknod and mknodat for 0.5.5, but the source of 0.5.4 has these functions already.
- pthread_cancel now works on Linux: the request is acted on in pthread_testcancel and in the waits on a condition variable, cleanup handlers run, and pthread_join gives PTHREAD_CANCELED; before, it returned ENOSYS. (**tested**, **upstream**; [#690](https://github.com/rysana-os/ftlc/issues/690)) `a024`
  - Note: Upstream's docs/differences.md states the limit: cancellation is deferred only, and read, sleep and other blocking calls do not act on it. [#690](https://github.com/rysana-os/ftlc/issues/690) stays open for these calls. On other targets than Linux pthread_cancel still returns 38, according to the source.
- getservbyport, getservbyname_r and getservbyport_r are now available. (**tested**, **upstream**; [#938](https://github.com/rysana-os/ftlc/issues/938), [#279](https://github.com/rysana-os/ftlc/issues/279), [#774](https://github.com/rysana-os/ftlc/issues/774)) `a034`
  - Note: The new release differs from glibc: getservbyport finds only the ports of the eight built-in services, so port 123 (ntp) gives a null result, also in 0.5.7. The maintainer's comment in [#774](https://github.com/rysana-os/ftlc/issues/774) says that getservbyport reads the services database; in the source it looks up the eight names there and compares their ports.
- gethostbyaddr and hstrerror are now available from <netdb.h>. (**tested**, **upstream**; [#891](https://github.com/rysana-os/ftlc/issues/891)) `a039`
- The character, string and wide-character functions with a locale argument are now available: isalnum_l to isxdigit_l, tolower_l, toupper_l, strcoll_l, strxfrm_l, strcasecmp_l, strncasecmp_l, strerror_l, iswalnum_l to iswxdigit_l, towlower_l, towupper_l, wctype_l, iswctype_l, wctrans_l and towctrans_l. (**tested**, **upstream**; [#221](https://github.com/rysana-os/ftlc/issues/221)) `a040`
  - Note: The functions ignore the locale argument and call the function without _l.
- mkstemps and mkostemps, which create a temporary file whose name has a fixed suffix, are now available. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `a045`
- getsubopt is now available. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `a046`
- lchmod is now available. (**tested**, **upstream**; [#244](https://github.com/rysana-os/ftlc/issues/244)) `a047`
  - Note: The reader's test only calls it with a missing file.

**codegen-x64**

- Assembly text accepts more AVX-512 (EVEX) instructions, among them vector broadcast, insert and extract, vpermd/q/ps/pd, vshuf[if]32x4/64x2, vpshufd/hw/lw, valignd/q, vpslldq/vpsrldq and the vaes* round instructions. (**tested**, **upstream**; [#204](https://github.com/rysana-os/ftlc/issues/204), [#281](https://github.com/rysana-os/ftlc/issues/281)) `c089`
  - Note: The reader's tests assemble a sample of the instructions without executing them. The maintainer's comment on [#281](https://github.com/rysana-os/ftlc/issues/281) names two intrinsics that are still missing in 0.5.5.
- Assembly text accepts the {vex} and {vex3} prefixes, which ask for the VEX form of an instruction. (**tested**; [#281](https://github.com/rysana-os/ftlc/issues/281)) `c090`
  - Note: {vex3} was not tested.

**driver-and-options**

- For WebAssembly, -s leaves the section with the function names out of the module; before, the option was accepted without effect. (*read*, **upstream**; [#364](https://github.com/rysana-os/ftlc/issues/364)) `c101`
  - Note: Not run: the released compilers do not write WebAssembly. On other targets the option still changes nothing.

**headers-and-os-names**

- More Linux kernel headers now provide their structures, constants and macros: <linux/input.h>, <linux/hidraw.h>, <linux/capability.h>, <linux/netlink.h>, <linux/rtnetlink.h> and the related netlink headers, <linux/fiemap.h>, <linux/aio_abi.h>, <linux/mempolicy.h>, <linux/taskstats.h>, <linux/magic.h>, <linux/types.h>, and the constants of <sys/xattr.h>; __has_include finds the headers the library provides. (**tested**, **upstream**; [#101](https://github.com/rysana-os/ftlc/issues/101), [#173](https://github.com/rysana-os/ftlc/issues/173), [#279](https://github.com/rysana-os/ftlc/issues/279), [#283](https://github.com/rysana-os/ftlc/issues/283)†) `a001`
  - Note: Eight entries that describe the structures, the constants and the list of headers of one change. The contents of <linux/openat2.h>, <linux/version.h> and <linux/landlock.h>, which are on the list, were not checked one by one. The answer of __has_include is stated by upstream; the readers' tests include the headers and use their names. For <linux/hidraw.h> alone the new release accepts HIDIOCGRDESCSIZE, while GCC and Clang with the system's header also need <linux/ioctl.h> or <sys/ioctl.h>; 0.5.7 is as 0.5.5 here. [#279](https://github.com/rysana-os/ftlc/issues/279) stays open for other names; for the rest of [#283](https://github.com/rysana-os/ftlc/issues/283) the maintainer names 0.5.7.
- <net/if.h> now provides the interface flags IFF_* and the structures ifreq, ifconf and ifmap, and <sys/ioctl.h> the interface requests SIOCGIF* and SIOCSIF*. (**tested**, **upstream**; [#245](https://github.com/rysana-os/ftlc/issues/245), [#150](https://github.com/rysana-os/ftlc/issues/150), [#173](https://github.com/rysana-os/ftlc/issues/173), [#279](https://github.com/rysana-os/ftlc/issues/279), [#940](https://github.com/rysana-os/ftlc/issues/940)†) `a004`
  - Note: [#150](https://github.com/rysana-os/ftlc/issues/150) is about a64-macos: in the source the table with the IFF_* names is not limited to Linux, but this was not run there. Its other point, getifaddrs, is unchanged: the function still returns -1 with ENOSYS. The example of [#940](https://github.com/rysana-os/ftlc/issues/940) changes only at 0.5.7, because it also uses IN6_IS_ADDR_MC_LINKLOCAL.
- struct ifaddrs now has the members ifa_broadaddr and ifa_dstaddr. (**tested**, **upstream**; [#245](https://github.com/rysana-os/ftlc/issues/245)) `a005`
  - Note: getifaddrs itself still returns -1 with errno 38 (ENOSYS) in this release.
- The TCP states TCP_ESTABLISHED to TCP_CLOSING and the waitid selectors P_ALL, P_PID, P_PGID and P_PIDFD are now available. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `a006`
  - Note: The names are constants and not macros, so #ifdef does not find them.
- <sys/mount.h> now provides the MS_* mount flags, MNT_FORCE, MNT_DETACH, MNT_EXPIRE and UMOUNT_NOFOLLOW. (**tested**, **upstream**) `a007`
  - Note: According to the maintainer's comment in [#872](https://github.com/rysana-os/ftlc/issues/872), the function mount is still not declared in 0.5.5.
- <sys/socket.h> now provides the remaining Linux address and protocol families (AF_VSOCK, AF_CAN, PF_*), socket levels (SOL_*), socket options such as SO_PASSCRED and SO_TIMESTAMPING, SCM_* and MSG_* values, SOCK_RDM, SOCK_DCCP and SOCK_PACKET. (**tested**, **upstream**; [#889](https://github.com/rysana-os/ftlc/issues/889), [#678](https://github.com/rysana-os/ftlc/issues/678), [#279](https://github.com/rysana-os/ftlc/issues/279)) `a008`
  - Note: According to a comment in [#889](https://github.com/rysana-os/ftlc/issues/889), the constants also exist in 0.5.5 for a program that includes no socket header, so that the program's own #ifndef fallback is skipped; in the source of 0.5.5 this table, unlike that of the kernel headers' names, has no condition on the header. The issue stayed open for that; its reporter has closed it since.
- The clone flags CLONE_*, further FUTEX_* operations, TIMER_ABSTIME, POSIX_SPAWN_USEVFORK and the statvfs flags ST_NODEV, ST_NOEXEC, ST_SYNCHRONOUS, ST_NOATIME, ST_NODIRATIME and ST_RELATIME are now available. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279), [#872](https://github.com/rysana-os/ftlc/issues/872)†) `a009`
  - Note: FUTEX_REQUEUE_PRIVATE is still missing according to the maintainer's comment in [#279](https://github.com/rysana-os/ftlc/issues/279). [#872](https://github.com/rysana-os/ftlc/issues/872) stayed open, because mount was not declared; the maintainer names 0.5.7 for it.
- The system call numbers SYS_* and __NR_* for renameat2, dup3, copy_file_range, preadv2, pwritev2, setxattr, getxattr, capget, capset, setuid, setgid, setgroups, get_mempolicy, set_mempolicy, mbind and the io_* calls are now defined. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279), [#875](https://github.com/rysana-os/ftlc/issues/875)†) `a010`
  - Note: The numbers for arm64 were read, not run. [#875](https://github.com/rysana-os/ftlc/issues/875) is about the whole list of numbers; its example changes only at 0.5.7.
- PTHREAD_CANCELED is now available, also as a macro that #ifdef finds. (**tested**, **upstream**; [#690](https://github.com/rysana-os/ftlc/issues/690)) `a011`
- The large-file names are now available: stat64, lstat64, fstat64, fstatat64, statfs64, fstatfs64, open64, openat64, lseek64, pread64, pwrite64, truncate64, ftruncate64, mmap64, readdir64, and the structures stat64, statfs64 and dirent64. (**tested**, **upstream**; [#51](https://github.com/rysana-os/ftlc/issues/51), [#1758](https://github.com/rysana-os/ftlc/issues/1758)) `a012`
- The functions lutimes, futimes and futimesat are now available. (**tested**, **upstream**; [#244](https://github.com/rysana-os/ftlc/issues/244)) `a013`
  - Note: On macOS futimes existed before; it moved from the macOS file to the common part of the library.
- struct in6_addr now has the members s6_addr16 and s6_addr32. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279)) `a014`
  - Note: The member __in6_u is still missing according to the maintainer's comment in [#279](https://github.com/rysana-os/ftlc/issues/279).
- IN6_IS_ADDR_V4COMPAT is now available. (**tested**, **upstream**; [#279](https://github.com/rysana-os/ftlc/issues/279), [#940](https://github.com/rysana-os/ftlc/issues/940)†) `a015`
  - Note: The subject of [#940](https://github.com/rysana-os/ftlc/issues/940), IN6_IS_ADDR_MC_LINKLOCAL, is not in this release.
- <link.h> now declares struct link_map on Linux. (**tested**, **upstream**; [#652](https://github.com/rysana-os/ftlc/issues/652)) `a016`
- The intrinsics _mm_movm_epi16, _mm_movm_epi32, _mm_movm_epi64 and their _mm256 forms are now available. (**tested**; [#280](https://github.com/rysana-os/ftlc/issues/280)†) `a018`
  - Note: The issue also lists eight mask and maskz load and store intrinsics, which this entry does not cover, and stayed open for names added in a comment, for which the maintainer names 0.5.7.

**linker-and-objects**

- Archives in BSD format, where a member's name is stored as [#1](https://github.com/rysana-os/ftlc/issues/1)/<length> in front of its data, can be linked, and their __.SYMDEF symbol table is skipped. (**tested**; [#345](https://github.com/rysana-os/ftlc/issues/345)†) `c098`
  - Note: The issue is about macOS; the example works with every release on x64-linux, where ar writes another format. The maintainer's comment says that an archive from the system ar on macOS could not be tried.

**preprocessor**

- The new predefined macros __FTLC_MAJOR__, __FTLC_MINOR__ and __FTLC_PATCHLEVEL__ give the compiler's version, and __VERSION__ is now "ftlc 0.5.5" instead of "ftlc". (**tested**, **upstream**; [#697](https://github.com/rysana-os/ftlc/issues/697)) `c025`

## Fixes (244)

<details><summary><b>c++-library</b> (45)</summary>

- std::function and std::move_only_function can be named with an argument that is not a plain function type, such as int or int() const; the type is now an incomplete one instead of an immediate error or a complete class. (**tested**, **upstream**; [#412](https://github.com/rysana-os/ftlc/issues/412)) `a056`
  - Note: One difference from the references remains, also in 0.5.7: a program's partial specialization for std::function<T> is not chosen for std::function<int>, while it is with libstdc++ and libc++.
- decltype(&std::function<R(A...)>::operator()) is now accepted and gives the member pointer type. (**tested**, **upstream**; [#459](https://github.com/rysana-os/ftlc/issues/459)) `a057`
  - Note: The address in evaluated code still gives the earlier message.
- s += {first, last} and s += {pointer, count} on a std::string now append the string built from the list instead of each item. (**tested**, **upstream**; [#634](https://github.com/rysana-os/ftlc/issues/634)) `a058`
- std::make_exception_ptr accepts a string literal or a function name. (**tested**, **upstream**; [#644](https://github.com/rysana-os/ftlc/issues/644)) `a059`
- std::vector and std::string can be subscripted with an object whose class converts to an integer only through a conversion function template or a conversion to a floating type. (**tested**, **upstream**; [#342](https://github.com/rysana-os/ftlc/issues/342)) `a062`
- A program that declares but does not define some of the replaceable operator new and delete functions now gets them from its own related definitions or from the library; before, they were reported as declared but never defined. (**tested**, **upstream**; [#198](https://github.com/rysana-os/ftlc/issues/198)) `a063`
- sqrt of a long double now has the type long double on targets where long double has the size of double. (*read*) `a064`
  - Note: Read only: concerns macOS and Windows.
- std::iter_rvalue_reference_t, and with it std::reverse_iterator, now works for an iterator whose operator* is not const. (**tested**, **upstream**; [#293](https://github.com/rysana-os/ftlc/issues/293)) `a065`
  - Note: A direct call of std::ranges::iter_move on such an iterator is still rejected in 0.5.5, unlike with libstdc++ and libc++; 0.5.7 accepts it.
- <= and >= between tuples of different element types now give false when a compared element is a NaN. (**tested**, **upstream**; [#849](https://github.com/rysana-os/ftlc/issues/849)) `a067`
- Comparisons with std::optional, including optional<T&>, now convert the result of the element comparison to bool and no longer use a program's own operator&& or operator||. (**tested**, **upstream**; [#838](https://github.com/rysana-os/ftlc/issues/838)) `a068`
- operator== of std::expected now converts the result of the element comparison to bool; before, a program's own operator&& or operator|| could be used, and a type that converts to bool only explicitly was rejected. (**tested**, **upstream**; [#837](https://github.com/rysana-os/ftlc/issues/837)) `a069`
  - Note: Kind changed from looser to fix and effect from compile-accepts to wrong-code after the issue's example. The new release, also 0.5.7, accepts a result type that converts to bool only explicitly; libstdc++ and libc++ both reject that test.
- std::expected<T, E>::transform_error now keeps a const value type in its result. (**tested**, **upstream**; [#836](https://github.com/rysana-os/ftlc/issues/836)) `a070`
- std::to_underlying now takes part in overload resolution only for enumeration types, so that a requires-expression can test for it. (**tested**, **upstream**; [#646](https://github.com/rysana-os/ftlc/issues/646)) `a071`
- std::format with %Z now gives TAI for a tai_clock time and GPS for a gps_clock time, where it gave UTC before. (**tested**, **upstream**; [#746](https://github.com/rysana-os/ftlc/issues/746)) `a077`
- Formatting the name of an out-of-range weekday or month (%a, %A, %b, %B) now throws std::format_error; before, it wrote "?". (**tested**, **upstream**; [#730](https://github.com/rysana-os/ftlc/issues/730)) `a078`
- The range format type m now writes a range of two-element tuples in map form, as it already did for pairs. (**tested**, **upstream**; [#769](https://github.com/rysana-os/ftlc/issues/769)) `a079`
- Brackets set with std::range_formatter::set_brackets after parse are now used also when the format string contains the n option. (**tested**, **upstream**; [#770](https://github.com/rysana-os/ftlc/issues/770)) `a080`
  - Note: The descriptions differ: the maintainer's comment says that the n option still applies after a later set_brackets; in the reader's test and in the issue's example the later brackets are printed, as with libstdc++.
- std::format with {:?} now escapes unassigned code points and noncharacters, and a combining mark at the start of the string or after an escaped character, by full Unicode tables; before, a short list of ranges was used. (**tested**, **upstream**; [#771](https://github.com/rysana-os/ftlc/issues/771), [#824](https://github.com/rysana-os/ftlc/issues/824)) `a081`
- std::complex<T> now has +=, -=, *= and /= with a std::complex of another element type. (**tested**, **upstream**; [#645](https://github.com/rysana-os/ftlc/issues/645)) `a082`
- When a lambda is a coroutine, the constructor of its promise type can now receive the lambda object as first argument, followed by the call's arguments. (**tested**) `a084`
  - Note: The references disagree: GCC passes the lambda object as the new release does; Clang, with libstdc++ and with libc++, uses the default constructor as 0.5.4 did.
- In a std::generator, co_yield std::ranges::elements_of(g) with an lvalue generator g of the same yielded type now moves g into the nested awaitable and hands over to it directly, as it already did for an rvalue. (**tested**, **upstream**; [#821](https://github.com/rysana-os/ftlc/issues/821)) `a085`
  - Note: Kind changed from speed to fix and effect from speed to wrong-code after the issue's example; the reader's three programs gave the same output with both releases.
- std::string::resize_and_overwrite now throws std::length_error when the requested size is above max_size(). (**tested**, **upstream**; [#841](https://github.com/rysana-os/ftlc/issues/841)) `a086`
- std::filesystem::weakly_canonical now keeps the trailing slash of a path that names an existing non-directory, such as "file/". (**tested**, **upstream**; [#840](https://github.com/rysana-os/ftlc/issues/840)) `a087`
- The constructor std::filesystem::directory_entry(path, error_code&) now leaves the entry's path empty when it reports an error. (**tested**, **upstream**; [#815](https://github.com/rysana-os/ftlc/issues/815)) `a088`
  - Note: As with libstdc++; libc++ keeps the path, as 0.5.4 did.
- std::filesystem::directory_entry::exists(error_code&) no longer clears the error when the target is not found. (**tested**, **upstream**; [#818](https://github.com/rysana-os/ftlc/issues/818)) `a089`
- std::filesystem::copy of a symbolic link now reports invalid_argument with copy_options::create_symlinks alone, and with copy_symlinks when the destination exists; before, the first made a link and the second reported file_exists. (**tested**, **upstream**; [#816](https://github.com/rysana-os/ftlc/issues/816)) `a090`
  - Note: As with libstdc++; libc++ gives the results of 0.5.4.
- std::basic_ios::move now leaves the target's rdbuf() null, for narrow and wide streams; before, the target kept its earlier stream buffer. (**tested**, **upstream**; [#792](https://github.com/rysana-os/ftlc/issues/792)) `a092`
- Inserting a null streambuf pointer into an output stream that already has eofbit or failbit set now also sets badbit. (**tested**, **upstream**; [#762](https://github.com/rysana-os/ftlc/issues/762)) `a093`
  - Note: As with libstdc++; libc++ does not set badbit, as 0.5.4.
- An exception thrown by the stream buffer while >> reads a bool with boolalpha, or a void*, now sets badbit, and is rethrown only if exceptions() asks for it. (**tested**, **upstream**; [#846](https://github.com/rysana-os/ftlc/issues/846)) `a094`
- Reading a bool as a number from a narrow stream now makes one sentry, so that a tied stream is flushed once, and the variable keeps its value when an exception of the stream buffer ends the reading. (**tested**, **upstream**; [#847](https://github.com/rysana-os/ftlc/issues/847), [#1079](https://github.com/rysana-os/ftlc/issues/1079), [#1474](https://github.com/rysana-os/ftlc/issues/1474)) `a095`
  - Note: The summary is completed from the source. The new release differs from libstdc++ and libc++ for one input: -9223372036854775806 marks "nothing read" inside the function, so that reading this number leaves the variable and the state unchanged. In 0.5.7 the examples of [#1079](https://github.com/rysana-os/ftlc/issues/1079) and [#1474](https://github.com/rysana-os/ftlc/issues/1474) give the references' result again.
- pbackfail(eof) of the wide and other general std::basic_stringbuf now returns Traits::not_eof(eof) after stepping back; before it returned the character. (**tested**, **upstream**; [#856](https://github.com/rysana-os/ftlc/issues/856)) `a096`
- std::filebuf::overflow(eof) now writes the buffered characters to the file; before it reported success and left them in the buffer unless the buffer was full. (**tested**, **upstream**; [#852](https://github.com/rysana-os/ftlc/issues/852)) `a097`
  - Note: As with libstdc++; with libc++ the reader's test shows an empty file, as with 0.5.4.
- With boolalpha, std::num_get now sets failbit when the input matches the locale's names for true and false both, or when the matched name is empty. (**tested**, **upstream**; [#843](https://github.com/rysana-os/ftlc/issues/843)) `a099`
  - Note: As with libstdc++; libc++ gives true without failbit in the reader's test.
- find, contains and count of the unordered containers no longer make a temporary key to test the argument's type: an argument of a class derived from the key type is not copied, and a key's converting constructor is no longer instantiated with a const argument. (**tested**, **upstream**; [#461](https://github.com/rysana-os/ftlc/issues/461)) `a100`
  - Note: Kind and effect changed from speed after the issue's example. The second visible effect is speed: the reader's test counts no copies of the key where 0.5.4 made some.
- std::flat_map and std::flat_set are now cleared when an exception from moving or copying an element interrupts insert or erase, so that they are not left with sequences of different length, unsorted keys or moved-from elements. (**tested**, **upstream**; [#789](https://github.com/rysana-os/ftlc/issues/789), [#793](https://github.com/rysana-os/ftlc/issues/793)) `a101`
  - Note: As with libstdc++ in the readers' tests; libc++ leaves unsorted keys after the insert, as 0.5.4 did.
- swap of std::flat_map and std::flat_set is now noexcept only if swapping the comparison object is, and an exception from that swap leaves the elements of both containers in place. (**tested**, **upstream**; [#822](https://github.com/rysana-os/ftlc/issues/822)) `a102`
  - Note: The new release, also 0.5.7, differs from libstdc++ and libc++ after the exception: in the reader's test both libraries leave both containers empty, while FTLC keeps their elements. The results for noexcept agree.
- A std::unique_ptr with the default deleter can now be initialized from any null pointer constant or object that converts to std::nullptr_t, for example with return 0;. (**tested**, **upstream**; [#273](https://github.com/rysana-os/ftlc/issues/273)) `a103`
- operator== of std::normal_distribution, and of the distributions built on it such as std::lognormal_distribution, now also compares the saved second value. (**tested**, **upstream**; [#786](https://github.com/rysana-os/ftlc/issues/786)) `a105`
- std::discrete_distribution(0, xmin, xmax, fw) no longer calls fw and gives the single probability 1. (**tested**, **upstream**; [#787](https://github.com/rysana-os/ftlc/issues/787)) `a106`
- A default-constructed std::piecewise_constant_distribution or std::piecewise_linear_distribution now compares equal to one built with the same interval 0 to 1 and equal weights. (**tested**, **upstream**; [#784](https://github.com/rysana-os/ftlc/issues/784)) `a107`
- default_seed of std::subtract_with_carry_engine now has a 32-bit unsigned type whatever the engine's result type is. (**tested**, **upstream**; [#651](https://github.com/rysana-os/ftlc/issues/651)) `a108`
  - Note: As with libstdc++; in libc++ the member has the engine's result type, as in 0.5.4.
- std::shuffle and std::ranges::shuffle now call swap in every step, also when the element is swapped with itself. (**tested**, **upstream**; [#785](https://github.com/rysana-os/ftlc/issues/785)) `a109`
  - Note: Kind changed from behaviour to fix after the issue, which refers to the number of swaps the standard gives. The resulting order is the same for ordinary swaps. As with libstdc++; libc++ does not swap in every step. The summary includes std::ranges::shuffle from the issue's example.
- std::ranges algorithms such as count_if, any_of and all_of now accept iterators that are themselves ranges, such as std::filesystem::directory_iterator. (**tested**, **upstream**; [#242](https://github.com/rysana-os/ftlc/issues/242)) `a110`
  - Note: std::ranges::for_each with two directory_iterator objects is still rejected in 0.5.5, now as ambiguous, unlike with libstdc++ and libc++; 0.5.7 accepts it.
- The std::bitset constructor from a character pointer and a count now reads exactly that many characters, so that a null character among them throws std::invalid_argument; before, it ended the text. (**tested**, **upstream**; [#858](https://github.com/rysana-os/ftlc/issues/858)) `a117`
- Reading a std::bitset from a stream now makes one sentry, so that a tied stream is flushed once per extraction, no longer changes gcount(), and sets failbit for std::bitset<0> when skipping whitespace reaches the end of the input. (**tested**, **upstream**; [#859](https://github.com/rysana-os/ftlc/issues/859), [#857](https://github.com/rysana-os/ftlc/issues/857), [#549](https://github.com/rysana-os/ftlc/issues/549)†) `a118`
  - Note: The summary is completed from the source and the issues' examples; the reader's test shows gcount(). [#549](https://github.com/rysana-os/ftlc/issues/549) is about speed, which was not measured for this record, and stays open.

</details>

<details><summary><b>c++/classes</b> (27)</summary>

- Members of a nested class that is inherited from a base can be defined through the derived class, as in int D::In::g() { ... }, and a qualifier may repeat the class's own name. (**tested**, **upstream**; [#291](https://github.com/rysana-os/ftlc/issues/291), [#292](https://github.com/rysana-os/ftlc/issues/292), [#447](https://github.com/rysana-os/ftlc/issues/447)) `c050`
- A member function defined outside a class derived from a standard container may use the container's member types unqualified in its parameter list. (**tested**, **upstream**; [#684](https://github.com/rysana-os/ftlc/issues/684)) `c051`
- The type of a member that is defined outside its class is checked with the access rights of that class, so it may name private members. (**tested**, **upstream**; [#269](https://github.com/rysana-os/ftlc/issues/269)) `c052`
  - Note: Effect changed from unknown because of the example of [#269](https://github.com/rysana-os/ftlc/issues/269); the readers' tests show no difference.
- Static data members that are arrays of std::string or std::vector can be defined with a braced initializer. (**tested**, **upstream**; [#264](https://github.com/rysana-os/ftlc/issues/264)) `c053`
- Dynamic initialization of the elements of a global array of class type now constructs them and no longer calls an assignment operator. (**tested**, **upstream**; [#577](https://github.com/rysana-os/ftlc/issues/577)) `c054`
  - Note: Second effect: arrays of classes without a usable assignment are now accepted, as in [#577](https://github.com/rysana-os/ftlc/issues/577).
- A member function can call its own class's implicit assignment as S::operator=(other). (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `c055`
- A defaulted operator<=> with a declared category accepts a member whose own <=> returns a class that converts to that category. (**tested**) `c057`
- In a range-based for over a braced list, elements of an aggregate type with a destructor that were already built are now destroyed when a later element's initializer throws. (**tested**) `c058`
- In a class whose base class has the same name as a class in an enclosing namespace, the plain name now means the base class also in member declarations. (**tested**, **upstream**; [#103](https://github.com/rysana-os/ftlc/issues/103)) `c059`
  - Note: In the example of [#103](https://github.com/rysana-os/ftlc/issues/103) the earlier release rejected the program; in the reader's test the class had another layout.
- In a derived class, a nested class is preferred over a member class template of the same name in a base class. (**tested**) `c060`
- An unnamed member class with a base class, struct : B { ... } m;, can use the names of the enclosing class, including private and inherited ones. (**tested**, **upstream**; [#296](https://github.com/rysana-os/ftlc/issues/296)) `c061`
- The implicit move assignment of a class now uses a member's or base's operator= template when its copy assignment is deleted, and std::is_move_assignable is true for such a class. (**tested**, **upstream**; [#193](https://github.com/rysana-os/ftlc/issues/193)) `c062`
  - Note: For a member that is an array, GCC and FTLC call the template for each element, while Clang prints the values of a plain copy.
- A using-declaration for a base's public function is now accepted when the base also has a private using-declaration of the same name. (**tested**, **upstream**; [#460](https://github.com/rysana-os/ftlc/issues/460)) `c063`
  - Note: Where the parameter lists differ, so that the private function is named too, 0.5.5 and 0.5.7 accept the program and GCC and Clang reject it.
- Constructors can be inherited through an alias, an alias template or a namespace-qualified alias of the base. (**tested**, **upstream**; [#256](https://github.com/rysana-os/ftlc/issues/256), [#478](https://github.com/rysana-os/ftlc/issues/478)) `c064`
- A class or enumeration defined inside a thread_local static member declaration is now a member of the class and can be named as such. (**tested**, **upstream**; [#458](https://github.com/rysana-os/ftlc/issues/458), [#260](https://github.com/rysana-os/ftlc/issues/260)) `c065`
- A class defined in a member typedef is now a member of the enclosing class: Outer::In names it, and it can use the enclosing class's members. (**tested**, **upstream**; [#749](https://github.com/rysana-os/ftlc/issues/749)) `c066`
- Braced initialization of a class with inherited constructors now considers the base's constructor templates that take a std::initializer_list, and picks the best fitting list constructor. (**tested**, **upstream**; [#366](https://github.com/rysana-os/ftlc/issues/366)) `c067`
  - Note: In the first two examples of [#366](https://github.com/rysana-os/ftlc/issues/366) the earlier release built a program that called another constructor. The second one uses new T{...}, which is not part of this change. Related: b059.
- A class whose only constructor is a template that needs arguments no longer counts as default-constructible: A a; is an error, and requires { T(); } is false. (**tested**, **upstream**; [#332](https://github.com/rysana-os/ftlc/issues/332)) `c068`
- A parameter of a member function of a local class may have the same name as a constant or variable of the enclosing function. (**tested**, **upstream**; [#444](https://github.com/rysana-os/ftlc/issues/444)) `c069`
- When a member function or constructor throws, only its own objects are destroyed for it; before, a local variable of another function could be destroyed as well. (**tested**; [#984](https://github.com/rysana-os/ftlc/issues/984)) `c070`
  - Note: Kind and effect changed from unknown: the reader's three attempts show no difference, the example of [#984](https://github.com/rysana-os/ftlc/issues/984) does (exit code 2 with 0.5.4, 1 with 0.5.5, GCC and Clang).
- A member initializer with a braced list in parentheses, m({a, b}), now calls a constructor with the list as its one argument. (**tested**, **upstream**; [#479](https://github.com/rysana-os/ftlc/issues/479)) `c071`
  - Note: Where one constructor takes two arguments and another takes the list, 0.5.4 called the former and 0.5.5 calls the latter; GCC and Clang reject that program as ambiguous, and 0.5.7 accepts it as 0.5.5 does.
- typeid now works on a class member that is a reference to a polymorphic class. (**tested**, **upstream**; [#239](https://github.com/rysana-os/ftlc/issues/239)) `c072`
- The names from typeid(...).name() of types in unnamed namespaces now contain _GLOBAL__N_1, the form used by GCC and Clang. (**tested**) `c073`
  - Note: For a class local to a function in an unnamed namespace GCC's name has an extra L; FTLC's equals Clang's. The comparison of equally named types of two files gives false with FTLC and GCC and true with Clang.
- Initialization from a braced list no longer reports an explicit constructor that belongs to a member of the object instead of the object's class. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `c074`
  - Note: Effect changed from unknown because of the snippet in [#447](https://github.com/rysana-os/ftlc/issues/447), which 0.5.4 rejects and 0.5.5 accepts; the reader's tests show no difference.
- An object of the base class can be assigned to an object of a derived class that has using Base::operator=;. (**tested**, **upstream**; [#480](https://github.com/rysana-os/ftlc/issues/480)) `c075`
- std::is_nothrow_move_constructible now goes by the S(S&&) constructor when a class also has a S(const S&&) constructor. (**tested**, **upstream**; [#286](https://github.com/rysana-os/ftlc/issues/286)) `c076`
- std::is_nothrow_move_constructible now goes by a constructor template when a class with a copy constructor and no move constructor is moved through that template. (**tested**; [#343](https://github.com/rysana-os/ftlc/issues/343)) `c077`
  - Note: The maintainer's comment on [#343](https://github.com/rysana-os/ftlc/issues/343) for 0.5.5 says that the trait is still false for a class with a member of such a type; the issue is open.

</details>

<details><summary><b>c++/constant-evaluation</b> (6)</summary>

- A `constexpr` array, global or a static member, of a class with a non-trivial `constexpr` destructor is evaluated at compile time, so its elements can be used in constant expressions. (**tested**, **upstream**; [#304](https://github.com/rysana-os/ftlc/issues/304)) `b092`
  - Note: Two halves of one change. For a global array the reader gave the effect wrong-code: before, the elements were constructed at run time and a static_assert on them was reported as not checked.
- Static member arrays of `__int128` can now be initialized by constant expressions such as calls of constexpr functions. (**tested**, **upstream**; [#154](https://github.com/rysana-os/ftlc/issues/154)) `b093`
- A lambda without captures can use a local reference that is bound to a global or static object. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `b094`
  - Note: Three readers saw parts of one change.
- In compile-time evaluation, values of `_BitInt(N)` types are now cut to N bits after an operation, also where N is not the size of a machine type. (*read*) `b095`
- Compile-time evaluation accepts an unknown reference to an object of size zero, so a lambda without captures that was passed as a parameter can be called in a constant expression. (**tested**, **upstream**; [#397](https://github.com/rysana-os/ftlc/issues/397)) `b096`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5.
- In constant expressions, a statement or left comma operand that only names a variable (`u;`, `(void)u`) no longer counts as reading it, so an uninitialized or non-constant variable is accepted there. (**tested**, **upstream**; [#340](https://github.com/rysana-os/ftlc/issues/340)) `b097`

</details>

<details><summary><b>c++/overload-and-lookup</b> (37)</summary>

- Inside a nested class, a data member hides a class or class alias of the same name in the enclosing class. (**tested**, **upstream**; [#251](https://github.com/rysana-os/ftlc/issues/251)) `b049`
  - Note: The alias was added to the summary from the example of the issue.
- In a class body, a data member now hides a type or class template of the same name at namespace scope, for example in `int arr[sizeof(T)]` after `int T;`; before, the type was taken. (**tested**, **upstream**; [#47](https://github.com/rysana-os/ftlc/issues/47), [#289](https://github.com/rysana-os/ftlc/issues/289)) `b050`
  - Note: In the reader's test the size of the class changes; the two linked examples were rejected by 0.5.4. The maintainer tracked [#47](https://github.com/rysana-os/ftlc/issues/47) in [#91](https://github.com/rysana-os/ftlc/issues/91) and names no release for it; its example is as expected from 0.5.5 on.
- Inside a class, a member function template now hides a class template of the same name at namespace scope, so that `make<int>(v);` calls the member. (**tested**, **upstream**; [#117](https://github.com/rysana-os/ftlc/issues/117)) `b051`
- A member function can call a standard container's member through an intermediate base class (`B::size()`, `B::push_back(x)` with `struct B : std::vector<int>`). (**tested**, **upstream**; [#684](https://github.com/rysana-os/ftlc/issues/684)) `b053`
- A class derived from a standard container can call the container's subscript as `operator[](i)`. (**tested**, **upstream**; [#241](https://github.com/rysana-os/ftlc/issues/241)) `b054`
- In a class derived from `std::vector`, `std::string` or another built-in library class, a member of the class's own hides the library's member of that name, and a name that also comes from another base class is ambiguous. (**tested**, **upstream**; [#387](https://github.com/rysana-os/ftlc/issues/387)) `b055`
  - Note: Three readers saw parts of one change (functions, data members and the common lookup). Two of them gave the kind stricter with the effect compile-rejects: outside constraints such a use is now an error, as with GCC and Clang.
- A class derived from std::vector or std::string can add overloads to library functions with "using Base::name;". (**tested**, **upstream**; [#387](https://github.com/rysana-os/ftlc/issues/387)) `b056`
  - Note: In [#387](https://github.com/rysana-os/ftlc/issues/387) the program compiled with 0.5.4 and called the class's own function; in the reader's test the call was rejected. The reader notes that the choice is not a full overload resolution over both sets.
- `using ns::operator+;` now joins an operator template with one of the same name already in the scope, instead of reporting a redefinition. (**tested**, **upstream**; [#642](https://github.com/rysana-os/ftlc/issues/642)) `b057`
- `new T{...}` now prefers an initializer-list constructor that is a template or is inherited (`using B::B;`), as `T{...}` does. (**tested**, **upstream**; [#366](https://github.com/rysana-os/ftlc/issues/366)) `b059`
  - Note: Two readers saw one change. The first and third example of [#366](https://github.com/rysana-os/ftlc/issues/366) are about `T{...}` without `new`; they are as expected from 0.5.5 on too. Related: c067.
- Assignment to a class whose implicit assignment is deleted now also considers assignment operator templates of the class. (**tested**, **upstream**; [#193](https://github.com/rysana-os/ftlc/issues/193)) `b060`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5.
- In a conditional operator, a static member named through an object expression is an lvalue: `c ? obj.shared : obj.own` no longer copies, and an array keeps its type. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `b061`
  - Note: The lvalue part of the summary comes from the reader's evidence and test and from [#447](https://github.com/rysana-os/ftlc/issues/447), where 0.5.4 rejected the program (call to a deleted copy constructor). The reader's sizeof example gave 8 and now gives 4.
- The conditional operator with two different comparison categories (`strong_ordering` and `weak_ordering`, for example) now gives the weaker category. (**tested**) `b062`
- The address of a replaceable or placement `operator new` or `operator delete` can be taken for every signature, for example the nothrow, sized and `align_val_t` forms. (**tested**, **upstream**; [#197](https://github.com/rysana-os/ftlc/issues/197)) `b063`
  - Note: Two readers saw the library declarations and their use.
- A program that itself declares, but does not define, a replaceable `operator new`/`operator delete` (for example `operator new[]`) and calls it by name now links to the library's version or to the program's own single-object version. (**tested**, **upstream**; [#198](https://github.com/rysana-os/ftlc/issues/198)) `b064`
- A conversion function to a reference can be called by name through an alias, as in `s.operator R()` with `using R = int&;`. (**tested**, **upstream**; [#402](https://github.com/rysana-os/ftlc/issues/402)) `b065`
  - Note: Three readers saw parts of one change.
- Calling a function through a pointer made with `reinterpret_cast` from a function of another type now reaches the function. (**tested**, **upstream**; [#216](https://github.com/rysana-os/ftlc/issues/216)) `b068`
  - Note: The C++ standard leaves such a call undefined; GCC and Clang both reach the function.
- `auto x = {p};` with a const object `p` now deduces `std::initializer_list` of the type without const. (**tested**, **upstream**; [#265](https://github.com/rysana-os/ftlc/issues/265), [#267](https://github.com/rysana-os/ftlc/issues/267)) `b069`
  - Note: The reader notes that a `const int` gave the right type in both releases; the examples of the issues use references to const int and were rejected by 0.5.4 (a static_assert failed).
- `auto b{a};` for a class with an initializer-list constructor now calls that constructor. (**tested**, **upstream**; [#219](https://github.com/rysana-os/ftlc/issues/219)) `b070`
- A `using namespace` that stands after a template no longer makes names visible in it, neither in member functions of class templates nor in the overloads of an unqualified call. (**tested**, **upstream**; [#183](https://github.com/rysana-os/ftlc/issues/183)) `b072`
  - Note: Two readers saw one change; for the first half the reader gave the kind stricter: a program that relied on such a directive is now rejected, as with GCC and Clang. The example of [#183](https://github.com/rysana-os/ftlc/issues/183) was rejected by 0.5.4 and compiles with 0.5.5.
- A class name that is hidden by a function of the same name is found before `::`, also for nested types, as in `F::In x;`. (**tested**; [#38](https://github.com/rysana-os/ftlc/issues/38)) `b073`
  - Note: A nested type of such a class in a namespace, `N::S::In`, is still rejected by 0.5.5 and 0.5.7 and accepted by GCC and Clang (test e17b of slice 03).
- In inline member functions and in templates, a name now refers to what was declared before that point, not to a later declaration of the same name in an inner namespace. (**tested**, **upstream**; [#396](https://github.com/rysana-os/ftlc/issues/396), [#447](https://github.com/rysana-os/ftlc/issues/447)) `b074`
  - Note: In [#396](https://github.com/rysana-os/ftlc/issues/396) the result of the program was another one; in [#447](https://github.com/rysana-os/ftlc/issues/447) the program was rejected ('use of undeclared identifier').
- Inside a class, also one that is defined outside its enclosing class, member class templates of the enclosing classes are found by their plain name. (**tested**, **upstream**; [#240](https://github.com/rysana-os/ftlc/issues/240), [#457](https://github.com/rysana-os/ftlc/issues/457) (probable)) `b075`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked examples are rejected by 0.5.4 and compile with 0.5.5.
- Binding an `__int128` value to a `const` reference or rvalue reference to `float` or `double` now converts the value. (**tested**) `b077`
- The lookup of a member type through several bases no longer reports an ambiguity when a later base has a declaration that hides both of the earlier ones. (**tested**, **upstream**; [#418](https://github.com/rysana-os/ftlc/issues/418)) `b078`
  - Note: Clang accepts the reader's test with the same result as 0.5.5; GCC reports the name as ambiguous. The first example of [#418](https://github.com/rysana-os/ftlc/issues/418) is about a data member, which another function looks up.
- Pointer arithmetic works on an object of a class that converts to a reference to an array. (**tested**, **upstream**; [#638](https://github.com/rysana-os/ftlc/issues/638)) `b079`
- Naming a member that is found in two base classes in a pointer to member (`&D::x`) is now treated as ambiguous: an error, or an unsatisfied constraint. (**tested**, **upstream**; [#310](https://github.com/rysana-os/ftlc/issues/310)) `b080`
- A function that is declared again is matched with the declaration in the current namespace also when name lookup finds one of another namespace first. (*read*) `b081`
- A braced list with an integer where the aggregate or the element type needs a pointer no longer matches in overload resolution. (**tested**; [#344](https://github.com/rysana-os/ftlc/issues/344)) `b082`
  - Note: The maintainer keeps [#344](https://github.com/rysana-os/ftlc/issues/344) open for aggregate members inherited from a base class; its example is as expected from 0.5.5 on.
- The literal 0 converts to a std::function parameter in overload resolution, for example of a constructor, as nullptr does. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `b083`
- An inherited constructor whose further parameters have default arguments can be used for an implicit conversion. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `b084`
- A constructor template whose first parameter has a type that is not deduced is used for an implicit conversion only when the argument converts to that type. (**tested**, **upstream**; [#446](https://github.com/rysana-os/ftlc/issues/446)) `b085`
  - Note: In the issue the effect was an ambiguous call.
- The comparison category types (std::strong_ordering and the others) no longer convert to int, bool or floating types. (**tested**, **upstream**; [#657](https://github.com/rysana-os/ftlc/issues/657)) `b086`
  - Note: The example of [#657](https://github.com/rysana-os/ftlc/issues/657) was rejected by 0.5.4 as ambiguous and compiles with 0.5.5. Code that relied on the conversion to int is now rejected.
- Argument-dependent lookup finds functions of the global namespace for a class that is only declared. (**tested**) `b087`
- A global function that is hidden by one of the current namespace is no longer found by argument-dependent lookup for arguments of std class types. (**tested**, **upstream**; [#259](https://github.com/rysana-os/ftlc/issues/259)) `b088`
  - Note: The two examples of the issue were rejected by 0.5.4 (a failed static_assert, an ambiguous call).
- A program's operator for a specialization of a std class template in a nested namespace (such as a std::chrono duration) accepts an operand of another specialization that converts to it. (**tested**) `b089`
  - Note: The reader notes that the condition does not hold for templates directly in std: the same program with `std::pair` or `std::shared_ptr` is still rejected by 0.5.5 and accepted by GCC and Clang.
- An operator function with a parameter of a user's class type is no candidate for an enumeration and an arithmetic operand when the arithmetic operand does not convert to that class. (**tested**, **upstream**; [#270](https://github.com/rysana-os/ftlc/issues/270)) `b090`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5.
- A class object converts to a const-qualified enumeration or scalar type, for example in static_cast<const E>(s). (**tested**, **upstream**; [#272](https://github.com/rysana-os/ftlc/issues/272)) `b091`

</details>

<details><summary><b>c++/parse</b> (14)</summary>

- A variable or member of a built-in type such as long can be named weak_ordering, strong_ordering or partial_ordering. (**tested**, **upstream**; [#335](https://github.com/rysana-os/ftlc/issues/335)) `c032`
  - Note: In the example of [#335](https://github.com/rysana-os/ftlc/issues/335) the member was dropped without a message before, so the built program had another class size; in the reader's test the program was rejected.
- A qualified name that repeats the class's own name, such as S::S::member, is now accepted in an initializer. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `c033`
  - Note: Effect changed from unknown because of the snippet in [#447](https://github.com/rysana-os/ftlc/issues/447); the reader's tests show no difference. The declaration S::S::In i; in a function is still rejected by 0.5.5 and 0.5.7, where GCC and Clang accept it.
- A declaration such as V p(float(a[i].x)); is no longer read as a function declaration: what follows the subscript now decides between an expression and a declaration. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447)) `c034`
  - Note: Effect changed from unknown because of the snippet in [#447](https://github.com/rysana-os/ftlc/issues/447); the reader's tests show no difference.
- A parenthesized name that is not yet declared, followed by [, as in T(x)[n], is taken as an array declaration in more cases, also for a parameter. (**tested**, **upstream**; [#748](https://github.com/rysana-os/ftlc/issues/748)) `c035`
  - Note: Effect changed from unknown because of the example of [#748](https://github.com/rysana-os/ftlc/issues/748); the reader's tests show no difference.
- The const and volatile state of a declarator is restored after the array type is built, no longer before. (*read*) `c036`
  - Note: The reader's tests show no difference between the two releases; the entry rests on the source. [#409](https://github.com/rysana-os/ftlc/issues/409), about a const that is lost from an array parameter of a class template instance, may belong here, but no source shows the connection.
- A trailing return type may be written with struct, class, union or enum directly before the function body. (**tested**, **upstream**; [#640](https://github.com/rysana-os/ftlc/issues/640)) `c037`
- A non-type template parameter can have a type that is written as typename ::Name::type. (**tested**, **upstream**; [#639](https://github.com/rysana-os/ftlc/issues/639)) `c038`
- In for (const auto*& p : a), the reference p can now be assigned to; before, it was treated as read-only. (**tested**, **upstream**; [#263](https://github.com/rysana-os/ftlc/issues/263)) `c039`
- Types that a class inherits from a standard container base, such as D::value_type or D::const_iterator with D derived from std::vector<int>, are recognized in the parameter list of a function declaration or definition. (**tested**, **upstream**; [#684](https://github.com/rysana-os/ftlc/issues/684)) `c040`
  - Note: Two readers saw one change. The other half of [#684](https://github.com/rysana-os/ftlc/issues/684) is the change about unqualified member types. `W<int>::size_type(m);` as a declaration with a parenthesized name is accepted by GCC and Clang and rejected by 0.5.4, 0.5.5 and 0.5.7 (test e13b of slice 02).
- A parameter pack may have the same name as a variable, constant or type of an enclosing function. (**tested**, **upstream**; [#341](https://github.com/rysana-os/ftlc/issues/341)) `c041`
  - Note: In the reader's test the earlier release rejects the program; in the example of [#341](https://github.com/rysana-os/ftlc/issues/341) it built a program that ignored the pack.
- A pack expansion such as T&..., T&&... or T*... in template arguments inside parentheses, as in (N::g<T&...>(t...)), (a.template g<T&...>()) or requires (std::is_constructible_v<int, A&&...>), is no longer taken for a fold expression. (**tested**, **upstream**; [#200](https://github.com/rysana-os/ftlc/issues/200)) `c042`
  - Note: Two readers saw the same rule in two functions, for calls without and with a member access.
- The promise constructor of a lambda coroutine receives the closure object as its first argument. (**tested**) `c044`
  - Note: GCC gives the result of the new release; the installed Clang gives that of the old one, also with libc++.
- co_return of a coroutine parameter moves it also when the name is in parentheses, and a local variable that hides a parameter is judged by its own type. (**tested**) `c045`
- throw; rethrows the exception that is being handled also when another exception was thrown more recently, for example while unwinding through a destructor. (**tested**) `c046`

</details>

<details><summary><b>c++/templates</b> (42)</summary>

- `std::function` and `std::move_only_function` can be given as template template arguments, and their signature can be deduced through a template template parameter. (**tested**, **upstream**; [#27](https://github.com/rysana-os/ftlc/issues/27)) `b001`
  - Note: Three readers saw parts of one change (the hooks, the library declarations and their use).
- `std::function<T>` with a `T` that is no function type, or a function type with `const`, a reference qualifier or `noexcept`, can be named and is a class type that is not defined. (**tested**, **upstream**; [#412](https://github.com/rysana-os/ftlc/issues/412)) `b002`
  - Note: The const, reference and noexcept part of the summary comes from the reader's evidence and the issue. The reader's test uses a template template parameter; the issue writes std::function<int> directly, where 0.5.4 reported 'std::function needs a function type'.
- On Linux and macOS, C++ programs whose templates produce many tokens no longer stop with `internal compiler error: token stream capacity exceeded`: there is address space for up to about 33 million more tokens, if the system grants it. (**tested**, **upstream**; [#202](https://github.com/rysana-os/ftlc/issues/202), [#203](https://github.com/rysana-os/ftlc/issues/203)) `b005`
  - Note: Two readers saw the two halves (the reservation and its use). On other systems the extra room is 0. Related: c083.
- Pack expansions of expressions that give a class value, the address of an object or a function, such as `V{Is * 2}...`, `&Z<T>::z...` or `(P + 0)...`, are accepted as template arguments and keep their value. (**tested**, **upstream**; [#354](https://github.com/rysana-os/ftlc/issues/354), [#415](https://github.com/rysana-os/ftlc/issues/415)) `b008`
  - Note: Two readers saw one change of Parser::expand_pattern_arg and its caller. In [#415](https://github.com/rysana-os/ftlc/issues/415) the example compiled with 0.5.4 and gave another result (exit code 1, now 0); in the other cases the program was rejected.
- The address of a function as a template argument inside a requires-expression or `decltype` is the function itself, so constraints that compare it, and calls through it, give the right result. (**tested**, **upstream**; [#400](https://github.com/rysana-os/ftlc/issues/400)) `b009`
  - Note: The reader's test shows a requires-expression; `decltype` was added from the issue.
- The type of a function template specialization with a deduced return type (`auto`) is known where it is named without a call, for example in `decltype(tw<char>)` or `&S::get<5>`, and calls through such an address reach the function. (**tested**, **upstream**; [#395](https://github.com/rysana-os/ftlc/issues/395)) `b010`
  - Note: Two halves of one change, for free function templates and for static member function templates. In the reader's test of the first half a static_assert failed with 0.5.4 (compile-accepts); in [#395](https://github.com/rysana-os/ftlc/issues/395) the call through the pointer did nothing.
- During template argument substitution, `decltype` of an overloaded function name is now a substitution failure, so the next overload is chosen. (**tested**; [#414](https://github.com/rysana-os/ftlc/issues/414)) `b011`
  - Note: The maintainer says for 0.5.5 that `requires { sizeof(&T::f); }` with two overloads is still true, and names 0.5.7 for that part of [#414](https://github.com/rysana-os/ftlc/issues/414); the example of the issue gives the expected result from 0.5.5 on.
- Inside templates, a `decltype(...)` that ends a template argument list is treated as dependent in more places (before `{`, `;` or a function body), so a trailing return type such as `-> Obj<decltype(f(args)...)> {` no longer instantiates `Obj<void>`. (**tested**; [#162](https://github.com/rysana-os/ftlc/issues/162), [#38](https://github.com/rysana-os/ftlc/issues/38)) `b012`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked examples are rejected by 0.5.4 and compile with 0.5.5.
- A nested class of a nested class of a template specialization can be defined outside with a longer name, as in `struct A<int>::B::C { ... };`. (**tested**, **upstream**; [#641](https://github.com/rysana-os/ftlc/issues/641)) `b013`
  - Note: `template <> struct A<int>::B::C { ... };` for a member that was only declared is rejected by 0.5.4 and 0.5.5 and accepted by GCC and Clang (test e10 of slice 02); 0.5.7 still rejects it.
- A nested class that a class template declares first and defines outside the template is completed on demand, so it can be used inside the template where a complete class is needed (for example in `sizeof` or an array bound). (**tested**, **upstream**; [#255](https://github.com/rysana-os/ftlc/issues/255), [#1085](https://github.com/rysana-os/ftlc/issues/1085)) `b014`
  - Note: The example of [#1085](https://github.com/rysana-os/ftlc/issues/1085) differs from 0.5.5 on: a `std::pair` of such a nested class is named before the enclosing class template declares an alias, and the nested class then takes a global alias of the same name instead of the enclosing class's. The program exits 0 up to 0.5.4, as with GCC and Clang, exits 1 with 0.5.5 and 0.5.6, and exits 0 again from 0.5.7 on. The issue says that without the global alias 0.5.5 rejects the program with 'does not name a type'. That this change is the cause rests on the comment in the issue and on the source, not on a run.
- In a class template and in its explicit or partial specializations, the class's short name can be used in pointer-to-member declarators (`int (A::*p)()`). (**tested**, **upstream**; [#290](https://github.com/rysana-os/ftlc/issues/290)) `b015`
  - Note: Two readers saw one change (Parser::class_entry and its use). Only specializations show a difference in the tests; in the primary template the form worked before.
- A generic lambda inside a variadic template may have a parameter pack of the enclosing template that is not a plain type name, such as `void (*...g)(T)`, between `auto` parameters. (**tested**; [#58](https://github.com/rysana-os/ftlc/issues/58)) `b016`
  - Note: The maintainer names the nested generic lambda of [#58](https://github.com/rysana-os/ftlc/issues/58) as working with 0.5.5; the issue stays open for another part.
- Lambdas that combine a template head with `auto` parameters can stand inside a function with `auto` parameters or inside each other. (**tested**; [#447](https://github.com/rysana-os/ftlc/issues/447) (probable)) `b017`
  - Note: Three readers saw one change: the invented names of a lambda's `auto` parameters now include the position of the parameter list. Clang rejects two of the tests that behave alike with both releases (e46 and e46b of slice 03); GCC accepts them.
- An explicit specialization of a constructor can be defined through an alias of the class (`using AI = A<int>; template <> AI::A(int) { ... }`). (**tested**, **upstream**; [#268](https://github.com/rysana-os/ftlc/issues/268)) `b018`
  - Note: Two readers described the same function. The old message in the issue is another one ('expected ';' but found '::''), because its constructor has no parameters.
- An alias or typedef at namespace scope that names a standard library class template with a class of the program as argument no longer instantiates the library class at that point, so a specialization such as one of `std::hash` that follows is found. (**tested**, **upstream**; [#262](https://github.com/rysana-os/ftlc/issues/262)) `b019`
  - Note: Three readers saw parts of one change. Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5. One reader gave the kind behaviour; the issue shows a fix.
- An explicit instantiation of a function template skips the overloads whose parameters are of another kind (type or value) than the given arguments. (**tested**, **upstream**; [#892](https://github.com/rysana-os/ftlc/issues/892)) `b020`
  - Note: Two readers saw the helper and its use. Effect changed from unknown: the example of the issue is rejected by 0.5.4 and compiles with 0.5.5. One reader's test differs too, but another change of the release can explain that.
- An explicit instantiation of a deleted function template is accepted and no longer tries to define the function. (**tested**) `b021`
- Static member function templates called by name inside a member function are called without using the object, so a lambda without captures that calls one converts to a function pointer. (**tested**, **upstream**; [#448](https://github.com/rysana-os/ftlc/issues/448)) `b022`
  - Note: Kind changed from behaviour. Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5.
- `__PRETTY_FUNCTION__` shows template arguments of class type with their type and value, for example `P{1, 2.5e+0, "ab"}`, instead of `int` and `0`. (**tested**, **upstream**; [#122](https://github.com/rysana-os/ftlc/issues/122), [#58](https://github.com/rysana-os/ftlc/issues/58), [#1764](https://github.com/rysana-os/ftlc/issues/1764)) `b024`
  - Note: Two readers described the same function; one gave the effect output-format. The text follows GCC's form; Clang's is another. For a pointer to const inside such an argument GCC adds a cast that 0.5.5 and 0.5.7 do not print (test e24 of slice 03). The maintainer names 0.5.5 for [#122](https://github.com/rysana-os/ftlc/issues/122); the output of its example changes at 0.5.5, but the mechanical rule still counts it as different from the reference, as FTLC does not print `consteval` in front. A pack of class values that refer to a member still prints `{0}` ([#58](https://github.com/rysana-os/ftlc/issues/58), open). The example of [#1764](https://github.com/rysana-os/ftlc/issues/1764) prints a type and a value from 0.5.5 on, where it printed `0` before; for a pointer into a union the text names another member than GCC and Clang do.
- __PRETTY_FUNCTION__ now shows the values of a pack of non-type template arguments, such as int ...I = {1, -2, 3}, instead of a list of types. (**tested**; [#58](https://github.com/rysana-os/ftlc/issues/58)) `b025`
  - Note: The text follows GCC's form; Clang's is another. [#58](https://github.com/rysana-os/ftlc/issues/58) stays open for packs of class values that refer to a member.
- Specializations of variable templates now appear under their own name, such as `v<int, 3>`, in `__PRETTY_FUNCTION__`, instead of an internal name such as `__vtmpl0`. (**tested**; [#58](https://github.com/rysana-os/ftlc/issues/58) (probable)) `b026`
  - Note: For a reference parameter bound to such a variable both releases, and 0.5.7, print 0 where GCC and Clang print the variable's name (test e35 of slice 05). Clang prints names without the template arguments.
- While a template is instantiated in the middle of a qualified declaration such as `int N::f(...)`, the namespace and class of that declaration no longer affect names in the template. (*read*, **upstream**; [#989](https://github.com/rysana-os/ftlc/issues/989) (probable), [#129](https://github.com/rysana-os/ftlc/issues/129) (probable)) `b027`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked examples are rejected by 0.5.4 and compile with 0.5.5. Both links rest on the shape of the examples; a run with only this change would settle them. In a test of the reader (e45b of slice 03: an array bound of a static member, computed by a template that uses an enumerator also named in the class) 0.5.4, 0.5.5 and 0.5.7 print 8 where GCC and Clang print 3.
- A static member variable template that is only named in unevaluated operands, such as `sizeof` or `decltype`, is no longer instantiated and needs no definition. (**tested**; [#374](https://github.com/rysana-os/ftlc/issues/374)†, [#72](https://github.com/rysana-os/ftlc/issues/72)†) `b028`
  - Note: Two readers saw one change. [#72](https://github.com/rysana-os/ftlc/issues/72) stays open for another part; for the rest of [#374](https://github.com/rysana-os/ftlc/issues/374) the maintainer names 0.5.7.
- An explicit specialization of a static data member template can be declared first and defined later. (*read*; [#374](https://github.com/rysana-os/ftlc/issues/374)†) `b029`
  - Note: The reader's test and the example of [#374](https://github.com/rysana-os/ftlc/issues/374) are rejected by 0.5.4 and by 0.5.5, with different messages, and accepted by GCC and Clang. With 0.5.7 the test gives the result of GCC (later.json), and so does the example of the issue.
- A static member variable template that is used before its definition now uses a matching partial specialization instead of always the primary template. (**tested**) `b030`
  - Note: In one test (e07 of slice 05), where the partial specialization is declared in the class and defined outside, 0.5.5 and 0.5.7 build the program, while GCC and Clang compile it but do not link it. With the definition in the class all agree.
- A `const` variable template of class type that is initialized at run time is now `const` when it is used, so that overloads for `const` objects are chosen. (**tested**) `b031`
- In a class template, a default member initializer that no constructor uses no longer causes the function templates it calls to be instantiated. (**tested**, **upstream**; [#238](https://github.com/rysana-os/ftlc/issues/238)) `b032`
- A member function that is defined in a class template and then declared as an explicit specialization, `template <> int S<int>::f();`, can be defined in another file or later than its use. (**tested**, **upstream**; [#373](https://github.com/rysana-os/ftlc/issues/373)) `b033`
  - Note: Related: c010, for several files in one command, the form of the issue; the reader's test of that form gave the right result with both releases, and the difference showed when the file with the definitions was compiled on its own. With declaration, use and definition in one file (e34 of slice 05) 0.5.4 and 0.5.5 report 'no declaration of'; Clang accepts that program, GCC fails at the link step.
- A temporary array passed to a generic lambda keeps its array type: `auto&&` becomes an rvalue reference to the array, and `sizeof` gives the size of the array. (**tested**, **upstream**; [#246](https://github.com/rysana-os/ftlc/issues/246)) `b034`
- An explicit specialization (template <>) of a member class template inside the class is used. (**tested**) `b035`
  - Note: Clang agrees with 0.5.5; the installed GCC rejects a specialization in class scope.
- A partial specialization that is declared again after its definition no longer makes its uses ambiguous. (**tested**, **upstream**; [#257](https://github.com/rysana-os/ftlc/issues/257)) `b036`
- Partial specializations are compared by their whole argument lists: a `>` or `<` inside parentheses no longer ends or extends the comparison, so different ones stay apart and repeated ones are recognised. (**tested**, **upstream**; [#89](https://github.com/rysana-os/ftlc/issues/89)) `b037`
  - Note: The reader's test shows two different specializations that were taken for one. [#89](https://github.com/rysana-os/ftlc/issues/89) shows the other side: the same one, read a second time, was not recognised and 0.5.4 reported ambiguous partial specializations.
- An explicit specialization of a class template that was named before the primary template is defined is no longer overwritten by the primary's definition. (**tested**, **upstream**; [#21](https://github.com/rysana-os/ftlc/issues/21)) `b038`
  - Note: The maintainer names 0.5.5 for [#21](https://github.com/rysana-os/ftlc/issues/21) and describes a crash of the compiler (Boost.JSON) and a wrong constructor; the example in the issue table needs Boost and shows no result. In the reader's test 0.5.4 reported a redeclared member.
- A conversion function template defined outside its class is matched with its declaration when const is written on the other side of the type, and among several that differ in their template heads the right one is chosen. (**tested**, **upstream**; [#417](https://github.com/rysana-os/ftlc/issues/417)) `b039`
- A function template declared with an alias of a class in its parameters and defined with the class's own name (or the reverse) is matched as one template. (**tested**, **upstream**; [#271](https://github.com/rysana-os/ftlc/issues/271)) `b040`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5.
- A function template that is declared again with the same signature is not recorded a second time, so calls of it are no longer ambiguous. (**tested**, **upstream**; [#349](https://github.com/rysana-os/ftlc/issues/349), [#636](https://github.com/rysana-os/ftlc/issues/636)) `b041`
  - Note: Kind changed from behaviour. Effect changed from unknown: the reader's tests show no difference, but the linked examples are rejected by 0.5.4 and compile with 0.5.5.
- The type of a deduction guide can name the guide's parameters in decltype. (**tested**, **upstream**; [#243](https://github.com/rysana-os/ftlc/issues/243)) `b042`
- An alias template can use a member function or data member of its own name in its type (decltype(T().kind()) in an alias kind). (**tested**, **upstream**; [#653](https://github.com/rysana-os/ftlc/issues/653)) `b043`
  - Note: In the issue the error was hidden in a detection idiom, so a static_assert failed; in the reader's test 0.5.4 reported that an alias template cannot name itself.
- A function whose address is named only in unevaluated operands, such as `decltype(&C<T>::f)`, no longer has its body instantiated. (**tested**, **upstream**; [#125](https://github.com/rysana-os/ftlc/issues/125)) `b044`
  - Note: Effect changed from unknown: the reader's tests show no difference, but the linked example is rejected by 0.5.4 and compiles with 0.5.5. The example has two source files; with one file it compiled before.
- A program's own class derived from std::basic_string with a custom allocator can now be passed to a function template that takes const std::basic_string<C, Tr, A>&. (**tested**, **upstream**; [#261](https://github.com/rysana-os/ftlc/issues/261)) `b045`
- A program may now define a concept with the same name as something the standard library's own code uses, such as pair, get or move, without errors from inside the library. (**tested**, **upstream**; [#299](https://github.com/rysana-os/ftlc/issues/299)) `b046`
  - Note: The maintainer names 0.5.5 for [#299](https://github.com/rysana-os/ftlc/issues/299); in the issue table its example gives the expected result from 0.5.0 on, with 0.5.4 too.
- An out-of-line member function definition whose trailing requires clause uses other parameter names than the declaration is now matched to that declaration. (**tested**, **upstream**; [#416](https://github.com/rysana-os/ftlc/issues/416)) `b047`

</details>

<details><summary><b>c-library</b> (23)</summary>

- clone now accepts flags such as CLONE_VM, CLONE_VFORK, CLONE_PARENT_SETTID and CLONE_SETTLS with their extra arguments and runs the function on the given stack; before, any flag besides the exit signal gave EINVAL. (**tested**, **upstream**; [#877](https://github.com/rysana-os/ftlc/issues/877), [#872](https://github.com/rysana-os/ftlc/issues/872)† (probable)) `a021`
  - Note: Two of the three entries had the kind new; it is fix here, because the function existed and failed for these flags.
- fchmodat now accepts AT_EMPTY_PATH. (**tested**) `a022`
- A thread created with an attribute from pthread_attr_setstack now runs on the given memory, and pthread_getattr_np reports that stack; before, only the size was used. (**tested**, **upstream**; [#689](https://github.com/rysana-os/ftlc/issues/689)) `a023`
- When a thread is created, the size of its mapping (on macOS) and the part cleared when a thread's memory is reused (on macOS and arm64 Linux) are now rounded to the system's page size instead of 4096 bytes. (*read*) `a025`
  - Note: Read only; what a program would notice was not established.
- On macOS the runtime now measures timed waits with CLOCK_MONOTONIC_RAW, the clock that std::chrono::steady_clock reads there, instead of CLOCK_MONOTONIC. (**tested**; [#882](https://github.com/rysana-os/ftlc/issues/882)) `a027`
  - Note: Kind changed from behaviour to fix and effect from unknown to wrong-code after the issue's comments: with two different clocks a timed wait could end up to 1 microsecond before its deadline. Not run here. The result of the issue's example varies from run to run, because it prints a measured time.
- On WebAssembly, sched_getscheduler, sched_setscheduler, sched_getparam and sched_setparam now fail with EINVAL for a negative process id and with ESRCH for a process other than the program itself. (*read*) `a029`
  - Note: Read only.
- On WebAssembly, prctl with PR_TASK_PERF_EVENTS_DISABLE or PR_TASK_PERF_EVENTS_ENABLE now returns 0 instead of failing with EINVAL. (*read*) `a030`
  - Note: Read only.
- On WebAssembly, fchmodat with AT_SYMLINK_NOFOLLOW on a symbolic link now fails with EOPNOTSUPP instead of reporting success. (*read*) `a031`
  - Note: Read only.
- On Linux, getservbyname and getaddrinfo now look up service names and aliases in /etc/services; before, only eight built-in names were known. (**tested**, **upstream**; [#774](https://github.com/rysana-os/ftlc/issues/774)) `a032`
  - Note: The result depends on the machine's /etc/services; the eight names stay as a fallback and are the whole list on other systems.
- getnameinfo now returns host names from /etc/hosts (on Linux) and service names, unless NI_NUMERICHOST or NI_NUMERICSERV is given; before, it always returned numbers and failed with NI_NAMEREQD. (**tested**, **upstream**; [#774](https://github.com/rysana-os/ftlc/issues/774)) `a033`
  - Note: No name server is asked. The result depends on the machine's /etc/hosts and /etc/services.
- For a name found in /etc/hosts, gethostbyname and getaddrinfo with AI_CANONNAME now return the official name, the first one on the line, instead of the name that was asked for. (**tested**, **upstream**; [#773](https://github.com/rysana-os/ftlc/issues/773)) `a035`
  - Note: The table still marks the example of [#773](https://github.com/rysana-os/ftlc/issues/773) as different, because of a name that the test machine's hosts file does not have. The result depends on the machine's /etc/hosts.
- getaddrinfo with a null node and no address family now returns both the IPv6 and the IPv4 address instead of the IPv4 address only. (**tested**, **upstream**; [#579](https://github.com/rysana-os/ftlc/issues/579)) `a036`
- getaddrinfo now returns EAI_FAMILY for an address family other than AF_UNSPEC, AF_INET and AF_INET6; before, such a request could succeed. (**tested**, **upstream**; [#758](https://github.com/rysana-os/ftlc/issues/758)) `a037`
- getaddrinfo now honours AI_V4MAPPED and AI_ALL: an AF_INET6 request for a host with IPv4 addresses returns them as ::ffff:a.b.c.d instead of EAI_NONAME. (**tested**, **upstream**; [#772](https://github.com/rysana-os/ftlc/issues/772)) `a038`
  - Note: AI_ALL was read, not tested.
- setlocale and newlocale no longer accept every name that starts with "C.": besides "C", "POSIX" and "", only "C.UTF-8" and "C.utf8" are accepted, and other names give a null result. (**tested**, **upstream**; [#737](https://github.com/rysana-os/ftlc/issues/737)) `a041`
  - Note: The new release differs from glibc for the spellings C.UTF8 and C.utf-8: glibc returns a locale, 0.5.5 and 0.5.7 return null; 0.5.4 accepted them.
- fclose on a memory stream from fmemopen now returns EOF with errno ENOSPC when more was written than the buffer holds; before, it returned 0. (**tested**, **upstream**; [#811](https://github.com/rysana-os/ftlc/issues/811)) `a043`
  - Note: errno depends on the case under glibc: for the example of [#811](https://github.com/rysana-os/ftlc/issues/811), whose buffer is full from the start, glibc also sets ENOSPC; in the reader's test, where a part of the text still fits, glibc returns EOF without setting it, and 0.5.5 and 0.5.7 set it.
- fseek on a file stream now also moves the position of the underlying file descriptor, so that a read or lseek on fileno(f) after it starts at the new place. (**tested**, **upstream**; [#580](https://github.com/rysana-os/ftlc/issues/580)) `a044`
- addmntent now writes spaces, tabs, newlines and backslashes in the text fields as octal escapes, so that getmntent reads such an entry back correctly. (**tested**, **upstream**; [#813](https://github.com/rysana-os/ftlc/issues/813)) `a048`
- mblen and mbtowc now return 0 for an empty string even when the length given is 0, and mbtowc then stores a null character; before, they returned -1. (**tested**, **upstream**; [#738](https://github.com/rysana-os/ftlc/issues/738)) `a050`
- glob now accepts a pattern with an escaped slash and treats it as a slash. (**tested**, **upstream**; [#759](https://github.com/rysana-os/ftlc/issues/759)) `a051`
  - Note: The descriptions differ: the maintainer's comment says that the escaped slash is an ordinary character and not a separator; in the reader's test and in the issue's example the pattern matches the file in the subfolder, as with glibc.
- ftw now reports a symbolic link whose target does not exist as FTW_NS; before it passed FTW_SLN, which only nftw uses. (**tested**, **upstream**; [#757](https://github.com/rysana-os/ftlc/issues/757)) `a052`
- ftw and nftw now return -1 with errno ELOOP when they meet a symbolic link that loops; before they passed it to the callback and went on. (**tested**, **upstream**; [#757](https://github.com/rysana-os/ftlc/issues/757)) `a053`
  - Note: The code compares errno with 40, the value of ELOOP on Linux.
- stdc_bit_floor_ull and stdc_bit_ceil_ull now have the type unsigned long long. (**tested**, **upstream**; [#781](https://github.com/rysana-os/ftlc/issues/781)) `a054`

</details>

<details><summary><b>c/front-end</b> (5)</summary>

- In C, a later initializer without a designator for a member of a union now replaces an earlier one for an overlapping member. (**tested**) `c084`
- In C, a case label may use constant expressions with __int128 arithmetic or the real part of a complex constant. (**tested**, **upstream**; [#595](https://github.com/rysana-os/ftlc/issues/595) (probable)) `c085`
- In C, complex from <complex.h> is now a macro for _Complex, so that after #undef complex the word is an ordinary identifier. (**tested**, **upstream**; [#320](https://github.com/rysana-os/ftlc/issues/320)) `c086`
  - Note: Two readers saw the two halves: the definition of the macro, and the removed replacement of the word in the parser. <tgmath.h> has the same line in the source and was not tested.
- Constant expressions that combine __int128 or a wide _BitInt with _Float128 or _Float16 are now evaluated as floating-point operations. (**tested**) `c087`
  - Note: The reader's C++ test with __float128 gave the right result with both releases.
- In C, functions that use co_await, co_yield or co_return as ordinary names are no longer examined as possible coroutines. (*read*) `c088`
  - Note: The reader's tests compile and give the same result with both releases; the entry rests on the source.

</details>

<details><summary><b>codegen-wasm</b> (1)</summary>

- For WebAssembly, a vector value that is the constant zero is now translated; before, the compiler stopped with an internal error or wrote a wrong conversion. (*read*) `c103`
  - Note: Not run: the released compilers do not write WebAssembly.

</details>

<details><summary><b>codegen-x64</b> (6)</summary>

- File-scope assembly accepts the directive .end, which ends the assembly text. (**tested**; [#281](https://github.com/rysana-os/ftlc/issues/281)) `c091`
  - Note: GCC does not link the reader's test, because .end also ends the assembly of the rest of its file; Clang accepts it.
- Assembly can define a data object (.type name,@object) in the .text section, and C or C++ code can read it. (**tested**, **upstream**; [#207](https://github.com/rysana-os/ftlc/issues/207)) `c092`
- Code that assembly places in the .init section now runs at program start. (**tested**, **upstream**; [#206](https://github.com/rysana-os/ftlc/issues/206)) `c093`
  - Note: In the reader's test the code was accepted before but did not run; the example of [#206](https://github.com/rysana-os/ftlc/issues/206) was rejected with "directive 'call' is not supported by FTLC yet".
- A function pointer whose address assembly takes with lea and stores in a variable can now be called from C and C++ code. (**tested**; [#205](https://github.com/rysana-os/ftlc/issues/205)†) `c094`
  - Note: The example of [#205](https://github.com/rysana-os/ftlc/issues/205) also has the opposite direction, assembly that calls a function pointer passed by C. It ends with a segmentation fault with every release up to 0.5.7, where GCC and Clang build a program that exits 0; the maintainer's comment says that this part is open.
- An exception can now be caught when it passes through a function defined in file-scope assembly that calls back into C++ code. (**tested**) `c095`
  - Note: Before, the program went on after the call as if nothing had been thrown.
- The key under which generated machine code of a function is stored for reuse now includes two more properties: a case marked likely, and stack copies made for call arguments. (*read*) `c096`
  - Note: By the source, stored code of a function that differs only in these could be reused before; no program that shows it was tried.

</details>

<details><summary><b>diagnostics</b> (1)</summary>

- The warning about function pointers given to assembly that calls indirectly now also appears when the instruction is written in upper case. (**tested**) `c081`
  - Note: GCC and Clang have no such warning.

</details>

<details><summary><b>headers-and-os-names</b> (2)</summary>

- _IO, _IOR, _IOW, _IOWR and the _IOC_* macros are now also defined by <linux/ioctl.h>, <linux/input.h> and <linux/hidraw.h>, not only by <sys/ioctl.h>. (**tested**, **upstream**) `a002`
- The Linux headers the library provides can now be included with quotes, as in #include "linux/version.h", without a copy in the include path. (**tested**) `a003`

</details>

<details><summary><b>linker-and-objects</b> (2)</summary>

- When sources and an archive are given in one command, only the archive members that the program needs are linked; before, every member was linked, including its static constructors. (**tested**, **upstream**; [#158](https://github.com/rysana-os/ftlc/issues/158)) `c097`
  - Note: Second effect: an undefined variable is now also looked for in the members that were left out at first; a reader's test of that part shows no difference.
- A function that is declared but never defined is no longer an error when its address is taken only in code that is never used. (**tested**, **upstream**; [#377](https://github.com/rysana-os/ftlc/issues/377)) `c099`

</details>

<details><summary><b>optimizer</b> (5)</summary>

- A call to a function whose name merely contains setjmp can now be made a tail call, and [[clang::musttail]] on it no longer gives the warning "the function calls setjmp". (**tested**) `c106`
  - Note: A fixed list of names (setjmp, sigsetjmp, _setjmp, __sigsetjmp, vfork) now decides; for WebAssembly vfork is new in it.
- A loop that indexes a small local array through unsigned arithmetic that wraps around is no longer cut short. (**tested**) `c107`
- A count-down loop over a small local array whose start value is x - 1 is now unrolled only if that subtraction cannot wrap around. (*read*) `c108`
  - Note: The reader's tests show no difference; the entry rests on the source.
- When both arms of an if start with the same load and the condition itself has a side effect, the load is now placed after the condition instead of before it. (*read*) `c109`
  - Note: The reader's tests show no difference; the entry rests on the source.
- When a switch or if chain is turned into a lookup table, the default path is now kept separate only if the values that the following block takes from it are computed in the path itself. (*read*) `c110`
  - Note: The reader's tests show no difference; the source does not show whether the earlier result was wrong code or a compiler failure.

</details>

<details><summary><b>plugins</b> (4)</summary>

- A compiler plugin's attribute on a destructor is now attached to the destructor. (*read*) `c114`
  - Note: Not run: the release binaries have no plugin.
- In a file that uses attributes of a compiler plugin, attributes that give a function a name for the host, such as import and export names, now stay with the right function. (*read*) `c115`
  - Note: Not run: the release binaries have no plugin.
- A compiler plugin now also sees the parameters of a function that is only declared or whose body has not been parsed yet. (*read*) `c116`
  - Note: Not run: the release binaries have no plugin.
- The si plugin reports a unit whose nested exponents or products put a dimension outside the range of int; before, the number could wrap around. (*read*) `c117`
  - Note: Not run: it needs a compiler built with the plugins.

</details>

<details><summary><b>preprocessor</b> (6)</summary>

- In a macro body, a parameter inside __VA_OPT__( ... ) that is not itself next to ## is now macro-expanded, also when the whole group is pasted with ##. (**tested**; [#1288](https://github.com/rysana-os/ftlc/issues/1288)) `c020`
  - Note: The example of [#1288](https://github.com/rysana-os/ftlc/issues/1288) is rejected by GCC and Clang. FTLC up to 0.5.4 rejected it too, with "use of undeclared identifier '__VA_OPT__'"; from 0.5.5 on, 0.5.7 included, it is accepted and the program exits 1. The sources differ on the reason: the hand check in reviews.json says that releases up to 0.5.4 do not know __VA_OPT__ at all, while the reader's test and the 0.5.4 source show that 0.5.4 expands __VA_OPT__ and only a nested one was left as text. In one line of the reader's test 0.5.4, 0.5.5 and 0.5.7 print a stringified argument without a space that GCC and Clang print.
- A macro whose replacement ends in an unfinished call of another macro now takes the remaining arguments from the following text as written, over several such steps and across #if and #else lines. (**tested**) `c021`
  - Note: Second effect: # and ## in the completed call now see the arguments unexpanded, which changes the result of a built program in a reader's test. A missing closing parenthesis is now reported as "unterminated argument list invoking macro".
- A macro whose replacement begins with ( on a continuation line, in the column right after the name, is no longer taken for a function-like macro. (**tested**, **upstream**; [#250](https://github.com/rysana-os/ftlc/issues/250)) `c022`
- In C, the macros of <iso646.h> (and, or, not and the others) are defined from the #include on; before, they were in effect in the whole file. (**tested**) `c023`
- In C with _GNU_SOURCE, #undef strerror_r no longer changes strerror_r to the form that returns int. (**tested**) `c024`
- __has_builtin now returns 0 for __builtin_isfpclass and __builtin_assoc_barrier, which FTLC does not provide. (**tested**, **upstream**; [#592](https://github.com/rysana-os/ftlc/issues/592)) `c026`
  - Note: The sources differ on how: the maintainer's comment on [#592](https://github.com/rysana-os/ftlc/issues/592) says that __builtin_assoc_barrier is declared, matching __has_builtin; in the reader's test __has_builtin returns 0 for it with 0.5.5 and 0.5.7, and the 0.5.5 source names the builtin only in the list of those reported as absent. GCC provides only __builtin_assoc_barrier and Clang only __builtin_isfpclass.

</details>

<details><summary><b>several-files</b> (18)</summary>

- With several source files in one command, a function template or an out-of-line member definition that only another file has read is no longer considered in a file that has not read it. (**tested**; [#190](https://github.com/rysana-os/ftlc/issues/190), [#1083](https://github.com/rysana-os/ftlc/issues/1083), [#1040](https://github.com/rysana-os/ftlc/issues/1040), [#1087](https://github.com/rysana-os/ftlc/issues/1087)) `c001`
  - Note: Effect changed from unknown: the readers' tests show no difference, but the example of [#190](https://github.com/rysana-os/ftlc/issues/190) does. Three linked examples worked up to 0.5.4 and are rejected from 0.5.5 on. [#1083](https://github.com/rysana-os/ftlc/issues/1083) (two C++ files, a function template of a header that both include): built and exited 0 up to 0.5.4; 0.5.5 reports "no matching function for call to 'f(int)'"; as expected again from 0.5.7 on. [#1040](https://github.com/rysana-os/ftlc/issues/1040) (three C++ files, class template argument deduction with a constructor) and [#1087](https://github.com/rysana-os/ftlc/issues/1087) (two C++ files, a written deduction guide): built and exited 0 up to 0.5.4; 0.5.5 reports "cannot deduce template arguments"; as expected again from 0.5.6 on. Compiling the files with separate commands was not run for these examples. Two of the readers' tests differ from GCC and Clang with 0.5.4, 0.5.5 and 0.5.7 alike: a missing definition in one file is accepted (they report it at link time), and in the other a name declared after a header template is reported as undeclared.
- With several C++ files in one command, a function or function template that only another file declares no longer hides a class of the same name. (**tested**, **upstream**; [#321](https://github.com/rysana-os/ftlc/issues/321), [#1082](https://github.com/rysana-os/ftlc/issues/1082)) `c002`
  - Note: Effect changed from unknown: the reader's tests show no difference, the example of [#321](https://github.com/rysana-os/ftlc/issues/321) does. The example of [#1082](https://github.com/rysana-os/ftlc/issues/1082) (two C++ files and a C file whose header has an enumerator and a struct of the same name) built and exited 0 up to 0.5.4; 0.5.5 and 0.5.6 report "redefinition of 'name'"; it is as expected again from 0.5.7 on.
- With several C++ files in one command, class templates and namespaces that only another file declares no longer conflict with, or hide, names of the current file. (**tested**, **upstream**; [#372](https://github.com/rysana-os/ftlc/issues/372), [#706](https://github.com/rysana-os/ftlc/issues/706)) `c003`
  - Note: Effect changed from unknown: the reader's tests show no difference, both linked examples are rejected by 0.5.4 and accepted by 0.5.5.
- With several C++ files in one command, names from a header that an earlier file has already read are visible in a later file only after that file's own #include of the header. (**tested**, **upstream**; [#370](https://github.com/rysana-os/ftlc/issues/370)) `c004`
  - Note: The readers' tests show a changed result of a built program (a call before the #include, and a name that refers to another namespace); in the example of [#370](https://github.com/rysana-os/ftlc/issues/370) the earlier release rejected the program. One reader found no difference in three attempts: for a function and a class used before the #include, both releases accepted a use that GCC and Clang reject.
- With several C++ files in one command, argument-dependent lookup no longer finds a function that only another file declares. (**tested**, **upstream**; [#209](https://github.com/rysana-os/ftlc/issues/209)) `c005`
  - Note: Effect changed from unknown: the reader's tests show no difference, the example of [#209](https://github.com/rysana-os/ftlc/issues/209) is rejected by 0.5.4 and accepted by 0.5.5.
- With several files in one command, static functions and variables of a header are matched with the file that reads the header in more cases. (*read*, **upstream**; [#212](https://github.com/rysana-os/ftlc/issues/212) (probable), [#116](https://github.com/rysana-os/ftlc/issues/116) (probable)) `c006`
  - Note: The reader's tests show no difference. The examples of both issues are rejected by 0.5.4 ("call to 'f' is ambiguous") and accepted by 0.5.5. A later comment on [#116](https://github.com/rysana-os/ftlc/issues/116) reports that a call of the second overload and an operator are still ambiguous with 0.5.5; this was not run for this record.
- With several C++ files in one command, names from an unnamed namespace in a header are looked up only in the files that include that header. (*read*) `c007`
  - Note: The reader's tests show no difference between the two releases; the entry rests on the source.
- With several files in one command, a class or alias template is matched with an equal earlier declaration also when another file has declared a different template of that name in between. (*read*) `c008`
  - Note: The reader's tests show no difference between the two releases; the entry rests on the source.
- With several files in one command, an explicit specialization of a class template's member function that is only declared in one file now finds its definition in another. (**tested**, **upstream**; [#373](https://github.com/rysana-os/ftlc/issues/373), [#322](https://github.com/rysana-os/ftlc/issues/322), [#1789](https://github.com/rysana-os/ftlc/issues/1789)) `c010`
  - Note: The second visible effect, shown by the example of [#322](https://github.com/rysana-os/ftlc/issues/322), is that a member function of a class template is no longer instantiated in a file that sees only its declaration. Related: b033. The example of [#1789](https://github.com/rysana-os/ftlc/issues/1789), one C++ file and one C file, builds up to 0.5.4 and is rejected from 0.5.5 on with "'Input' does not name a type"; without the C file every release builds it.
- With several files in one command, a file may now declare an explicit specialization of a member function that an earlier file has already defined. (**tested**, **upstream**; [#287](https://github.com/rysana-os/ftlc/issues/287)) `c011`
- With several files in one command, a declared function template with a type parameter is no longer given the body of a same-named template with a value parameter. (**tested**, **upstream**; [#892](https://github.com/rysana-os/ftlc/issues/892)) `c012`
- With several files in one command, partial specializations with the same arguments but different constraints are kept apart. (**tested**, **upstream**; [#142](https://github.com/rysana-os/ftlc/issues/142)) `c013`
  - Note: In a single-file test both releases call a specialization complete that is only declared, unlike GCC and Clang; 0.5.7 does the same.
- With several C++ files in one command, member functions of class templates whose address appears only in an unevaluated operand, as in decltype(&A<int>::f), are no longer compiled. (**tested**, **upstream**; [#125](https://github.com/rysana-os/ftlc/issues/125)) `c014`
- With several C++ files in one command, a namespace alias on the last line of a header is now visible in a later file that includes the header. (**tested**, **upstream**; [#213](https://github.com/rysana-os/ftlc/issues/213)) `c015`
  - Note: Kind, effect and area changed from behaviour / unknown / diagnostics: the reader saw only the changed source position, and the example of [#213](https://github.com/rysana-os/ftlc/issues/213) shows what it decides. It is rejected by 0.5.4 ("use of undeclared identifier 'l'") and accepted by 0.5.5.
- The one-definition-rule warning no longer appears when two files differ only in the order of static and thread_local. (**tested**) `c016`
  - Note: A form with "static thread_local inline" still gave the warning with both releases.
- When C and C++ files are compiled in one command, a C file can access a struct member named template with . or ->. (**tested**, **upstream**; [#138](https://github.com/rysana-os/ftlc/issues/138)) `c017`
- When C and C++ files are compiled in one command, strerror_r in a C file now has the POSIX form that returns int without _GNU_SOURCE and the GNU form that returns char* with it. (**tested**, **upstream**; [#376](https://github.com/rysana-os/ftlc/issues/376), [#932](https://github.com/rysana-os/ftlc/issues/932)) `c018`
- When a source is compiled to an object or assembly file, explicit instantiations of overloaded function templates are now emitted, so that other files can use them. (**tested**, **upstream**; [#248](https://github.com/rysana-os/ftlc/issues/248)) `c019`
  - Note: For the member of a class template that is explicitly instantiated in a separately compiled file, a reader's test gives "is declared but never defined" with 0.5.4, 0.5.5 and 0.5.7; GCC and Clang build it.

</details>

## Now accepted or no longer warned about (2)

**driver-and-options**

- The options -fkeep-inline-dllexport and -fno-keep-inline-dllexport are accepted and have no effect. (**tested**; [#338](https://github.com/rysana-os/ftlc/issues/338)) `c104`
  - Note: GCC and Clang for Linux reject the option; it is a GCC option for Windows targets.
- For Windows, -lkernel32, -luser32, -lgdi32, -lwinspool, -lshell32, -lole32, -loleaut32, -luuid, -lcomdlg32 and -ladvapi32 are accepted instead of being reported as prebuilt libraries. (*read*; [#337](https://github.com/rysana-os/ftlc/issues/337)†) `c105`
  - Note: Not run: it needs the Windows target.

## Speed and memory (15)

**c++-library**

- std::find_end with random-access iterators now compares each candidate from its end, so that it can call the predicate far fewer times. (**tested**; [#526](https://github.com/rysana-os/ftlc/issues/526)†) `a066`
  - Note: Counted, not timed: 901 predicate calls instead of 90100 in the reader's test. libstdc++ makes 1000 there and libc++ 901, as the new release. For a sequence that differs in its first element the new order needs more calls. The maintainer names 0.5.7 for the rest of [#526](https://github.com/rysana-os/ftlc/issues/526).
- std::wstring_convert::from_bytes now starts with an output buffer of one element per input byte, so that the returned string holds less unused memory. (**tested**; [#504](https://github.com/rysana-os/ftlc/issues/504)†) `a083`
  - Note: The capacity is smaller than with libstdc++, which returns 3000 or more elements for 1000 input bytes; libc++ gives the same answer as the new release in the test. No time was measured for this record.
- Padding of wide-stream output (width() with text or numbers) is now handed to the stream buffer in blocks of up to 32 characters instead of one character at a time. (**tested**; [#502](https://github.com/rysana-os/ftlc/issues/502)†) `a098`
  - Note: Shown by counting the calls to a stream buffer, not timed. For text libstdc++ makes single-character calls; libc++ passes a block, as the new release. [#502](https://github.com/rysana-os/ftlc/issues/502) stays open.
- std::ranges::for_each and for_each_n now move the function object into the result; before they copied it. (**tested**, **upstream**; [#823](https://github.com/rysana-os/ftlc/issues/823), [#1097](https://github.com/rysana-os/ftlc/issues/1097)) `a111`
  - Note: The table still marks the example of [#823](https://github.com/rysana-os/ftlc/issues/823) as different, because for_each_n makes one move where libstdc++ makes two. In 0.5.5 the two functions accept a function object that can only be moved, unlike libstdc++ and libc++ according to [#1097](https://github.com/rysana-os/ftlc/issues/1097); in 0.5.7 the issue's first program gives the references' result.
- append of the wide and Unicode string classes now reserves the space once and copies the characters as a block instead of adding them one by one. (*read*; [#511](https://github.com/rysana-os/ftlc/issues/511)†) `a112`
  - Note: Read only; the reader's tests show no difference in results, and no time was measured for this record. [#511](https://github.com/rysana-os/ftlc/issues/511) stays open.
- std::stoi, stol, stoll, stoul and stoull for std::wstring now convert only the leading part that can be a number to narrow characters instead of the whole string. (*read*; [#503](https://github.com/rysana-os/ftlc/issues/503)†) `a113`
  - Note: Read only; no time was measured for this record. [#503](https://github.com/rysana-os/ftlc/issues/503) stays open.
- std::mutex::lock and unlock no longer use atomic operations while the program has not started a second thread. (*read*; [#435](https://github.com/rysana-os/ftlc/issues/435)†) `a114`
  - Note: Read only; no time was measured for this record.
- Arithmetic on temporary std::valarray objects now reuses their storage, so that an expression such as a + b * c - a makes one allocation instead of three. (**tested**; [#1055](https://github.com/rysana-os/ftlc/issues/1055), [#350](https://github.com/rysana-os/ftlc/issues/350)† (probable)) `a116`
  - Note: Counted, not timed. In the case of [#1055](https://github.com/rysana-os/ftlc/issues/1055) the new release, also 0.5.7, differs from libstdc++ and libc++: a named valarray passed with std::move to an arithmetic operator is empty afterwards. The other programs of [#1055](https://github.com/rysana-os/ftlc/issues/1055) do not change at this release.
- A namespace of the built-in C++ library that is loaded only when certain words occur in the program can now be left out as a whole when they do not. (*read*) `a119`
  - Note: Read only; no time was measured.

**c++/overload-and-lookup**

- The search for a declaration's sequence number first tries the range found last time. (*read*) `b076`

**c-library**

- erfc(double) uses a shorter formula for arguments between 2^-60 and 1/32 in magnitude; a small number of results differ from before in the last bit. (**tested**; [#429](https://github.com/rysana-os/ftlc/issues/429)†) `a042`
  - Note: Kind changed from behaviour to speed and effect from wrong-code to speed after the issue; no time was measured for this record. The new release differs from glibc in the last bit for 9 of 4,096,000 arguments tried, where 0.5.4 gave glibc's result; 0.5.7 is as 0.5.5. According to the reader the new values are within 0.50001 units in the last place. [#429](https://github.com/rysana-os/ftlc/issues/429) stays open.
- getauxval no longer searches past the whole environment on each call; the place of the auxiliary vector is remembered after the first call. (*read*, **upstream**; [#508](https://github.com/rysana-os/ftlc/issues/508)) `a049`
  - Note: Read only; no time was measured for this record.

**optimizer**

- Loops that store ints under a condition read from an array of bytes or shorts are now vectorized. (*read*, **upstream**; [#71](https://github.com/rysana-os/ftlc/issues/71)) `c111`
  - Note: Seen in the generated assembly; not timed for this record. The maintainer's comment on [#71](https://github.com/rysana-os/ftlc/issues/71) gives instruction counts.
- Loops that store the low 32 bits of a 64-bit operation on a running value and a value from outside the loop are now vectorized. (*read*) `c112`
  - Note: Seen in the generated assembly; not timed.

**preprocessor**

- The search for #include files uses fewer path look-ups, and with several include folders the headers of many #include lines are looked up in parallel. (*read*) `c027`
  - Note: Not timed. Folders are kept open only where O_PATH exists (Linux).

## Changes whose effect could not be told (2)

**c++/constant-evaluation**

- In compile-time evaluation, a variable of more than 256 bytes that a `switch` jumps past is now set up like a smaller one. (*read*) `b098`

**several-files**

- With several C++ files in one command, whether an implicitly declared virtual function of a class, such as its destructor, is generated for a file is decided by where the class is defined. (*read*) `c009`
  - Note: The reader's tests show no difference between the two releases; the entry rests on the source.

## Internal (10)

<details><summary><b>build-and-release</b> (4)</summary>

- The tables of powers of ten and five used for printing and reading floating-point numbers are now generated when the compiler is built instead of being stored in the source, with the same values. (*read*) `c120`
  - Note: A reader's re-implementation of the generator gives the same 617 and 651 pairs as the 0.5.4 source. One entry also covers two container helpers and a prefetch record in static storage, without a visible effect.
- The training programs that are compiled during a release build now share two header files; the programs themselves are unchanged. (*read*) `c121`
- A function that classifies a struct for the System V calling convention is added; nothing in the source at this tag calls it. (*read*) `c122`
- The version number is now 0.5.5. (*read*) `c123`

</details>

<details><summary><b>c++-library</b> (1)</summary>

- Internal: std::filesystem::read_symlink reads the link with a buffer that grows as needed instead of a fixed one of 4096 bytes. (*read*) `a091`
  - Note: Linux limits a link's target to 4095 bytes, so no difference is expected there.

</details>

<details><summary><b>optimizer</b> (1)</summary>

- Two code changes in the optimizer without a visible effect: an early return in a constant analysis and a written-out evaluation order in the lowering of high multiplications. (*read*) `c113`
  - Note: For the second one, the order of the generated instructions may differ between builds of FTLC made with different host compilers.

</details>

<details><summary><b>other</b> (3)</summary>

- Internal: the version header is included in the preprocessor, and the table of functions by id is handed to the code generator. (*read*) `c124`
  - Note: The uses are in the changes about the version macros and about functions that are declared but never defined.
- Internal: initialized fields of a helper object and a shorter path for loading one-byte values in compile-time evaluation. (*read*) `c125`
- Blank lines in two places; no visible effect. (*read*) `c126`

</details>

<details><summary><b>preprocessor</b> (1)</summary>

- Internal changes in the preprocessor: a larger index for the table of header constants, a shortcut for files without a linux/ header, and one shared symbol for __VA_OPT__. (*read*) `c028`

</details>

## Issues linked by their text alone (21)

† These issues are linked to a change because their text names the construct and the function that the change touches.
No run made for this record shows that the change settles the report, and upstream does not name the release for them.
Open at the time of the snapshot: [#72](https://github.com/rysana-os/ftlc/issues/72) (`b028`), [#205](https://github.com/rysana-os/ftlc/issues/205) (`c094`), [#277](https://github.com/rysana-os/ftlc/issues/277) (`c079`), [#337](https://github.com/rysana-os/ftlc/issues/337) (`c105`), [#345](https://github.com/rysana-os/ftlc/issues/345) (`c098`), [#350](https://github.com/rysana-os/ftlc/issues/350) (`a116`), [#363](https://github.com/rysana-os/ftlc/issues/363) (`c102`), [#429](https://github.com/rysana-os/ftlc/issues/429) (`a042`), [#502](https://github.com/rysana-os/ftlc/issues/502) (`a098`), [#503](https://github.com/rysana-os/ftlc/issues/503) (`a113`), [#511](https://github.com/rysana-os/ftlc/issues/511) (`a112`), [#549](https://github.com/rysana-os/ftlc/issues/549) (`a118`).

Closed: [#280](https://github.com/rysana-os/ftlc/issues/280) (`a018`), [#283](https://github.com/rysana-os/ftlc/issues/283) (`a001`), [#374](https://github.com/rysana-os/ftlc/issues/374) (`b028`), [#374](https://github.com/rysana-os/ftlc/issues/374) (`b029`), [#435](https://github.com/rysana-os/ftlc/issues/435) (`a114`), [#504](https://github.com/rysana-os/ftlc/issues/504) (`a083`), [#526](https://github.com/rysana-os/ftlc/issues/526) (`a066`), [#872](https://github.com/rysana-os/ftlc/issues/872) (`a009`), [#872](https://github.com/rysana-os/ftlc/issues/872) (`a021`), [#875](https://github.com/rysana-os/ftlc/issues/875) (`a010`), [#940](https://github.com/rysana-os/ftlc/issues/940) (`a004`), [#940](https://github.com/rysana-os/ftlc/issues/940) (`a015`).

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.5 on (203):** [#27](https://github.com/rysana-os/ftlc/issues/27), [#38](https://github.com/rysana-os/ftlc/issues/38), [#47](https://github.com/rysana-os/ftlc/issues/47), [#51](https://github.com/rysana-os/ftlc/issues/51), [#89](https://github.com/rysana-os/ftlc/issues/89), [#101](https://github.com/rysana-os/ftlc/issues/101), [#102](https://github.com/rysana-os/ftlc/issues/102), [#103](https://github.com/rysana-os/ftlc/issues/103), [#116](https://github.com/rysana-os/ftlc/issues/116), [#117](https://github.com/rysana-os/ftlc/issues/117), [#118](https://github.com/rysana-os/ftlc/issues/118)\*, [#119](https://github.com/rysana-os/ftlc/issues/119)\*, [#125](https://github.com/rysana-os/ftlc/issues/125), [#129](https://github.com/rysana-os/ftlc/issues/129), [#138](https://github.com/rysana-os/ftlc/issues/138), [#142](https://github.com/rysana-os/ftlc/issues/142), [#154](https://github.com/rysana-os/ftlc/issues/154), [#158](https://github.com/rysana-os/ftlc/issues/158), [#159](https://github.com/rysana-os/ftlc/issues/159)\*, [#161](https://github.com/rysana-os/ftlc/issues/161)\*, [#162](https://github.com/rysana-os/ftlc/issues/162), [#163](https://github.com/rysana-os/ftlc/issues/163), [#173](https://github.com/rysana-os/ftlc/issues/173), [#183](https://github.com/rysana-os/ftlc/issues/183), [#190](https://github.com/rysana-os/ftlc/issues/190), [#193](https://github.com/rysana-os/ftlc/issues/193), [#197](https://github.com/rysana-os/ftlc/issues/197), [#198](https://github.com/rysana-os/ftlc/issues/198), [#200](https://github.com/rysana-os/ftlc/issues/200), [#202](https://github.com/rysana-os/ftlc/issues/202), [#204](https://github.com/rysana-os/ftlc/issues/204), [#206](https://github.com/rysana-os/ftlc/issues/206), [#207](https://github.com/rysana-os/ftlc/issues/207), [#209](https://github.com/rysana-os/ftlc/issues/209), [#212](https://github.com/rysana-os/ftlc/issues/212), [#213](https://github.com/rysana-os/ftlc/issues/213), [#216](https://github.com/rysana-os/ftlc/issues/216), [#219](https://github.com/rysana-os/ftlc/issues/219), [#221](https://github.com/rysana-os/ftlc/issues/221), [#238](https://github.com/rysana-os/ftlc/issues/238), [#239](https://github.com/rysana-os/ftlc/issues/239), [#240](https://github.com/rysana-os/ftlc/issues/240), [#241](https://github.com/rysana-os/ftlc/issues/241), [#242](https://github.com/rysana-os/ftlc/issues/242), [#243](https://github.com/rysana-os/ftlc/issues/243), [#246](https://github.com/rysana-os/ftlc/issues/246), [#248](https://github.com/rysana-os/ftlc/issues/248), [#250](https://github.com/rysana-os/ftlc/issues/250), [#251](https://github.com/rysana-os/ftlc/issues/251), [#255](https://github.com/rysana-os/ftlc/issues/255), [#256](https://github.com/rysana-os/ftlc/issues/256), [#257](https://github.com/rysana-os/ftlc/issues/257), [#259](https://github.com/rysana-os/ftlc/issues/259), [#260](https://github.com/rysana-os/ftlc/issues/260), [#261](https://github.com/rysana-os/ftlc/issues/261), [#262](https://github.com/rysana-os/ftlc/issues/262), [#263](https://github.com/rysana-os/ftlc/issues/263), [#264](https://github.com/rysana-os/ftlc/issues/264), [#265](https://github.com/rysana-os/ftlc/issues/265), [#267](https://github.com/rysana-os/ftlc/issues/267), [#268](https://github.com/rysana-os/ftlc/issues/268), [#269](https://github.com/rysana-os/ftlc/issues/269), [#270](https://github.com/rysana-os/ftlc/issues/270), [#271](https://github.com/rysana-os/ftlc/issues/271), [#272](https://github.com/rysana-os/ftlc/issues/272), [#273](https://github.com/rysana-os/ftlc/issues/273), [#279](https://github.com/rysana-os/ftlc/issues/279), [#281](https://github.com/rysana-os/ftlc/issues/281), [#284](https://github.com/rysana-os/ftlc/issues/284), [#286](https://github.com/rysana-os/ftlc/issues/286), [#287](https://github.com/rysana-os/ftlc/issues/287), [#289](https://github.com/rysana-os/ftlc/issues/289), [#290](https://github.com/rysana-os/ftlc/issues/290), [#291](https://github.com/rysana-os/ftlc/issues/291), [#292](https://github.com/rysana-os/ftlc/issues/292), [#293](https://github.com/rysana-os/ftlc/issues/293), [#296](https://github.com/rysana-os/ftlc/issues/296), [#298](https://github.com/rysana-os/ftlc/issues/298)\*, [#304](https://github.com/rysana-os/ftlc/issues/304), [#310](https://github.com/rysana-os/ftlc/issues/310), [#320](https://github.com/rysana-os/ftlc/issues/320), [#321](https://github.com/rysana-os/ftlc/issues/321), [#322](https://github.com/rysana-os/ftlc/issues/322), [#326](https://github.com/rysana-os/ftlc/issues/326), [#327](https://github.com/rysana-os/ftlc/issues/327), [#328](https://github.com/rysana-os/ftlc/issues/328), [#332](https://github.com/rysana-os/ftlc/issues/332), [#335](https://github.com/rysana-os/ftlc/issues/335), [#338](https://github.com/rysana-os/ftlc/issues/338), [#340](https://github.com/rysana-os/ftlc/issues/340), [#341](https://github.com/rysana-os/ftlc/issues/341), [#342](https://github.com/rysana-os/ftlc/issues/342), [#343](https://github.com/rysana-os/ftlc/issues/343), [#344](https://github.com/rysana-os/ftlc/issues/344), [#349](https://github.com/rysana-os/ftlc/issues/349), [#354](https://github.com/rysana-os/ftlc/issues/354), [#355](https://github.com/rysana-os/ftlc/issues/355), [#359](https://github.com/rysana-os/ftlc/issues/359), [#360](https://github.com/rysana-os/ftlc/issues/360), [#366](https://github.com/rysana-os/ftlc/issues/366), [#370](https://github.com/rysana-os/ftlc/issues/370), [#372](https://github.com/rysana-os/ftlc/issues/372), [#373](https://github.com/rysana-os/ftlc/issues/373), [#376](https://github.com/rysana-os/ftlc/issues/376), [#377](https://github.com/rysana-os/ftlc/issues/377), [#383](https://github.com/rysana-os/ftlc/issues/383), [#387](https://github.com/rysana-os/ftlc/issues/387), [#395](https://github.com/rysana-os/ftlc/issues/395), [#396](https://github.com/rysana-os/ftlc/issues/396), [#397](https://github.com/rysana-os/ftlc/issues/397), [#399](https://github.com/rysana-os/ftlc/issues/399), [#400](https://github.com/rysana-os/ftlc/issues/400), [#402](https://github.com/rysana-os/ftlc/issues/402), [#409](https://github.com/rysana-os/ftlc/issues/409)\*, [#412](https://github.com/rysana-os/ftlc/issues/412), [#414](https://github.com/rysana-os/ftlc/issues/414), [#415](https://github.com/rysana-os/ftlc/issues/415), [#416](https://github.com/rysana-os/ftlc/issues/416), [#417](https://github.com/rysana-os/ftlc/issues/417), [#418](https://github.com/rysana-os/ftlc/issues/418), [#444](https://github.com/rysana-os/ftlc/issues/444), [#446](https://github.com/rysana-os/ftlc/issues/446), [#448](https://github.com/rysana-os/ftlc/issues/448), [#457](https://github.com/rysana-os/ftlc/issues/457), [#458](https://github.com/rysana-os/ftlc/issues/458), [#459](https://github.com/rysana-os/ftlc/issues/459), [#460](https://github.com/rysana-os/ftlc/issues/460), [#461](https://github.com/rysana-os/ftlc/issues/461), [#478](https://github.com/rysana-os/ftlc/issues/478), [#479](https://github.com/rysana-os/ftlc/issues/479), [#480](https://github.com/rysana-os/ftlc/issues/480), [#577](https://github.com/rysana-os/ftlc/issues/577), [#579](https://github.com/rysana-os/ftlc/issues/579), [#580](https://github.com/rysana-os/ftlc/issues/580), [#592](https://github.com/rysana-os/ftlc/issues/592), [#595](https://github.com/rysana-os/ftlc/issues/595), [#634](https://github.com/rysana-os/ftlc/issues/634), [#636](https://github.com/rysana-os/ftlc/issues/636), [#638](https://github.com/rysana-os/ftlc/issues/638), [#639](https://github.com/rysana-os/ftlc/issues/639), [#640](https://github.com/rysana-os/ftlc/issues/640), [#641](https://github.com/rysana-os/ftlc/issues/641), [#642](https://github.com/rysana-os/ftlc/issues/642), [#644](https://github.com/rysana-os/ftlc/issues/644), [#645](https://github.com/rysana-os/ftlc/issues/645), [#646](https://github.com/rysana-os/ftlc/issues/646), [#649](https://github.com/rysana-os/ftlc/issues/649), [#651](https://github.com/rysana-os/ftlc/issues/651), [#652](https://github.com/rysana-os/ftlc/issues/652), [#653](https://github.com/rysana-os/ftlc/issues/653), [#657](https://github.com/rysana-os/ftlc/issues/657), [#678](https://github.com/rysana-os/ftlc/issues/678), [#684](https://github.com/rysana-os/ftlc/issues/684), [#689](https://github.com/rysana-os/ftlc/issues/689), [#690](https://github.com/rysana-os/ftlc/issues/690), [#706](https://github.com/rysana-os/ftlc/issues/706), [#730](https://github.com/rysana-os/ftlc/issues/730), [#737](https://github.com/rysana-os/ftlc/issues/737), [#738](https://github.com/rysana-os/ftlc/issues/738), [#746](https://github.com/rysana-os/ftlc/issues/746), [#748](https://github.com/rysana-os/ftlc/issues/748), [#749](https://github.com/rysana-os/ftlc/issues/749), [#757](https://github.com/rysana-os/ftlc/issues/757), [#758](https://github.com/rysana-os/ftlc/issues/758), [#759](https://github.com/rysana-os/ftlc/issues/759), [#762](https://github.com/rysana-os/ftlc/issues/762), [#769](https://github.com/rysana-os/ftlc/issues/769), [#770](https://github.com/rysana-os/ftlc/issues/770), [#771](https://github.com/rysana-os/ftlc/issues/771), [#772](https://github.com/rysana-os/ftlc/issues/772), [#781](https://github.com/rysana-os/ftlc/issues/781), [#784](https://github.com/rysana-os/ftlc/issues/784), [#785](https://github.com/rysana-os/ftlc/issues/785), [#786](https://github.com/rysana-os/ftlc/issues/786), [#787](https://github.com/rysana-os/ftlc/issues/787), [#792](https://github.com/rysana-os/ftlc/issues/792), [#813](https://github.com/rysana-os/ftlc/issues/813), [#815](https://github.com/rysana-os/ftlc/issues/815), [#818](https://github.com/rysana-os/ftlc/issues/818), [#821](https://github.com/rysana-os/ftlc/issues/821), [#824](https://github.com/rysana-os/ftlc/issues/824), [#836](https://github.com/rysana-os/ftlc/issues/836), [#837](https://github.com/rysana-os/ftlc/issues/837), [#838](https://github.com/rysana-os/ftlc/issues/838), [#840](https://github.com/rysana-os/ftlc/issues/840), [#841](https://github.com/rysana-os/ftlc/issues/841), [#843](https://github.com/rysana-os/ftlc/issues/843), [#846](https://github.com/rysana-os/ftlc/issues/846), [#847](https://github.com/rysana-os/ftlc/issues/847), [#849](https://github.com/rysana-os/ftlc/issues/849), [#852](https://github.com/rysana-os/ftlc/issues/852), [#856](https://github.com/rysana-os/ftlc/issues/856), [#857](https://github.com/rysana-os/ftlc/issues/857), [#858](https://github.com/rysana-os/ftlc/issues/858), [#859](https://github.com/rysana-os/ftlc/issues/859), [#877](https://github.com/rysana-os/ftlc/issues/877), [#887](https://github.com/rysana-os/ftlc/issues/887), [#891](https://github.com/rysana-os/ftlc/issues/891), [#892](https://github.com/rysana-os/ftlc/issues/892), [#932](https://github.com/rysana-os/ftlc/issues/932), [#938](https://github.com/rysana-os/ftlc/issues/938), [#984](https://github.com/rysana-os/ftlc/issues/984), [#989](https://github.com/rysana-os/ftlc/issues/989)

\* no change above could be connected with it.

**Worked before and differ from 0.5.5 on (9), each read by hand:**

- [#1040](https://github.com/rysana-os/ftlc/issues/1040). As expected again from 0.5.6. Only 0.5.5 shows the reported error; all other releases build the three files and exit 0. The reporter's comment says the same for 0.5.6 and 0.5.7. The issue is open. Change: `c001`.
- [#1079](https://github.com/rysana-os/ftlc/issues/1079). As expected again from 0.5.7. 0.5.5 and 0.5.6 print '0 0 0' for the first input; releases up to 0.5.4 and 0.5.7 print '1 1 0', as gcc and clang do. Upstream's notes for 0.5.7 name the issue. The report does not say that earlier releases were different; the measurement adds that. Change: `a095`.
- [#1082](https://github.com/rysana-os/ftlc/issues/1082). As expected again from 0.5.7. 0.5.5 and 0.5.6 show the reported error; releases up to 0.5.4 and 0.5.7 build the example and exit 0. A comment confirms the error on 0.5.6; upstream's notes for 0.5.7 name the issue. Change: `c002`.
- [#1083](https://github.com/rysana-os/ftlc/issues/1083). As expected again from 0.5.7. 0.5.5 and 0.5.6 show the reported error; releases up to 0.5.4 and 0.5.7 build the example and exit 0. Upstream's notes for 0.5.7 name the issue. The issue is open. Change: `c001`.
- [#1085](https://github.com/rysana-os/ftlc/issues/1085). As expected again from 0.5.7. The program exits 1 on 0.5.5 and 0.5.6 and 0 on all other releases, as with gcc and clang. Upstream's notes for 0.5.7 name the issue. The issue is open. Change: `b014`.
- [#1087](https://github.com/rysana-os/ftlc/issues/1087). As expected again from 0.5.6. Only 0.5.5 shows the reported error for the example in the report; the reporter's later comment says the same for 0.5.6. That comment adds a second example about 0.5.6 (the deduced type depends on the order of the files), which was not run here; upstream's notes name the issue at 0.5.7. Change: `c001`.
- [#1474](https://github.com/rysana-os/ftlc/issues/1474). As expected again from 0.5.7. 0.5.5 and 0.5.6 print '0 0'; releases up to 0.5.4 and 0.5.7 print '1 1', as gcc and clang do. The same behaviour is reported in [#1079](https://github.com/rysana-os/ftlc/issues/1079), which upstream's notes for 0.5.7 name. The issue is open. Change: `a095`.
- [#1567](https://github.com/rysana-os/ftlc/issues/1567). Still differs on 0.5.9. With -fhardened the example prints 1 up to 0.5.4 and aborts with 'index out of range' from 0.5.5 to 0.5.7. The report was made on 0.5.6. Only gcc serves as reference here; clang does not take the option. Change: `a055`.
- [#1789](https://github.com/rysana-os/ftlc/issues/1789). Still differs on 0.5.9. Reported for arm64 macOS, and x64-linux shows the same. The command without the C file works on all 17 releases; the one with the added C file works up to 0.5.4 and fails from 0.5.5 to 0.5.9 with the reported "'Input' does not name a type". The report names the same releases, 0.5.4 as good and 0.5.5 as the first that fails. Change: `c010`.

Not counted: [#1288](https://github.com/rysana-os/ftlc/issues/1288), [#1326](https://github.com/rysana-os/ftlc/issues/1326), [#1582](https://github.com/rysana-os/ftlc/issues/1582), where the table shows a change that the hand check found to be something else (see `data/reviews.json`).

<details><summary>Issues connected with this release that no change above could be linked to (13)</summary>

- [#118](https://github.com/rysana-os/ftlc/issues/118): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#119](https://github.com/rysana-os/ftlc/issues/119): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#159](https://github.com/rysana-os/ftlc/issues/159): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#161](https://github.com/rysana-os/ftlc/issues/161): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#258](https://github.com/rysana-os/ftlc/issues/258): The maintainer writes that it no longer reproduces as of 0.5.5; the example gives the same result on 0.5.4 and 0.5.5, and no reader's entry could be connected with it.
- [#298](https://github.com/rysana-os/ftlc/issues/298): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#339](https://github.com/rysana-os/ftlc/issues/339): The maintainer names 0.5.5 for a change to docs/build.md, which now says that every build command on arm64 Linux needs -fsigned-char; the compiler's source is not concerned.
- [#409](https://github.com/rysana-os/ftlc/issues/409): The example changes at this release, and the maintainer names it; no reader's entry could be connected with it, so the change behind it is not among those above.
- [#441](https://github.com/rysana-os/ftlc/issues/441): A report about speed, for which the maintainer names 0.5.5; nothing was timed for this record, and no reader's entry could be connected with it.
- [#467](https://github.com/rysana-os/ftlc/issues/467): A report about speed; the maintainer writes that it no longer reproduces as of 0.5.5. Nothing was timed for this record.
- [#806](https://github.com/rysana-os/ftlc/issues/806): The maintainer writes that it no longer reproduces as of 0.5.5; the example gives the same result on 0.5.4 and 0.5.5, and no reader's entry could be connected with it.
- [#898](https://github.com/rysana-os/ftlc/issues/898): A report about arm64 run time; the example prints times, which vary from run to run.
- [#929](https://github.com/rysana-os/ftlc/issues/929): A report about arm64 run time; the example prints times, which vary from run to run.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.5), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.5), [difference to 0.5.4](https://github.com/rysana-os/ftlc/compare/0.5.4...0.5.5).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.5/`](../../readings/0.5.5/) (the readers' entries and tests).
