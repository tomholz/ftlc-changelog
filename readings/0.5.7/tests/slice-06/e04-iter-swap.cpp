#include <cstdio>
#include <iterator>
struct It {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  bool operator==(const It&) const = default;
  friend void iter_swap(It&, It&) { std::puts("lvalue"); }
  friend void iter_swap(It&&, It&&) { std::puts("rvalue"); }
};
int main() {
  int x = 1, y = 2;
  It a{&x}, b{&y};
  std::ranges::iter_swap(a, b);
  std::ranges::iter_swap(It{&x}, It{&y});
  std::printf("%d %d\n", x, y);
}
