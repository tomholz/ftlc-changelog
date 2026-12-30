#include <cstdio>
#include <syncstream>
int main() {
  std::osyncstream s(static_cast<std::streambuf*>(nullptr));
  s.clear();
  s.emit();
  std::printf("bad %d fail %d\n", s.bad(), (s.rdstate() & std::ios::failbit) != 0);
}
