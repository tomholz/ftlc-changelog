#include <cstdio>
int y = 1;
namespace A { int y = 2; inline namespace v1 { int x = 3; } }
using namespace A::v1;
int main() { printf("%d %d\n", x, y); }
