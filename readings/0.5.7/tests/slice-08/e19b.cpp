#include <cstdio>
#include <list>
#include <regex>
int main() {
  std::list<char> s{'x', 'a', 'b'};
  std::regex r("(a)");
  using T = std::regex_token_iterator<std::list<char>::iterator>;
  T t(s.begin(), s.end(), r, 0), u(s.begin(), s.end(), r, 1);
  std::printf("%d %d\n", t == t, t == u);
}
