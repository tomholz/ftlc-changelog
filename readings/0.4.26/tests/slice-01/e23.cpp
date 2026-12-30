#include <cstdio>
#include <type_traits>
struct S {
    enum E { A = 1, B = 5000000000LL, C = std::is_same_v<decltype(A), int> ? 7 : 8, D = sizeof(B) * 10 + sizeof(A) };
    static constexpr bool after = std::is_same_v<decltype(A), E>;
};
int main() { std::printf("%d %d %d\n", (int)S::C, (int)S::D, S::after); }
