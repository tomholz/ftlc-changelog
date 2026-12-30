#include <expected>
int main() {
  std::expected<int, const int> a(3);
  return *a - 3;
}
