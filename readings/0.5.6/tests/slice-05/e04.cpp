#include <cstdio>
#include <string>
int main() {
  std::string s = "hello";
  s.reserve();
  std::printf("%s\n", s.c_str());
}
