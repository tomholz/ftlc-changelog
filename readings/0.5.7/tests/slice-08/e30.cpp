#include <cstdio>
#include <string_view>
#include <type_traits>
int main() {
  std::printf("%d %d\n", std::is_constructible_v<std::u16string_view, std::nullptr_t>, std::is_constructible_v<std::wstring_view, std::nullptr_t>);
}
