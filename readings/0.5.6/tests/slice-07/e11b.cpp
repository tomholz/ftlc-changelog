// The same with an explicit constructor.
#include <cstdio>
#include <iterator>
#include <sstream>
#include <vector>
struct T {
  int v;
  explicit T(int x) : v(x) {}
};
int main() {
  std::istringstream is("4 5 6");
  std::vector<T> v;
  v.insert(v.end(), std::istream_iterator<int>(is), std::istream_iterator<int>());
  std::printf("%d %d\n", (int)v.size(), v[2].v);
}
