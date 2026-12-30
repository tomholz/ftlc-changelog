#include <algorithm>
#include <cstdio>
#include <iterator>
struct It {
  using value_type = int; using difference_type = long;
  int* p;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  bool operator==(const It&) const = default;
  friend long iter_move(const It& i) { return *i.p + 10; }
};
struct Dst {
  long v = 0;
  Dst& operator=(long t) { v = t; return *this; }
  Dst& operator=(int) = delete;
};
int main() {
  int a[] = {1, 2};
  Dst d[2];
  std::ranges::move(It{a}, It{a + 2}, d);
  std::printf("%ld %ld\n", d[0].v, d[1].v);
}
