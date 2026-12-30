// The library's trait variables are constants with an address.
#include <cstdio>
#include <type_traits>
int main() {
    const bool* p = &std::is_integral_v<int>;
    const bool* q = &std::is_integral_v<float>;
    static_assert(std::is_same_v<decltype((std::is_integral_v<int>)), const bool&>);
    static_assert(std::is_same_v<decltype(std::is_integral_v<int>), const bool>);
    std::printf("%d %d %d\n", *p, *q, p == &std::is_integral_v<int>);
}
