#include <vector>
#include <cstdio>
struct V : private std::vector<int> {
  using Base = std::vector<int>;
  using Base::push_back;
  using Base::size;
  using Base::back;
  using Base::operator[];
  using Base::begin;
  using Base::end;
};
int main() {
  V v;
  v.push_back(3);
  v.push_back(4);
  int s = 0;
  for (int x : v) s += x;
  std::printf("%d %d %d %d\n", (int)v.size(), v.back(), v[0], s);
}
