#include <cstdio>
#include <string>
#include <vector>
struct S : std::string {
  S& operator=(const char* c) { std::string::operator=(c); return *this; }
  S& operator=(const std::string& c) { this->std::string::operator=(c); return *this; }
};
struct V : std::vector<int> {
  V& operator=(const std::vector<int>& o) { std::vector<int>::operator=(o); return *this; }
};
int main() {
  std::string a = "x", b = "yy";
  std::vector<int> v, w{1, 2};
  a.operator=(b).append("z");
  v.operator=(w);
  v.operator=({4, 5, 6});
  a.operator=('q');
  S s; s = "abc"; s = b;
  V u; u = w;
  std::printf("%s %d %s %d\n", a.c_str(), (int)v.size(), s.c_str(), (int)u.size());
}
