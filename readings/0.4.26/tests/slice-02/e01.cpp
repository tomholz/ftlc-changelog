#include <cstdio>
#include <type_traits>
struct In { char c[40]; };
enum Mode { Outer = 9 };
struct S {
    static struct In { int a; } x;
    mutable enum Mode { Off, On } m = On;
};
S::In S::x = {5};
int main() {
    S s;
    printf("%zu %d %d %d\n", sizeof(S::In), S::x.a, (int)std::is_same_v<S::Mode, ::Mode>, (int)S::On + (int)s.m);
}
