#include <cstdio>
#include <cstdlib>
#include <cstring>
constexpr int len(const char* s) { return int(std::strlen(s)); }
static_assert(len("abc") == 3);
char* copy(const char* s) { return strdup(s); }
static int lens, exits;
extern "C" size_t strlen(const char* s) {
  size_t n = 0;
  while (s[n]) ++n;
  ++lens;
  return n;
}
extern "C" int atexit(void (*)()) { ++exits; return 0; }
int main() {
  char* volatile src = const_cast<char*>("hello");
  char* s = copy(src);
  int a = lens;
  std::puts(s);
  std::printf("%d\n", a > 0);
}
