#include <cstdio>
#include <cstdlib>
#include <new>
#include <regex>
#include <string>
static int n;
void* operator new(std::size_t k) { ++n; return std::malloc(k); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() {
  std::string s(200, 'a');
  std::smatch m;
  std::regex_match(s, m, std::regex("a*"));
  n = 0;
  int c = m[0].compare(m[0]);
  std::printf("%d allocations %d\n", c, n);
}
