#include <cstdio>
struct S {
    template <class T> int f(T) { return 1; }
    template <> int f<int>(int) { return 2; }
};
int main() { S s; std::printf("%d %d\n", s.f('a'), s.f(3)); }
