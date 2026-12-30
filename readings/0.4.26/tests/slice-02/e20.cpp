#include <cstdio>
struct C { int v = 8; template <class X = int, class T> operator T*() { return sizeof(X) == 4 ? (T*)&v : nullptr; } };
int main() { C c; int* p = c; printf("%d\n", *p); }
