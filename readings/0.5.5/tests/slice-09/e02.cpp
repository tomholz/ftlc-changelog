#include <link.h>
#include <cstdio>
int main() {
  link_map a{}, b{};
  a.l_next = &b, b.l_prev = &a;
  char name[] = "lib";
  b.l_name = name;
  std::printf("%s %d\n", a.l_next->l_name, b.l_prev == &a && b.l_addr == 0 && b.l_ld == nullptr);
}
