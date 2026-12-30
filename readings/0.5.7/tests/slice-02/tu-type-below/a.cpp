#include <cstdio>
int status(int x) { return x + 1; }
int code(int x) { return x + 2; }
int b(); int c(); int d();
int main() { printf("%d %d %d %d %d\n", status(1), code(1), b(), c(), d()); }
