#include <compare>
#include <cstdio>
#include <string>
#include <string_view>
using namespace std::literals;
int main() {
    std::string s("a\0b", 3);
    std::printf("%d %d %d\n", (s <=> "a\0a"sv) > 0, ("a\0c"sv <=> s) > 0, (s <=> std::string_view("a")) > 0);
}
