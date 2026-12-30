#include <cstdio>
int f(char(*)[1]) { return 0; }
int f(char(*)[2]) { return 0; }
int f(char(*)[3]) { return 0; }
int f(char(*)[4]) { return 0; }
int f(char(*)[5]) { return 0; }
int f(char(*)[6]) { return 0; }
int f(char(*)[7]) { return 0; }
int f(char(*)[8]) { return 0; }
int f(char(*)[9]) { return 0; }
int f(char(*)[10]) { return 0; }
int f(char(*)[11]) { return 0; }
int f(char(*)[12]) { return 0; }
int f(char(*)[13]) { return 0; }
int f(char(*)[14]) { return 0; }
int f(char(*)[15]) { return 0; }
int f(char(*)[16]) { return 0; }
int f(char(*)[17]) { return 0; }
struct B {};
struct D;
int f(void*) { return 1; }
int f(B*) { return 2; }
int before(D* d) { return f(d); }
struct D : B {};
int after(D* d) { return f(d); }
int main() { D d; std::printf("%d %d\n", before(&d), after(&d)); }
