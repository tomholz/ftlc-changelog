#include <cstdio>
template <int K> struct Q { static int g(int a) { extern int q_var; return a + K; } static constexpr int k = K; };
template <class T> constexpr int cnt() { int g = 1; struct L { int z; }; return g + sizeof(T); }
namespace N { struct R { int v; }; R make(int (&)[cnt<int>()]); struct C { static int f(char (*)[cnt<char>()], int); }; }
N::R N::make(int (&a)[cnt<int>()]) { return R{a[0]}; }
int N::C::f(char (*)[cnt<char>()], int x) { return x; }
int main() { int a[5] = {6}; char b[2]; std::printf("%d %d\n", N::make(a).v, N::C::f(&b, 3)); }
