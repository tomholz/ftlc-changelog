#include <format>
#include <cstdio>
int main() {
  char b[16] = "abcdefghijk";
  auto r = std::format_to_n(b, -1, "{}", 12345);
  std::printf("%s %d %d\n", b, (int)(r.out - b), (int)r.size);
}
