// Sorting through const iterators.
#include <algorithm>
#include <vector>
int main() {
  const std::vector<int> v{2, 1};
  std::sort(v.begin(), v.end());
  return v[0] - 2;
}
