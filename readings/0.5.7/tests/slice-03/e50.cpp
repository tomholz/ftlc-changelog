#include <cstdio>
struct Base { int b; };
struct Der : Base { int d; };
struct Flat { int b; };
int f(Der) { return 1; }
int f(Flat) { return 2; }
int main() { std::printf("%d\n", f({.b = 1})); }
