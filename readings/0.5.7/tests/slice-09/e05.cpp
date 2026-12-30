#include <expected>
#include <cstdio>
int g = 7;
int main() {
  std::expected<int, int> a(2);
  auto r = a.transform([](int) -> int& { return g; });
  std::printf("%d\n", *r);
}
