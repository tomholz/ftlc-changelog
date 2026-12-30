#include <cstdio>
template <class T> concept small = sizeof(T) < 4;
template <class T> concept ready = true;
struct S {
    int go() { if (small(3)) return ready() ? 5 : 6; return 7; }
    bool small(int x) { return x < 4; }
    static bool ready() { return true; }
};
int main() { std::printf("%d\n", S().go()); }
