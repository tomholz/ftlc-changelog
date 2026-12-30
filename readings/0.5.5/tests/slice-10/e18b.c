#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
int main(void) {
  struct servent* s = getservbyport(htons(123), "udp");
  printf("%s\n", s ? s->s_name : "none");
  return 0;
}
