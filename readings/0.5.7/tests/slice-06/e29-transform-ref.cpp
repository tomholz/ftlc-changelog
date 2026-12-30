#include <optional>
int main() {
  static int g = 0;
  std::optional<int> o(1);
  auto r = o.transform([](int) -> int& { return g; });
  return *r;
}
