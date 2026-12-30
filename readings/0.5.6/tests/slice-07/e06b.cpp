// string from a range of std::byte, which does not convert to char.
#include <cstddef>
#include <cstdio>
#include <string>
int main() {
  std::byte b[2] = {std::byte{65}, std::byte{66}};
  std::string s(b, b + 2);
  std::puts(s.c_str());
}
