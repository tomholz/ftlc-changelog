#include <cstdio>
#include <string>
#include <vector>
struct V : std::vector<int> {
  using std::vector<int>::vector;
  int size() const { return -1; }
};
struct S : std::string {
  using std::string::string;
  int length() const { return -2; }
};
int main() {
  V v{1, 2, 3};
  S s("four");
  V* p = &v;
  std::printf("%d %d %d\n", (int)v.vector::size(), (int)p->vector::size(), (int)s.basic_string::length());
}
