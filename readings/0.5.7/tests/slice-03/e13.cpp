#include <cstdio>
struct P { int a, b; constexpr P(int x) : a(x), b(x + 1) {} };
template <class T> struct S {
    static inline int constinit n = 5;
    static inline P constinit p = P(6);
    static constinit inline P q{8};
    static constinit inline int arr[2] = {1, 2};
};
int main() {
    S<int>::n += 1; S<int>::p.a += 2; S<int>::q.b = 1; S<int>::arr[1] = 9;
    std::printf("%d %d %d %d\n", S<int>::n, S<int>::p.a, S<int>::q.b, S<int>::arr[1]);
}
