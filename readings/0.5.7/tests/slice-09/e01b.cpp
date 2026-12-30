#include <expected>
#include <utility>
int main() {
  std::expected<std::in_place_t, int> a;
  return a.has_value() ? 0 : 1;
}
