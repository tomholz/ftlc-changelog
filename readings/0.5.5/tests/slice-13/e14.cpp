#include <format>
#include <iostream>
#include <string>
int main() {
  // unassigned code points
  std::cout << std::format("{:?}", std::string("a\u0378b\u05ffc")) << '\n';
  // U+0E31, a combining mark, at the start and after a letter
  std::cout << std::format("{:?}", std::string("\u0e31")) << ' ' << std::format("{:?}", std::string("\u0e01\u0e31")) << '\n';
  // U+FFFE, a noncharacter
  std::cout << std::format("{:?}", std::string("\ufffe")) << '\n';
}
