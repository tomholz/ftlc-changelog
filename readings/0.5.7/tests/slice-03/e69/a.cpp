#include <cstdio>
#include <format>
#include <iterator>
int main() {
    char b[8] = {};
    auto r = std::format_to_n(b, 4, "{}-{}", 1234, 56);
    std::printf("%s %d %d\n", b, int(r.size), int(r.out - b));
}
