#include <cstdio>
namespace n { struct T { int v; }; template <class X> struct U { struct V { int v; }; using A = int[2]; }; }
int f(int (&(*p)())[2]) { return p()[0]; }
template <class X> int g() {
    typename n::U<X>::V a[2] = {{1}, {2}};
    n::U<int>::V b[2] = {{3}, {4}};
    n::U<int>::V *p = b;
    n::U<int>::V *&r = p;
    ++r;
    n::U<int>::V (&ar)[2] = b;
    return a[0].v + p->v * 10 + ar[0].v * 100;
}
int main() {
    n::U<int>::V b[2] = {{3}, {4}};
    n::U<int>::V *p = b;
    n::U<int>::V *&r = p;
    ++r;
    n::U<int>::V *&&rr = b + 0;
    n::U<int>::V (&ar)[2] = b;
    std::printf("%d %d %d %d\n", p->v, rr->v, ar[0].v, g<int>());
}
