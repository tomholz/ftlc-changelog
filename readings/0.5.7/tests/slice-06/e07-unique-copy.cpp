#include <algorithm>
#include <cstdio>
#include <iterator>
static int copies;
struct S {
  int v = 0;
  S() = default;
  S(int v) : v(v) {}
  S(const S& o) : v(o.v) { ++copies; }
  S& operator=(const S&) = default;
  bool operator==(const S&) const = default;
};
struct In {
  using iterator_category = std::input_iterator_tag;
  using value_type = S;
  using difference_type = std::ptrdiff_t;
  using pointer = const S*;
  using reference = const S&;
  const S* p;
  const S& operator*() const { return *p; }
  In& operator++() { ++p; return *this; }
  In operator++(int) { In t = *this; ++p; return t; }
  bool operator==(const In&) const = default;
};
int main() {
  S a[6] = {1, 1, 2, 2, 2, 3}, b[6];
  S* e = std::unique_copy(In{a}, In{a + 6}, b);
  std::printf("%d %d %d %d copies %d\n", (int)(e - b), b[0].v, b[1].v, b[2].v, copies);
}
