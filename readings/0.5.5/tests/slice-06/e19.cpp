// A temporary array passed to a generic lambda's auto&& parameter.
#include <cstdio>
#include <type_traits>
using A = int[3];
int main() {
    auto f = [](auto&& x) { return (int)sizeof(x) * 10 + std::is_same_v<decltype(x), int (&&)[3]>; };
    auto g = [](const auto& x) { return (int)sizeof(x); };
    std::printf("%d %d\n", f(A{1, 2, 3}), g(A{1, 2, 3}));
}
