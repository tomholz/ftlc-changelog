#include <chrono>
#include <format>
#include <iostream>
template <class T> void show(const T& v, const char* f) {
  try {
    std::cout << std::vformat(f, std::make_format_args(v)) << '\n';
  } catch (const std::format_error&) {
    std::cout << "format_error\n";
  }
}
int main() {
  show(std::chrono::weekday(9), "{:%A}");
  show(std::chrono::month(13), "{:%b}");
  show(std::chrono::month(3), "{:%B}");
}
