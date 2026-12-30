// cmatch and smatch, and the iterators of the two kinds, are different types.
#include <cstdio>
#include <regex>
#include <string>
#include <type_traits>
int kind(const std::cmatch&) { return 1; }
int kind(const std::smatch&) { return 2; }
int main() {
  std::string s = "ab12";
  std::regex re("[0-9]+");
  std::smatch m;
  std::cmatch c;
  std::regex_search(s, m, re);
  std::regex_search("ab12", c, re);
  s.erase(m[0].first, m[0].second);
  std::printf("%d %d %s %d %d\n", kind(c), kind(m), s.c_str(), (int)std::is_same_v<std::sregex_iterator, std::cregex_iterator>,
              (int)std::is_same_v<std::sregex_iterator, std::regex_iterator<std::string::const_iterator>>);
}
