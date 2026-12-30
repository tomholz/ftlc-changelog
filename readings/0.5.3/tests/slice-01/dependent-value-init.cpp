#include <cstdio>
template <int N> struct Arr { static constexpr int n = N; };
template <class T> struct S {
    static constexpr int k = sizeof(T() + 1);
    Arr<int(T()) + 3> a;
};
template <class T, int = int(T()) + 1> int g(T) { return 1; }
int main() { S<char> s; std::printf("%d %d %d\n", s.k, s.a.n, g(2)); }
