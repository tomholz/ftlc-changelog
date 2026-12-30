#include <cstdio>
#include <type_traits>
int main() {
    const auto f = [](int x) { return [](auto y) { return y; }(x); };
    const int k = 1;
    const auto& g = *new const auto([](int& x) -> auto& { return x; });
    int v = 3;
    g(v) = 4;
    const auto h = [](int& x) -> decltype(auto) { return (x); };
    h(v) += 1;
    std::printf("%d %d %d\n", f(k), v, (int)std::is_same_v<decltype(g(v)), int&>);
}
