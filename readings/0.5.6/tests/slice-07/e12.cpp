// Class template argument deduction for basic_format_args.
#include <cstdio>
#include <format>
#include <string>
int main() {
  int a = 4;
  auto store = std::make_format_args(a);
  std::basic_format_args args(store);
  std::puts(std::vformat("<{}>", args).c_str());
}
