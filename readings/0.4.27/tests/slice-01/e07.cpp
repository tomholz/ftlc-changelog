#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <exception>
static int count;
extern "C" size_t strlen(const char* s) {
  size_t n = 0;
  while (s[n]) ++n;
  ++count;
  return n;
}
extern "C" void abort() { std::printf("my abort\n"); std::fflush(stdout); std::_Exit(3); }
int main() {
  std::printf("%d\n", (int)strlen("abc"));
  std::fflush(stdout);
  std::terminate();
}
