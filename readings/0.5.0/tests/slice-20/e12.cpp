#include <cstdio>
template <class T> struct Out {
    struct A;
    struct B : A { int b = 2; };
    struct A { int a = 1; };
};
int main() { Out<int>::B x; std::printf("%d\n", x.a + x.b); }
