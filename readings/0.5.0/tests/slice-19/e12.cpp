#include <cstdio>
static int g = 3;
int main() {
    constexpr int& r = g;
    auto l = [] { return ++r; };
    std::printf("%d\n", l());
}
