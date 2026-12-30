#include <format>
#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>
struct X {};
int main() {
  std::cout << std::is_default_constructible_v<std::formatter<X, char>>
            << std::is_copy_constructible_v<std::formatter<X, char>>
            << std::is_default_constructible_v<std::formatter<std::pair<int, X>, char>>
            << std::is_default_constructible_v<std::formatter<std::vector<X>, char>>
            << std::is_default_constructible_v<std::formatter<int, char>>
            << std::is_default_constructible_v<std::formatter<std::vector<int>, char>> << '\n';
}
