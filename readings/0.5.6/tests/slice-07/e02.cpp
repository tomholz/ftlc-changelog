// string::copy with a start position behind the end.
#include <cstdio>
#include <stdexcept>
#include <string>
int main() {
  std::string s = "abc";
  char b[4];
  try {
    std::printf("returned %d\n", (int)s.copy(b, 2, 7));
  } catch (const std::out_of_range&) {
    std::puts("out_of_range");
  }
}
