#include <cstdio>
#include <type_traits>
int main() {
    int v = 3;
    const auto h = [](int& x) -> auto& { return x; };
    h(v) = 4;
    static const volatile auto k = [](auto& x) -> auto& { return x; };
    const int m = [](int& x) -> auto& { return x; }(v) = 6;
    const auto g = [](auto& x) -> auto& { return x; };
    g(v) += 1;
    std::printf("%d %d %d %d\n", v, m, (int)std::is_same_v<decltype(h(v)), int&>, (int)std::is_same_v<decltype(g(v)), int&>);
}
