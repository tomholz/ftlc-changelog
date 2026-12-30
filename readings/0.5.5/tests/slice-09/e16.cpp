#include <format>
#include <iostream>
#include <tuple>
#include <vector>
int main() {
  std::vector<std::tuple<int, char>> v{{1, 'a'}, {2, 'b'}};
  std::cout << std::format("{:m} {}\n", v, v);
}
