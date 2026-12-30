#include <cstdio>
#include <vector>
struct Opt { int x = 0, y = 0; };
int f(const std::vector<int>& v) { return 1; }
int f(const std::vector<Opt>& v) { return 2; }
int main() { std::printf("%d %d\n", f({{.x = 1}}), f({{.x = 1}, {.y = 2}})); }
