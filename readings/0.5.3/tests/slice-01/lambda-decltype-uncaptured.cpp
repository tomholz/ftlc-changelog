#include <cstdio>
int main() {
    double x = 1.5; int a[3] = {};
    auto f = [](int y) { decltype(x) z = y + 0.5; decltype(x + 1) w = 1; return z + w + sizeof(decltype(a)); };
    std::printf("%g\n", f(2));
}
