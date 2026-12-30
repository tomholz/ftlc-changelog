#include <cstdio>
template <class T> struct Outer { struct Inner { virtual int go() { return T(1).missing(); } int plain() { return 4; } }; };
int b();
int use(Outer<int>::Inner* p) { return p ? p->plain() : 1; }
int main() { printf("%d %d\n", use(nullptr), b()); }
