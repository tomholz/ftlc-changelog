#include <cstdio>
template <class T, unsigned long N> constexpr int len(const T (&)[N]) { return (int)N; }
template <int N> struct Int { static constexpr int value = N; };
template <class T> struct U { using type = Int<len(T::arr)>; static constexpr int v = Int<len(T::arr)>::value; };
struct K { static constexpr int arr[5] = {}; };
int main() { std::printf("%d %d\n", U<K>::type::value, U<K>::v); }
