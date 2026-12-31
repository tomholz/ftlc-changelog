#include <flat_set>
#include <cstdio>
#include <vector>
int main() {
  std::vector<int> w{5, 4, 5};
  std::flat_set s(w.begin(), w.end());
  std::printf("%zu %d\n", s.size(), *s.begin());
}
