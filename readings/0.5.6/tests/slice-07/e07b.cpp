// %Y for a value that has no year.
#include <chrono>
#include <cstdio>
#include <format>
#include <string>
int main() {
  std::chrono::month m(5);
  try {
    std::puts(std::vformat("{:%Y}", std::make_format_args(m)).c_str());
  } catch (const std::format_error&) {
    std::puts("format_error");
  }
}
