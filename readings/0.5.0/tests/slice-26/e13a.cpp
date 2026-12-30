#include <cstdio>
struct T1 {}; int f(T1) { return 0; }
struct T2 {}; int f(T2) { return 0; }
struct T3 {}; int f(T3) { return 0; }
struct T4 {}; int f(T4) { return 0; }
struct T5 {}; int f(T5) { return 0; }
struct T6 {}; int f(T6) { return 0; }
struct T7 {}; int f(T7) { return 0; }
struct T8 {}; int f(T8) { return 0; }
struct T9 {}; int f(T9) { return 0; }
struct T10 {}; int f(T10) { return 0; }
struct T11 {}; int f(T11) { return 0; }
struct T12 {}; int f(T12) { return 0; }
struct T13 {}; int f(T13) { return 0; }
struct T14 {}; int f(T14) { return 0; }
struct T15 {}; int f(T15) { return 0; }
struct T16 {}; int f(T16) { return 0; }
struct T17 {}; int f(T17) { return 0; }
int f(T1*, int) { return 0; }
int f(T2*, int) { return 0; }
int f(T3*, int) { return 0; }
int f(T4*, int) { return 0; }
int f(T5*, int) { return 0; }
int f(T6*, int) { return 0; }
int f(T7*, int) { return 0; }
int f(T8*, int) { return 0; }
int f(T9*, int) { return 0; }
int f(T10*, int) { return 0; }
int f(T11*, int) { return 0; }
int f(T12*, int) { return 0; }
int f(T13*, int) { return 0; }
int f(T14*, int) { return 0; }
int f(T15*, int) { return 0; }
int f(T16*, int) { return 0; }
int f(T17*, int) { return 0; }
int f(int, int, int, char(*)[1]) { return 0; }
int f(int, int, int, char(*)[2]) { return 0; }
int f(int, int, int, char(*)[3]) { return 0; }
int f(int, int, int, char(*)[4]) { return 0; }
int f(int, int, int, char(*)[5]) { return 0; }
int f(int, int, int, char(*)[6]) { return 0; }
int f(int, int, int, char(*)[7]) { return 0; }
int f(int, int, int, char(*)[8]) { return 0; }
int f(int, int, int, char(*)[9]) { return 0; }
int f(int, int, int, char(*)[10]) { return 0; }
int f(int, int, int, char(*)[11]) { return 0; }
int f(int, int, int, char(*)[12]) { return 0; }
int f(int, int, int, char(*)[13]) { return 0; }
int f(int, int, int, char(*)[14]) { return 0; }
int f(int, int, int, char(*)[15]) { return 0; }
int f(int, int, int, char(*)[16]) { return 0; }
int f(int, int, int, char(*)[17]) { return 0; }
int f(long) { return 1; }
int f(int, int) { return 2; }
int before() { return f(1); }
int f(int, int = 0);
int after() { return f(1); }
int main() { std::printf("%d %d\n", before(), after()); }
