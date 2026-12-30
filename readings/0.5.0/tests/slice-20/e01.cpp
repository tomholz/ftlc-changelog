#include <algorithm>
#include <ranges>
#include <cstdio>
namespace app { namespace views { int size() { return 7; } } }
using namespace app;
namespace v = views;
int main() { std::printf("%d\n", v::size()); }
