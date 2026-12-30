#include <cstdio>
struct A { int a; A(int, int); };
struct S0 {};  inline int f(S0) { return 0; }
struct S1 {};  inline int f(S1) { return 1; }
struct S2 {};  inline int f(S2) { return 2; }
struct S3 {};  inline int f(S3) { return 3; }
struct S4 {};  inline int f(S4) { return 4; }
struct S5 {};  inline int f(S5) { return 5; }
struct S6 {};  inline int f(S6) { return 6; }
struct S7 {};  inline int f(S7) { return 7; }
struct S8 {};  inline int f(S8) { return 8; }
struct S9 {};  inline int f(S9) { return 9; }
struct S10 {};  inline int f(S10) { return 10; }
struct S11 {};  inline int f(S11) { return 11; }
struct S12 {};  inline int f(S12) { return 12; }
struct S13 {};  inline int f(S13) { return 13; }
struct S14 {};  inline int f(S14) { return 14; }
struct S15 {};  inline int f(S15) { return 15; }
struct S16 {};  inline int f(S16) { return 16; }
int f(A x) { return 100 + x.a; }
int before() { return f(S3{}); }
A::A(int p, int q = 2) : a(p + q) {}
int main() { std::printf("%d %d\n", before(), f(5)); }
