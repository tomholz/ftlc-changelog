#include <cstdio>
struct foo { int v; };
int (foo)(int x) { return x + 1; }
struct bar { int v; };
int (*(bar))(int) = foo;
int main() { std::printf("%d %d\n", foo(1), bar(5)); }
