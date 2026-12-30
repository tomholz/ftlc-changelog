// The type of a static member template specialisation with a deduced return type, in decltype.
#include <cstdio>
#include <type_traits>
struct S { template <int N> static auto get(int x) { return x + N + 0.5; } };
int main() {
    std::printf("%d %d\n", std::is_same_v<decltype(S::get<4>), double(int)>, std::is_same_v<decltype(&S::get<5>), double (*)(int)>);
}
