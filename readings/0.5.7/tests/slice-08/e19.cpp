#include <cstdio>
#include <regex>
#include <string>
int main() {
  std::string s = "xab";
  std::regex r("(a)");
  std::sregex_iterator a(s.begin(), s.end(), r), b(s.begin() + 1, s.end(), r);
  std::sregex_token_iterator t(s.begin(), s.end(), r, 0), u(s.begin(), s.end(), r, 1);
  std::printf("%d %d\n", a == b, t == u);
}
