#include <cstdio>
struct S { template <class T> static T& g() { static T x = 6; return x; } };
int main() { int* p = &S::g<int>(); printf("%d\n", *p); }
