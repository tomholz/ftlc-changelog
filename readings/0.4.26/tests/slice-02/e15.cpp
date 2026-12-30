#include <cstdio>
struct X {};
struct S { template <class T = int> S(X, T = T()) {} };
int f(S) { return 1; }
int f(...) { return 2; }
int main() { printf("%d\n", f(5)); }
