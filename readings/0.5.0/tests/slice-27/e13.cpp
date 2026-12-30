// A program's own string_view next to std::basic_string_view<char>.
#include <cstdio>
#include <string_view>
#include <type_traits>
struct string_view { int mine; };
int main() {
    std::basic_string_view<char> s("abc");
    std::printf("%d %d\n", int(s.size()), std::is_same_v<std::basic_string_view<char>, std::string_view>);
}
