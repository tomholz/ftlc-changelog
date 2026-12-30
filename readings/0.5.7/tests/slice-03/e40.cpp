#include <cstdio>
auto make() {
    constexpr int k = 7;
    return [](int a = k) { return a * 100; };
}
auto make2() {
    const int c = 3;
    return [](int a = c + 1) { return a; };
}
int main() { auto l = make(); std::printf("%d %d\n", l(), make2()()); }
