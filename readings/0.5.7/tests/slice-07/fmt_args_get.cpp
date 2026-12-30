#include <format>
#include <iostream>
int main() {
  int a = 1;
  auto st = std::make_format_args(a);
  std::format_args args(st);
  auto x = args.get(static_cast<std::size_t>(1) << 63);
  std::cout << (x ? "value" : "empty") << '\n';
}
