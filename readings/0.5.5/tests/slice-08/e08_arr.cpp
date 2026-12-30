#include <array>
#include <cstdio>
#include <optional>
#include <string_view>
int main() {
    volatile int r = 0;
    std::array<int, 4> a{1, 2, 3, 4}; volatile std::size_t i = 9; r = a[i];
    std::puts("not stopped");
}
