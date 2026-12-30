#include <cstdio>
#include <optional>
int main() {
  std::optional<int> other(7);
  std::optional<int> o;
  auto r = o.or_else([&]() -> std::optional<int>& { return other; });
  const auto f = []() -> const std::optional<int> { return 8; };
  std::printf("%d %d\n", *r, *o.or_else(f));
}
