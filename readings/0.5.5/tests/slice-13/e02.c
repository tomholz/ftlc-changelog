#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
static void show(int flags) {
  struct addrinfo h, *r = 0, *p;
  memset(&h, 0, sizeof h);
  h.ai_socktype = SOCK_STREAM, h.ai_flags = flags;
  int e = getaddrinfo(0, "8080", &h, &r);
  printf("flags %d: %d", flags, e);
  if (!e) {
    for (p = r; p; p = p->ai_next) {
      char s[64];
      const void* a = p->ai_family == AF_INET ? (const void*)&((struct sockaddr_in*)p->ai_addr)->sin_addr : (const void*)&((struct sockaddr_in6*)p->ai_addr)->sin6_addr;
      printf(" %s", inet_ntop(p->ai_family, a, s, sizeof s));
    }
    freeaddrinfo(r);
  }
  puts("");
}
int main(void) { show(0); show(AI_PASSIVE); }
