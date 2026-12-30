#include <string>
#include <type_traits>
enum class E { a = 1 };
int main() {
  std::string s = "hello";
#if N == 1
  std::string t(E::a, 'c');
#elif N == 2
  std::string t(s, 1, 2, 3);
#elif N == 3
  static_assert(std::is_constructible_v<std::string, int, const char*>);
#elif N == 4
  static_assert(std::is_constructible_v<std::string, E, char>);
#elif N == 5
  std::string t(s, 1, 2);
#endif
}
