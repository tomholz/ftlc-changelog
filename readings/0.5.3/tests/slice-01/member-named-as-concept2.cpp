#include <cstdio>
template <class T> concept ready = true;
struct S {
    template <class T> static int ready(T t) { return sizeof(T) + t; }
    int go() { ready<char>(3); int r = ready<char>(4); return r + ready<short>(1); }
};
int main() { std::printf("%d\n", S().go()); }
