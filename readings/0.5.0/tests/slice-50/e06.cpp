#include <cstdio>
#include <regex>
#include <string>
// a repeated class before a character that the class cannot match, in a pattern with a back-reference
int main() {
  std::regex re("(a)\\1[^,]*,");
  std::string s = "aa" + std::string(1000000, 'b') + ",";
  std::smatch m;
  bool r = std::regex_search(s, m, re);
  std::printf("%d %d\n", (int)r, r ? (int)m.length(0) : 0);
}
