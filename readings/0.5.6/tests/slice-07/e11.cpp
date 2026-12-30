// vector::insert of a range of input iterators: copies of the elements.
#include <cstdio>
#include <iterator>
#include <vector>
struct T {
  int v;
  static inline int copies = 0;
  T(int x) : v(x) {}
  T(const T& o) : v(o.v) { ++copies; }
  T(T&& o) noexcept : v(o.v) {}
  T& operator=(const T& o) { v = o.v; ++copies; return *this; }
  T& operator=(T&& o) noexcept { v = o.v; return *this; }
};
struct In {
  using iterator_category = std::input_iterator_tag;
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using pointer = const int*;
  using reference = int;
  int i;
  int operator*() const { return i; }
  In& operator++() { ++i; return *this; }
  In operator++(int) { In t = *this; ++i; return t; }
  bool operator==(const In&) const = default;
};
int main() {
  std::vector<T> v;
  v.emplace_back(7);
  v.insert(v.begin(), In{0}, In{4});
  std::printf("%d %d copies %d\n", (int)v.size(), v[3].v, T::copies);
}
