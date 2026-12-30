#include <vector>
#include <string>
#include <cstdio>
struct Num { int v; operator int() const { return v; } };
int main() {
  std::vector<int> v;
  v.assign(Num{3}, Num{4});
  v.insert(v.begin(), Num{2}, Num{5});
  std::vector<int> w(Num{2}, Num{6});
  std::printf("%d %d %d\n", (int)v.size(), v[0], (int)w.size());
}
