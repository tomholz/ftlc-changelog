#include <cstdio>
template <class T> struct make { make(int) {} };
struct S {
    int calls = 0, v = 4;
    template <class T> void make(T x) { calls += int(x); }
    int run() { make<int>(v); return calls; }
};
int main() { std::printf("%d\n", S().run()); }
