#include <array>
#include <cstdio>
#include <optional>
#include <string_view>
int main() {
    volatile int r = 0;
    std::optional<int> o; r = *o;
    std::puts("not stopped");
}
