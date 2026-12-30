#include <cstddef>
#include <cstdio>
enum class E : int {};
struct S { static E a; inline static E b{6}; static constexpr std::byte c{7}; };
E S::a{5};
int main() {
    static E d{8};
    static std::byte e{9};
    std::printf("%d %d %d %d %d\n", (int)S::a, (int)S::b, (int)S::c, (int)d, (int)e);
}
