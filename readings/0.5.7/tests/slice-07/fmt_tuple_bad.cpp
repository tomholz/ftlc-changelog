#include <format>
#include <iostream>
#include <tuple>
int main() {
  std::tuple<int, int> t{1, 2};
  try {
    std::cout << std::vformat("{:d}", std::make_format_args(t)) << '\n';
  } catch (const std::format_error&) {
    std::cout << "format_error\n";
  }
}
