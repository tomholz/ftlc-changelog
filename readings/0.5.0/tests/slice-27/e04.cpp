// A template template parameter whose own parameter is a pack of templates, used with qualified names and in a pattern.
#include <cstdio>
namespace n { template <class...> struct list {}; }
template <class T> struct one {};
template <template <class...> class... Ts> struct count { static constexpr int value = sizeof...(Ts); };
template <template <template <class...> class...> class TT> struct use { static constexpr int value = TT<n::list, one>::value; };
template <class T> struct match { static constexpr int value = 0; };
template <template <template <class...> class...> class TT, template <class...> class A, template <class...> class... R>
struct match<TT<A, R...>> { static constexpr int value = 1 + sizeof...(R); };
int main() { std::printf("%d %d %d\n", use<count>::value, match<count<n::list, one, one>>::value, match<int>::value); }
