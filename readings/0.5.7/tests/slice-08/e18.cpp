#include <cstdio>
#include <regex>
#include <string>
int main() {
  std::string s = "ba";
  std::regex r("(?=a)|^a");
  for (std::sregex_iterator i(s.begin(), s.end(), r), e; i != e; ++i) std::printf("[%d,%d]", (int)i->position(), (int)i->length());
  std::puts("");
}
