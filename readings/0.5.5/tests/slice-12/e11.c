#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
int main(void) {
  struct in6_addr a = in6addr_loopback;
  printf("%zu %x %x\n", sizeof a, (unsigned)ntohl(a.s6_addr32[3]), (unsigned)ntohs(a.s6_addr16[7]));
}
