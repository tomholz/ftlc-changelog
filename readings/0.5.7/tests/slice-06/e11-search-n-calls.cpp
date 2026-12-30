#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
  std::vector<int> v(1000, 0);
  for (int i = 0; i < 1000; i += 10) v[i] = 1;
  int calls = 0;
  auto r = std::search_n(v.begin(), v.end(), 10, 0, [&](int a, int b) { ++calls; return a == b; });
  std::printf("%d %s\n", (int)(r - v.begin()), calls < 500 ? "fewer than 500 calls" : "500 calls or more");
}
