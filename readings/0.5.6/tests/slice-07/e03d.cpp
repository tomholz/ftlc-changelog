// The what() texts of the range and length checks of std::string.
#include <cstdio>
#include <stdexcept>
#include <string>
#include <string_view>
using S = std::string;
template <class F> void what(const char* n, F f) {
  try {
    f();
    std::printf("%s ok\n", n);
  } catch (const std::exception& e) {
    const char* w = e.what();
    std::printf("%s %.40s\n", n, w);
  }
}
int main() {
  const S c = "abcabc";
  what("compare", [&] { (void)c.compare(9, 1, "x"); });
  what("compare5", [&] { (void)c.compare(0, 1, c, 9, 1); });
  what("append", [&] { S t; t.append(c, 9, 1); });
  what("appendsv", [&] { S t; t.append(std::string_view("ab"), 9, 1); });
  what("assign", [&] { S t; t.assign(c, 9, 1); });
  what("resize", [&] { S t; t.resize(S::npos); });
  what("reserve", [&] { S t; t.reserve(S::npos); });
  what("appendn", [&] { S t = "a"; t.append(S::npos, 'a'); });
}
