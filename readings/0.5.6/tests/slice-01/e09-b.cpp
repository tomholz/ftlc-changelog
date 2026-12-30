#include <cstdio>
#include <ranges>
using namespace std::ranges;
dangling g;
struct A { dangling m; };
int main() { A a; (void)a; std::printf("%d\n", (int)sizeof(g)); }
