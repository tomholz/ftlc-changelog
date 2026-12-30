#include <cstdio>
template <int N> struct K { static constexpr int n = N; };
struct M { struct P { int a[2] = {3, 4}; constexpr const int* p() const { return a; } }; };
template <class T> K<sizeof(*typename T::P().p())> f(T) { return {}; }
template <class T> K<sizeof(typename T::P().a[1])> g(T) { return {}; }
int main() { std::printf("%d %d\n", f(M()).n, g(M()).n); }
