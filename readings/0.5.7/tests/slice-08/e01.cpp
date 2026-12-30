#include <cstdio>
#include <iterator>
#include <utility>
struct It {
  using value_type = int; using difference_type = long;
  int* p;
  int& operator*() const { return *p; }
  friend int iter_move(It&) { return 1; }
  friend int iter_move(const It&) { return 2; }
  friend int iter_move(It&&) { return 3; }
};
int main() {
  int x = 0;
  It a{&x};
  const It c{&x};
  std::printf("%d %d %d\n", std::ranges::iter_move(a), std::ranges::iter_move(c), std::ranges::iter_move(It{&x}));
}
