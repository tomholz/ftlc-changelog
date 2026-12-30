#include <cstdio>
template <int N> struct K { static constexpr int n = N; };
struct M { using type = char; };
template <class T> auto f(T) -> K<sizeof(typename T::type() + 1)> { return {}; }
template <class T> K<int(typename T::type()) + 2> g(T) { return {}; }
int main() { std::printf("%d %d\n", f(M()).n, g(M()).n); }
