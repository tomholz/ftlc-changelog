#include <format>
#include <iostream>
#include <string>
int main() {
  char b[16] = "........";
  auto r = std::format_to_n(b, -1, "{}", 1234);
  std::cout << (r.out - b) << ' ' << r.size << ' ' << std::string(b, 8) << '\n';
}
