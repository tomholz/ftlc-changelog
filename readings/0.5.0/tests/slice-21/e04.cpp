#include <cstdio>
#include <cstddef>
#define STR(...) #__VA_ARGS__
constexpr int operator""_n(const char*, std::size_t n) { return int(n); }
constexpr int operator""_long_suffix(const char*, std::size_t n) { return int(n); }
int main() {
    std::puts(STR("a"_n + 1));
    std::puts(STR("a long string literal"_n+1));
    std::puts(STR("a long string literal"_long_suffix, 2));
    std::puts(STR("a long string literal"_long_suffix,2));
}
