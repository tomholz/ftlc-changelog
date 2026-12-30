#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
struct X {
  int how;
  X(int& ) : how(1) {}
  X(const int&) : how(2) {}
};
int main() {
  std::pmr::vector<std::pair<X, X>> v;
  std::pair<int, int> p(1, 2);
  v.emplace_back(p);
  std::printf("%d %d\n", v[0].first.how, v[0].second.how);
}
