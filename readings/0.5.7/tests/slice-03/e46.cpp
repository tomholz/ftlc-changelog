#include <cstdio>
#include <cmath>
#include <type_traits>
#include <stdfloat>
int main() {
    std::float16_t h = 4; std::float32_t f = 9; std::float64_t d = 16; float g = 2; long double l = 2;
    std::printf("%d %d %d\n", std::is_same_v<decltype(std::sqrt(h)), std::float16_t>, std::is_same_v<decltype(std::sqrt(f)), std::float32_t>,
                std::is_same_v<decltype(std::sqrt(d)), std::float64_t>);
    std::printf("%d %d\n", std::is_same_v<decltype(std::sqrt(g)), float>, std::is_same_v<decltype(std::sqrt(l)), long double>);
}
