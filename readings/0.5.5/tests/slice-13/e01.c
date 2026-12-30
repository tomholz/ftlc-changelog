#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
static void show(const char* service, int type) {
  struct addrinfo h, *r = 0, *p;
  memset(&h, 0, sizeof h);
  h.ai_family = AF_INET, h.ai_socktype = type;
  int e = getaddrinfo("127.0.0.1", service, &h, &r);
  printf("%s/%d: %d", service, type, e);
  if (!e) {
    for (p = r; p; p = p->ai_next) printf(" [type %d port %d]", p->ai_socktype, ntohs(((struct sockaddr_in*)p->ai_addr)->sin_port));
    freeaddrinfo(r);
  }
  puts("");
}
int main(void) {
  show("ntp", SOCK_DGRAM);
  show("imaps", SOCK_STREAM);
  show("domain", 0);
}
