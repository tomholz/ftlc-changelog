#include <cstdio>
template <class T> struct Outer {
    struct Base;
    struct Derived : Base { int d = 2; };
    struct Base { T b = 40; };
};
int main() { Outer<int>::Derived x; std::printf("%d\n", x.b + x.d); }
