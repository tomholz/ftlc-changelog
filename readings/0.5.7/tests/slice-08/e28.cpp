#include <cstdio>
#include <functional>
#include <string>
#include <string_view>
#include <type_traits>
struct Tr : std::char_traits<char16_t> {};
template <class T> constexpr bool h = std::is_default_constructible_v<std::hash<T>>;
int main() {
  std::printf("%d%d ", h<std::u16string>, h<std::u16string_view>);
  std::printf("%d%d\n", h<std::basic_string<char16_t, Tr>>, h<std::basic_string_view<char16_t, Tr>>);
}
