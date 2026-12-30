#include <cstdio>
#include <ranges>
static int n;
struct C {
  char c;
  friend bool operator==(const C& a, const C& b) { ++n; return a.c == b.c; }
};
int main() {
  static C d[] = {{'a'}, {'b'}, {'c'}, {' '}, {'d'}};
  auto v = std::ranges::subrange(d, d + 5) | std::views::split(C{' '});
  (void)v.begin();
  int first = n;
  n = 0;
  (void)v.begin();
  std::printf("%d second call: %d\n", first > 0, n);
}
