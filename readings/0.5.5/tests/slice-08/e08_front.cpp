#include <array>
#include <cstdio>
#include <optional>
#include <string_view>
int main() {
    volatile int r = 0;
    std::string_view s; r = s.front();
    std::puts("not stopped");
}
