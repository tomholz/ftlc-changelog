#include <cstdio>
#include <string>
#include <stdexcept>
static int calls;
static std::size_t count() { ++calls; return 2; }
int main() {
    std::string s = "hello";
    std::size_t at = 100;
    try { std::string t(s, at, count()); } catch (const std::out_of_range&) { std::puts("range"); }
    std::printf("%d\n", calls);
}
