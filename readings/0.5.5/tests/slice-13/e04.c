#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
int main(void) {
  struct addrinfo h, *r = 0;
  memset(&h, 0, sizeof h);
  h.ai_family = AF_INET6, h.ai_socktype = SOCK_STREAM, h.ai_flags = AI_V4MAPPED;
  int e = getaddrinfo("127.0.0.1", "80", &h, &r);
  printf("%d", e);
  if (!e) {
    char s[64];
    printf(" %s", inet_ntop(AF_INET6, &((struct sockaddr_in6*)r->ai_addr)->sin6_addr, s, sizeof s));
  }
  puts("");
}
