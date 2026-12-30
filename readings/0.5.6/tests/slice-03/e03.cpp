#include <cstdio>
#include <string>
int main() {
  std::string s = "abc";
  s.reserve(1000);
  s.reserve();
  printf("%s %d\n", s.c_str(), s.capacity() < 1000);
}
