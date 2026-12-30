// A braced list with an integer where a pointer is needed does not match.
#include <cstdio>
#include <vector>
struct P { const char* s; int n; };
struct Q { int a; int b; };
int f(P) { return 1; }
int f(Q) { return 2; }
int g(std::vector<const char*>) { return 1; }
int g(std::vector<int>) { return 2; }
int main() { int i = 3; std::printf("%d %d %d\n", f({i, 2}), f({"x", 2}), g({i, i})); }
