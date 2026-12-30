#include <netinet/in.h>
#include <stdio.h>
int main(void) {
  struct in6_addr a = {{{1, 2}}};
  printf("%d\n", a.__in6_u.__u6_addr8[1]);
  return 0;
}
