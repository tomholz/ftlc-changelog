#include <cstdio>
extern "C" int message(char* buf, unsigned long n);
int main() {
  char buf[64] = "unset";
  int r = message(buf, sizeof buf);
  std::printf("%d %s\n", r, buf);
}
