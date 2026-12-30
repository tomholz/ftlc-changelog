#include <cstdio>
template <class T> struct A { using type = T; static int f() { return sizeof(T); } struct In { int k = 3; }; };
struct S { struct In { int k = 4; In() {} In(int a) : k(a) {} }; };
int main() { S::S::In i; S::S::In j(6); int n = S::S::In(7).k; printf("%d %d %d\n", i.k, j.k, n); }
