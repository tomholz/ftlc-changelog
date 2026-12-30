#include <cstdio>
#include <string>
#include <vector>
int n(int x) { std::printf("%d", x); return x; }
std::string s(const char* p) { std::printf("%s", p); return p; }
int main() {
  std::vector<std::string> v{"a", "b"};
  v.insert(v.begin() + n(1), s("q"));
  std::printf(" ");
  v.resize(n(5), s("r"));
  std::printf(" ");
  v.assign(n(2), s("t"));
  std::printf(" ");
  (void)v[0].find(s("l"), n(1));
  std::printf("\n");
}
