#include <array>
#include <cstdio>
#include <optional>
#include <string_view>
int main() {
    volatile int r = 0;
    std::string_view s("abc"); volatile std::size_t i = 7; r = s[i];
    std::puts("not stopped");
}
