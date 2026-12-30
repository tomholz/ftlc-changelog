// A default argument added by the out-of-class definition of a constructor, after a first use of the class.
#include <cstdio>
struct S { int v; S(int); };
int use(S s) { return s.v; }
int first() { return use(S(4)) + use(5); }
S::S(int a = 7) : v(a) {}
int main() { S s; std::printf("%d %d\n", first(), s.v); }
