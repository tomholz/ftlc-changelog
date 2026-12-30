#include <cstdio>
#include <deque>
#include <vector>
int main() {
  std::vector<int> v; for (int i = 0; i < 3000; i++) v.push_back(i);
  std::deque<int> d{-1, -2, -3, -4, -5};
  d.prepend_range(v); d.insert_range(d.begin() + 2, v); d.insert(d.begin(), 1500, 5); d.insert(d.begin() + 3, v.begin(), v.end()); d.insert(d.begin() + 1, 700, 6);
  unsigned long h = 0; for (int x : d) h = h * 31 + (unsigned)x;
  printf("%zu %lx\n", d.size(), h);
}
