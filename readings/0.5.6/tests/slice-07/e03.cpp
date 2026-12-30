// Pointers to member functions of std::string.
#include <cstdio>
#include <string>
int main() {
  std::string& (std::string::*add)(const char*) = &std::string::append;
  std::size_t (std::string::*len)() const noexcept = &std::string::length;
  bool (std::string::*sw)(char) const noexcept = &std::string::starts_with;
  std::string s = "ab";
  (s.*add)("cd");
  std::printf("%s %d %d\n", s.c_str(), (int)(s.*len)(), (int)(s.*sw)('a'));
}
