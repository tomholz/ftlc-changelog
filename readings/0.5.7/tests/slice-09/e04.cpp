#include <expected>
#include <cstdio>
int main() {
  std::expected<int, int> a(2);
  auto r = a.and_then([](int v) { return std::expected<int, long>(v + 1); });
  std::printf("%d\n", *r);
}
