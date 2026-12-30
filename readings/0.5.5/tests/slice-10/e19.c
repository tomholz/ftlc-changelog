#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <unistd.h>
int main(void) {
  struct servent *a = getservbyname("ntp", "udp"), *b;
  printf("file %d\n", access("/etc/services", R_OK) == 0);
  printf("ntp %d\n", a ? ntohs(a->s_port) : -1);
  b = getservbyname("www", "tcp");
  printf("www %s\n", b ? b->s_name : "none");
  return 0;
}
