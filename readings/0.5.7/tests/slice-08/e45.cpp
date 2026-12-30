#include <cstdio>
#include <type_traits>
#include <variant>
struct X {
  operator bool() const { return true; }
  operator const void*() const { return this; }
};
int main() { std::printf("%d\n", std::is_constructible_v<std::variant<bool>, X>); }
