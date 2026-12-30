#include <expected>
struct N {
  int v;
  N(int i) : v(i) {}
};
struct D {
  explicit operator N() const { return N(4); }
};
int main() {
  std::expected<N, int> a(std::unexpect, 1);
  return a.value_or(D{}).v - 4;
}
