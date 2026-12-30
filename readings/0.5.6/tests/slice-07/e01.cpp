// String iterators are a class type, not a pointer.
#include <cstdio>
#include <string>
#include <type_traits>
int which(const char*) { return 1; }
int which(std::string::const_iterator) { return 2; }
int main() {
  std::string s = "abc";
  std::printf("%d %d %d\n", (int)std::is_pointer_v<std::string::iterator>, which(s.cbegin()), which(s.c_str()));
}
