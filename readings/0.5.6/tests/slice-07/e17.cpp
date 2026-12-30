// basic_regex::locale_type
#include <cstdio>
#include <locale>
#include <regex>
#include <type_traits>
int main() { std::printf("%d\n", (int)std::is_same_v<std::regex::locale_type, std::locale>); }
