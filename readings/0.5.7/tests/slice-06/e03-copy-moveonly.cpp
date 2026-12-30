#include <algorithm>
struct M {
  int v;
  M() = default;
  M(M&&) = default;
  M& operator=(M&&) = default;
};
int main() {
  M a[3], b[3];
  std::copy(a, a + 3, b);
}
