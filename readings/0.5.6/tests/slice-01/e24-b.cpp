#include <compare>
#include <cstdio>
#include <string>
#include <string_view>
constexpr bool f() { std::string s = "ab"; return (s <=> std::string_view("ac")) < 0 && (std::string_view("b") <=> s) > 0; }
static_assert(f());
int main() { std::string s = "ab"; std::string_view v = "ab"; std::printf("%d %d %d\n", noexcept(s <=> v), noexcept(v <=> s), (s <=> v) == 0); }
