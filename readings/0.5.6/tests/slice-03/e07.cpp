#include <cstdio>
#include <string>
#include <vector>
int t(int id, int v) { printf("%d", id); return v; }
std::string mk(int id, const char* s) { printf("%d", id); return s; }
int main() {
  std::string s = "abcdef";
  std::vector<std::string> v;
  (void)s.find(mk(1, "a"), t(2, 0)); puts("");
  (void)s.rfind(mk(1, "a"), t(2, 0)); puts("");
  s.append(s.begin() + t(1, 0), s.begin() + t(2, 1)); puts("");
  v.assign(t(1, 1), mk(2, "a")); puts("");
  v.insert(v.begin() + t(1, 0), mk(2, "a")); puts("");
}
