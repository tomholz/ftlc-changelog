#include <cstdio>
#include <functional>
#include <memory_resource>
#include <string>
struct Tr : std::char_traits<char> {};
template <class T> constexpr bool ok = std::is_default_constructible_v<std::hash<T>>;
int main() { std::printf("%d %d %d\n", ok<std::string>, ok<std::pmr::string>, ok<std::basic_string<char, Tr>>); }
