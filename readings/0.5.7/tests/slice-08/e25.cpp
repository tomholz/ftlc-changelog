#include <cstdio>
#include <span>
#include <spanstream>
int main() {
  char d[10] = {};
  std::spanstream s(std::span<char>(d, 10));
  s << "abc";
  s.seekp(0, std::ios::end);
  std::printf("%d", (int)s.tellp());
  std::ospanstream o(std::span<char>(d, 10));
  o << "abc";
  std::printf(" %d", (int)o.rdbuf()->pubseekoff(0, std::ios::beg, std::ios::in));
  std::printf(" %d\n", (int)o.rdbuf()->pubseekoff(0, std::ios::beg, std::ios::in | std::ios::out));
}
