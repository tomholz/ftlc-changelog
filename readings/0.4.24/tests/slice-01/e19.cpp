#include <cstdio>
namespace ns { struct R { int v; }; R make(); struct K { static R s(); }; }
auto ns::make() -> R { return R{4}; }
auto ns::K::s() -> R { return R{5}; }
int main() { std::printf("%d %d\n", ns::make().v, ns::K::s().v); }
