#include <cstdio>
#include <iterator>
#include <utility>
struct It {
  int* p;
  int& operator*() const { return *p; }
  friend int iter_move(It&) { return 1; }
  friend int iter_move(const It&) { return 2; }
  friend int iter_move(It&&) { return 3; }
};
int main() {
  int x = 9;
  It i{&x};
  const It c{&x};
  std::printf("%d %d %d\n", (int)std::ranges::iter_move(i), (int)std::ranges::iter_move(c), (int)std::ranges::iter_move(It{&x}));
}
