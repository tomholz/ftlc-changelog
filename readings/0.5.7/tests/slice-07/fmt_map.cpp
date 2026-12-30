#include <format>
#include <iostream>
#include <map>
int main() {
  std::map<int, int> m{{1, 2}};
  std::cout << std::format("{}|{::*>8}", m, m) << '\n';
}
