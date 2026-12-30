#include <cstdio>
namespace ns { template <class T> struct A { template <class U> struct B { int x = 4; int f() { return x; } }; struct C { int y = 6; }; }; }
int main() {
    int (ns::A<int>::B<char>::*pm) = &ns::A<int>::B<char>::x;
    int (ns::A<int>::C::*pc) = &ns::A<int>::C::y;
    int (ns::A<int>::B<char>::*pf)() = &ns::A<int>::B<char>::f;
    ns::A<int>::B<char> b; ns::A<int>::C c;
    std::printf("%d %d %d\n", b.*pm, c.*pc, (b.*pf)());
}
