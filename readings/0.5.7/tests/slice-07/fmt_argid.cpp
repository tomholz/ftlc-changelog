#include <format>
#include <iostream>
#include <string_view>
void t(std::string_view f) {
  int a = 7, b = 5;
  try {
    std::cout << '[' << std::vformat(f, std::make_format_args(a, b)) << "]\n";
  } catch (const std::format_error&) {
    std::cout << "format_error\n";
  }
}
int main() {
  t("{0:{1}}");
  t("{18446744073709551616}");
  t("{0:{01}}");
  t("{0:{x}}");
  t("{0:{1}zz}");
}
