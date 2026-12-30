#include <regex>
#include <string>
#include <type_traits>
#include <cstdio>
int g(const std::cmatch&) { return 1; }
int g(const std::smatch&) { return 2; }
int main() {
  std::string s = "a1b22";
  std::regex r("[0-9]+");
  std::sregex_iterator i(s.begin(), s.end(), r);
  std::sregex_token_iterator t(s.begin(), s.end(), r), te;
  std::string::const_iterator w = (*i)[0].first;
  int n = 0;
  for (; t != te; ++t) ++n;
  std::printf("%d %d %d %d\n", g(*i), (int)(w - s.cbegin()), n,
    (int)std::is_same<std::sregex_token_iterator, std::cregex_token_iterator>::value);
}
