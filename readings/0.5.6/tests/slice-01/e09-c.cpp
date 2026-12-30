#include <cstdio>
#include <ranges>
using namespace std::ranges;
dangling g;
subrange_kind k = subrange_kind::sized;
struct A { dangling m; };
int main() { std::printf("%d\n", k == subrange_kind::sized); }
