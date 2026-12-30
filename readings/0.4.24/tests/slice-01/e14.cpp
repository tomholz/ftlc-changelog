#include <compare>
#include <cstdio>
namespace my {
struct strong_ordering { int v[5]; };
struct weak_ordering { static int equal() { return 9; } };
}
int main() {
    my::strong_ordering s{};
    s.v[4] = 4;
    std::printf("%d %d %d\n", int(sizeof(s) / sizeof(int)), s.v[4], my::weak_ordering::equal());
}
