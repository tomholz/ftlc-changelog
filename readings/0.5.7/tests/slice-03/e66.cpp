#include <cstdio>
int main() {
    auto f = [](int v) __attribute__((noinline)) { return v * 3; };
    auto g = [](int v) __attribute__((always_inline)) { return v * 5; };
    std::printf("%d %d\n", f(2), g(2));
}
