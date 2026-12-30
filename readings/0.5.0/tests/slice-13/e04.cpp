#include <cstdio>
struct P { int x; };
consteval int first(const P* p) { return *reinterpret_cast<const int*>(p); }
constexpr P p{7};
int main() { std::printf("%d\n", first(&p)); }
