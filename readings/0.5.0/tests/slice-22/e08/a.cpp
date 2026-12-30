#include <cstddef>
extern "C" int printf(const char*, ...);
constexpr std::size_t operator""_len(const char*, std::size_t n) { return n; }
int main() {
    std::size_t n = R"(ab
cd)"_len;
    printf("%d\n", int(n));
}
