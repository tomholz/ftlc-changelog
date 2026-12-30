#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
int main(void) {
  struct hostent* h = gethostbyname("localhost4");
  printf("%s\n", h ? h->h_name : "none");
  struct addrinfo q, *r = 0;
  memset(&q, 0, sizeof q);
  q.ai_family = AF_INET, q.ai_socktype = SOCK_STREAM, q.ai_flags = AI_CANONNAME;
  int e = getaddrinfo("LOCALHOST4", 0, &q, &r);
  printf("%d %s\n", e, e ? "none" : r->ai_canonname);
}
