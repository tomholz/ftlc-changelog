#include <cstdio>
static int g = 4;
int main() { int& r = g; auto l = [] { return r + 1; }; g = 6; std::printf("%d\n", l()); }
